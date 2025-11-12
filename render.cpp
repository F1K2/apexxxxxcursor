// render.cpp - VERSION ULTRA-SIMPLIFIÉE AVEC LECTURES DIRECTES
#include "render.hpp"
#include "../Entity.hpp"
#include "ESP.hpp"
#include "Config.hpp"
#include "Offsets.hpp"
#include "../globals.hpp"
#include "SpectatorDetection.hpp"
#include "WeaponInfo.hpp"
#include "ArmorDetection.hpp"
#include <string>
#include <unordered_map>
#include <algorithm>

// Variables globales
uint64_t GameBase = 0;
HWND hwnd = nullptr;
Vector2 ScreenSize = { 1920.0f, 1080.0f };
bool isRunning = true;

// AJOUT POUR MEMORY AIMBOT:
// ========================================
// Stockage de la meilleure cible pour le memory aimbot
uint64_t g_MemoryAimbotTarget = 0;
Vector3 g_MemoryAimbotTargetHeadPos = {0, 0, 0};
float g_MemoryAimbotTargetDistance = FLT_MAX;

// ========================================
// PLAYER NAME CACHE
// ========================================
#include <unordered_map>
#include <string>
#include <windows.h> // pour GetTickCount64

// ====================================================
// Classe NameCache (corrigée et modernisée)
// ====================================================

class NameCache {
private:
    std::unordered_map<uint64_t, std::string> cache;
    double lastCleanupTime = 0.0;

public:
    static NameCache& Get() {
        static NameCache instance;
        return instance;
    }

    std::string GetName(uint64_t entity) {
        if (!entity)
            return "Player";

        auto it = cache.find(entity);
        if (it != cache.end())
            return it->second;

        try {
            int nameIndex = read<int>(entity + OFF_NAME_INDEX);
            if (nameIndex <= 0 || nameIndex > 10000) {
                cache[entity] = "Player";
                return "Player";
            }

            uint64_t nameList = virtualaddy + OFF_NAME_LIST;
            uint64_t namePtr = nameList + (static_cast<uint64_t>(nameIndex) * 0x10);
            uint64_t nameAddress = read<uint64_t>(namePtr);
            if (!nameAddress) {
                cache[entity] = "Player";
                return "Player";
            }

            char nameBuffer[64]{};
            for (int i = 0; i < sizeof(nameBuffer) - 1; ++i) {
                nameBuffer[i] = read<char>(nameAddress + i);
                if (nameBuffer[i] == '\0') break;
            }
            nameBuffer[sizeof(nameBuffer) - 1] = '\0';

            std::string cleanName(nameBuffer);
            cleanName.erase(std::remove_if(cleanName.begin(), cleanName.end(), [](char c) {
                return c < 32 || c > 126;
                }), cleanName.end());

            if (cleanName.empty())
                cleanName = "Player";

            cache[entity] = cleanName;
            return cleanName;
        }
        catch (...) {
            cache[entity] = "Player";
            return "Player";
        }
    }

    void Cleanup() {
        double now = static_cast<double>(GetTickCount64()) / 1000.0;
        if (now - lastCleanupTime > 5.0) {
            if (cache.size() > 100)
                cache.clear();

            lastCleanupTime = now;
        }
    }
};


// ========================================
// HELPER FUNCTIONS
// ========================================
inline float GetDistance(const Vector3& a, const Vector3& b) {
    return a.Distance(b) / 39.37f;
}

inline bool IsValidEntity(uint64_t entity, uint64_t localPlayer, int localTeam) {
    if (!entity || entity == localPlayer) return false;

    try {
        const int team = I::Read<int>(entity + OFF_TEAM_NUMBER);
        const int life = I::Read<int>(entity + OFF_LIFE_STATE);

        if (!cfg.espTeamCheck && team == localTeam) return false;
        if (life != 0) return false;

        return true;
    }
    catch (...) {
        return false;
    }
}

// ========================================
// DRAW SKELETON - SIMPLIFIÉ
// ========================================
void DrawSkeleton(ImDrawList* drawList, uint64_t entity, const Matrix& viewMatrix, float alpha) {
    try {
        const uint64_t boneMatrix = I::Read<uint64_t>(entity + OFF_BONES);
        if (!boneMatrix) return;

        // IDs des bones principaux
        int boneIds[] = {
            8,  // Head
            7,  // Neck
            6,  // Chest
            5,  // Pelvis
            13, // L Shoulder
            14, // L Elbow
            15, // L Hand
            40, // R Shoulder
            41, // R Elbow
            42, // R Hand
            71, // L Hip
            72, // L Knee
            73, // L Foot
            78, // R Hip
            79, // R Knee
            80  // R Foot
        };

        Vector3 bonePositions[16];
        ImVec2 screenBones[16];

        // Lire toutes les positions
        bool allValid = true;
        for (int i = 0; i < 16; i++) {
            const uint64_t boneAddr = boneMatrix + (boneIds[i] * 0x30);

            bonePositions[i].x = I::Read<float>(boneAddr + 0x0C);
            bonePositions[i].y = I::Read<float>(boneAddr + 0x1C);
            bonePositions[i].z = I::Read<float>(boneAddr + 0x2C);

            Vector3 screen = WorldToScreen(bonePositions[i], viewMatrix, ScreenSize);

            if (screen.z <= 0.0f) {
                allValid = false;
                break;
            }

            screenBones[i] = ImVec2(screen.x, screen.y);
        }

        if (!allValid) return;

        // Dessiner le squelette
        ImColor color = ImGui::ColorConvertFloat4ToU32(cfg.boxColor);
        color.Value.w *= alpha;

        // Spine
        drawList->AddLine(screenBones[0], screenBones[1], color, cfg.skeletonThickness); // Head-Neck
        drawList->AddLine(screenBones[1], screenBones[2], color, cfg.skeletonThickness); // Neck-Chest
        drawList->AddLine(screenBones[2], screenBones[3], color, cfg.skeletonThickness); // Chest-Pelvis

        // Left Arm
        drawList->AddLine(screenBones[2], screenBones[4], color, cfg.skeletonThickness);
        drawList->AddLine(screenBones[4], screenBones[5], color, cfg.skeletonThickness);
        drawList->AddLine(screenBones[5], screenBones[6], color, cfg.skeletonThickness);

        // Right Arm
        drawList->AddLine(screenBones[2], screenBones[7], color, cfg.skeletonThickness);
        drawList->AddLine(screenBones[7], screenBones[8], color, cfg.skeletonThickness);
        drawList->AddLine(screenBones[8], screenBones[9], color, cfg.skeletonThickness);

        // Left Leg
        drawList->AddLine(screenBones[3], screenBones[10], color, cfg.skeletonThickness);
        drawList->AddLine(screenBones[10], screenBones[11], color, cfg.skeletonThickness);
        drawList->AddLine(screenBones[11], screenBones[12], color, cfg.skeletonThickness);

        // Right Leg
        drawList->AddLine(screenBones[3], screenBones[13], color, cfg.skeletonThickness);
        drawList->AddLine(screenBones[13], screenBones[14], color, cfg.skeletonThickness);
        drawList->AddLine(screenBones[14], screenBones[15], color, cfg.skeletonThickness);
    }
    catch (...) {
        // Skip si erreur
    }
}

// ========================================
// RENDER PLAYER - ULTRA-SIMPLIFIÉ
// ========================================
void RenderPlayerESP(ImDrawList* drawList, uint64_t entity, const Vector3& screenPos,
    const Vector3& screenHeadPos, float boxWidth, float boxHeight,
    float centerX, const Vector3& localPos, const Matrix& viewMatrix) {

    float alpha = cfg.espAlpha;

    // Distance
    const Vector3 entityPos = I::Read<Vector3>(entity + OFF_M_VECABSORIGIN);
    const float distance = GetDistance(entityPos, localPos);

    // ========================================
    // 1. SNAPLINES
    // ========================================
    if (cfg.snaplines) {
        float startY = ScreenSize.y / 2.0f;
        ImColor color = ImGui::ColorConvertFloat4ToU32(cfg.boxColor);
        color.Value.w *= alpha * 0.5f;
        drawList->AddLine(ImVec2(ScreenSize.x / 2.0f, startY),
            ImVec2(centerX, screenPos.y), color, cfg.snaplineThickness);
    }

    // ========================================
    // 2. SKELETON
    // ========================================
    if (cfg.showSkeleton) {
        DrawSkeleton(drawList, entity, viewMatrix, alpha);
    }

    // ========================================
    // 3. BOX
    // ========================================
    if (cfg.showBoxes) {
        const int x = static_cast<int>(screenHeadPos.x - (boxWidth / 2));
        const int y = static_cast<int>(screenHeadPos.y);
        const int w = static_cast<int>(boxWidth);
        const int h = static_cast<int>(boxHeight);

        ImColor boxColor = ImGui::ColorConvertFloat4ToU32(cfg.boxColor);
        boxColor.Value.w *= alpha;

        switch (cfg.boxType) {
        case 0: ESP::DrawCorneredBox(x, y, w, h, boxColor, cfg.boxThickness); break;
        case 1: ESP::DrawFullBox(x, y, w, h, boxColor, cfg.boxThickness); break;
        case 2: ESP::DrawFilledBox(x, y, w, h, boxColor, cfg.boxThickness); break;
        case 3: ESP::Draw3DBox(x, y, w, h, boxColor, cfg.boxThickness); break;
        }
    }

    // ========================================
    // 4. HEAD DOT
    // ========================================
    if (cfg.headdot) {
        ImColor dotColor = ImColor(255, 255, 255, static_cast<int>(255 * alpha * 0.8f));
        drawList->AddCircleFilled(ImVec2(screenHeadPos.x, screenHeadPos.y), 3.0f, dotColor);
    }

    // ========================================
    // 5. TEXTE AU-DESSUS
    // ========================================
    float textY = screenHeadPos.y - 15.0f;
    const float spacing = 13.0f;

    // PLAYER NAME
    if (cfg.espName) {
        std::string name = NameCache::Get().GetName(entity);
        ImVec2 textSize = ImGui::CalcTextSize(name.c_str());
        float textX = centerX - (textSize.x / 2.0f);

        ImColor textColor = ImColor(255, 255, 255, static_cast<int>(255 * alpha));

        // Outline noir
        drawList->AddText(ImVec2(textX - 1, textY), IM_COL32(0, 0, 0, 200), name.c_str());
        drawList->AddText(ImVec2(textX + 1, textY), IM_COL32(0, 0, 0, 200), name.c_str());
        drawList->AddText(ImVec2(textX, textY - 1), IM_COL32(0, 0, 0, 200), name.c_str());
        drawList->AddText(ImVec2(textX, textY + 1), IM_COL32(0, 0, 0, 200), name.c_str());

        // Texte principal
        drawList->AddText(ImVec2(textX, textY), textColor, name.c_str());
        textY += spacing;
    }

    // KNOCKED STATUS
    if (cfg.showKnockedStatus) {
        try {
            const int bleedout = I::Read<int>(entity + OFF_BLEEDOUT_STATE);
            if (bleedout > 0) {
                std::string text = "KNOCKED";
                ImVec2 textSize = ImGui::CalcTextSize(text.c_str());
                float textX = centerX - (textSize.x / 2.0f);

                ImColor color = ImColor(255, 150, 0, static_cast<int>(255 * alpha));

                drawList->AddText(ImVec2(textX - 1, textY), IM_COL32(0, 0, 0, 200), text.c_str());
                drawList->AddText(ImVec2(textX + 1, textY), IM_COL32(0, 0, 0, 200), text.c_str());
                drawList->AddText(ImVec2(textX, textY - 1), IM_COL32(0, 0, 0, 200), text.c_str());
                drawList->AddText(ImVec2(textX, textY + 1), IM_COL32(0, 0, 0, 200), text.c_str());
                drawList->AddText(ImVec2(textX, textY), color, text.c_str());
                textY += spacing;
            }
        }
        catch (...) {}
    }

    // WEAPON INFO
    if (cfg.showWeaponInfo) {
        try {
            const uint64_t weaponHandle = I::Read<uint64_t>(entity + OFF_ACTIVE_WEAPON);
            if (weaponHandle && weaponHandle < 0x7FFFFFFFFFFF) {
                const int weaponId = I::Read<int>(weaponHandle + OFF_WEAPON_INDEX);

                if (weaponId >= 0 && weaponId < 200) {
                    std::string weaponText = WeaponInfo::GetWeaponName(weaponId);

                    // Lire les munitions
                    try {
                        const int ammo = I::Read<int>(weaponHandle + OFF_WEAPON_AMMO);
                        if (ammo >= 0 && ammo < 999) {
                            weaponText += " [" + std::to_string(ammo) + "]";
                        }
                    }
                    catch (...) {}

                    ImVec2 textSize = ImGui::CalcTextSize(weaponText.c_str());
                    float textX = centerX - (textSize.x / 2.0f);

                    ImColor color = ImColor(180, 180, 220, static_cast<int>(255 * alpha));

                    drawList->AddText(ImVec2(textX - 1, textY), IM_COL32(0, 0, 0, 200), weaponText.c_str());
                    drawList->AddText(ImVec2(textX + 1, textY), IM_COL32(0, 0, 0, 200), weaponText.c_str());
                    drawList->AddText(ImVec2(textX, textY - 1), IM_COL32(0, 0, 0, 200), weaponText.c_str());
                    drawList->AddText(ImVec2(textX, textY + 1), IM_COL32(0, 0, 0, 200), weaponText.c_str());
                    drawList->AddText(ImVec2(textX, textY), color, weaponText.c_str());
                    textY += spacing;
                }
            }
        }
        catch (...) {}
    }

    // ARMOR INFO
    if (cfg.showArmorInfo) {
        try {
            const int armorType = I::Read<int>(entity + OFF_ARMORTYPE);
            if (armorType > 0 && armorType <= 5) {
                const int shield = I::Read<int>(entity + OFF_SHIELD);

                std::string armorText = ArmorDetection::GetArmorName(armorType);
                if (shield > 0) {
                    armorText += " [" + std::to_string(shield) + "]";
                }

                ImVec2 textSize = ImGui::CalcTextSize(armorText.c_str());
                float textX = centerX - (textSize.x / 2.0f);

                ImColor color = ArmorDetection::GetArmorColor(armorType);
                color.Value.w *= alpha;

                drawList->AddText(ImVec2(textX - 1, textY), IM_COL32(0, 0, 0, 200), armorText.c_str());
                drawList->AddText(ImVec2(textX + 1, textY), IM_COL32(0, 0, 0, 200), armorText.c_str());
                drawList->AddText(ImVec2(textX, textY - 1), IM_COL32(0, 0, 0, 200), armorText.c_str());
                drawList->AddText(ImVec2(textX, textY + 1), IM_COL32(0, 0, 0, 200), armorText.c_str());
                drawList->AddText(ImVec2(textX, textY), color, armorText.c_str());
                textY += spacing;
            }
        }
        catch (...) {}
    }

    // ========================================
    // 6. BARRES
    // ========================================
    const float barWidth = boxWidth * 0.8f;
    const float barHeight = 4.0f;
    const float barX = centerX - (barWidth / 2.0f);
    float barY = screenHeadPos.y + 6.0f;

    // Health
    if (cfg.espHealth) {
        try {
            const int health = I::Read<int>(entity + OFF_HEALTH);
            const int maxHealth = I::Read<int>(entity + OFF_MAXHEALTH);
            if (health > 0 && maxHealth > 0) {
                ESP::DrawHealthBar(drawList, barX, barY, barWidth, barHeight,
                    static_cast<float>(health), static_cast<float>(maxHealth), alpha);
                barY += barHeight + 2.0f;
            }
        }
        catch (...) {}
    }

    // Shield
    if (cfg.showShieldBar) {
        try {
            const int shield = I::Read<int>(entity + OFF_SHIELD);
            const int maxShield = I::Read<int>(entity + OFF_MAXSHIELD);
            if (shield > 0 && maxShield > 0) {
                ESP::DrawShieldBar(drawList, barX, barY, barWidth, barHeight,
                    static_cast<float>(shield), static_cast<float>(maxShield), alpha);
                barY += barHeight + 2.0f;
            }
        }
        catch (...) {}
    }

    // ========================================
    // 7. DISTANCE
    // ========================================
    if (cfg.espDistance) {
        char distText[16];
        snprintf(distText, sizeof(distText), "%.0fm", distance);

        ImVec2 textSize = ImGui::CalcTextSize(distText);
        float textX = screenPos.x - (textSize.x / 2.0f);

        ImColor color = ImColor(255, 255, 255, static_cast<int>(200 * alpha));

        drawList->AddText(ImVec2(textX - 1, screenPos.y + 5), IM_COL32(0, 0, 0, 200), distText);
        drawList->AddText(ImVec2(textX + 1, screenPos.y + 5), IM_COL32(0, 0, 0, 200), distText);
        drawList->AddText(ImVec2(textX, screenPos.y + 4), IM_COL32(0, 0, 0, 200), distText);
        drawList->AddText(ImVec2(textX, screenPos.y + 6), IM_COL32(0, 0, 0, 200), distText);
        drawList->AddText(ImVec2(textX, screenPos.y + 5), color, distText);
    }
}

// ========================================
// RENDER ESP PRINCIPAL
// ========================================
void RenderESP() {
    if (!cfg.enableESP) return;

    // Spectator detection
    if (cfg.spectatorAlert) {
        SpectatorDetection::Update();
        if (cfg.autoStealthMode && SpectatorDetection::IsBeingWatched()) {
            cfg.espAlpha = 0.3f;
        }
    }

    // Cleanup name cache
    NameCache::Get().Cleanup();

    // Reset du memory aimbot target à chaque frame
    g_MemoryAimbotTarget = 0;
    g_MemoryAimbotTargetHeadPos = {0,0,0};
    g_MemoryAimbotTargetDistance = FLT_MAX;

    try {
        const uint64_t viewRender = I::Read<uint64_t>(GameBase + OFF_VIEWRENDER);
        if (!viewRender) return;

        const uint64_t viewMatrixPtr = I::Read<uint64_t>(viewRender + OFF_VIEWMATRIX);
        if (!viewMatrixPtr) return;

        const Matrix viewMatrix = I::Read<Matrix>(viewMatrixPtr);
        if (!viewMatrix.IsValid()) return;

        const uint64_t localPlayer = I::Read<uint64_t>(GameBase + OFF_LOCAL_PLAYER);
        if (!localPlayer) return;

        const int localTeam = I::Read<int>(localPlayer + OFF_TEAM_NUMBER);
        const Vector3 localPos = I::Read<Vector3>(localPlayer + OFF_M_VECABSORIGIN);

        ImDrawList* drawList = ImGui::GetBackgroundDrawList();

        int rendered = 0;

        for (int i = 0; i < 100 && rendered < cfg.maxPlayers; i++) {
            const uint64_t entity = GetEntityById(i, GameBase);
            if (!entity) continue;

            if (!IsValidEntity(entity, localPlayer, localTeam)) continue;

            // Skip knocked
            if (cfg.skipKnockedPlayers) {
                try {
                    const int bleedout = I::Read<int>(entity + OFF_BLEEDOUT_STATE);
                    if (bleedout > 0) continue;
                }
                catch (...) {}
            }

            const Vector3 entityPos = I::Read<Vector3>(entity + OFF_M_VECABSORIGIN);

            // Distance check
            const float dist = GetDistance(entityPos, localPos);
            if (cfg.distanceLimit && dist > cfg.espMaxDistance) continue;

            // Visible check
            if (cfg.espVisibleOnly) {
                try {
                    const float lastVis = I::Read<float>(entity + OFF_LAST_VISIBLE_TIME);
                    const float globalTime = I::Read<float>(GameBase + OFF_GLOBALVARS);
                    if ((globalTime - lastVis) >= 0.2f) continue;
                }
                catch (...) {
                    continue;
                }
            }

            // HEAD/BONE POSITION POUR LE MEMORY AIMBOT
            Vector3 headPos = entityPos + Vector3(0, 0, 70.0f);
            // Pour un aimbot memory précis, récupérez la vraie position du head bone :
            try {
                const uint64_t boneMatrix = I::Read<uint64_t>(entity + OFF_BONES);
                if (boneMatrix) {
                    Vector3 trueHeadPos;
                    trueHeadPos.x = I::Read<float>(boneMatrix + (8 * 0x30) + 0x0C);
                    trueHeadPos.y = I::Read<float>(boneMatrix + (8 * 0x30) + 0x1C);
                    trueHeadPos.z = I::Read<float>(boneMatrix + (8 * 0x30) + 0x2C);
                    headPos = trueHeadPos;
                }
            } catch(...) {}

            const Vector3 screenPos = WorldToScreen(entityPos, viewMatrix, ScreenSize);
            const Vector3 screenHead = WorldToScreen(headPos, viewMatrix, ScreenSize);

            if (screenPos.z <= 0.0f || screenHead.z <= 0.0f) continue;

            const float boxHeight = screenPos.y - screenHead.y;
            if (boxHeight <= 0.0f) continue;

            const float boxWidth = boxHeight * 0.4f;
            const float centerX = screenHead.x;

            // MEMORY AIMBOT: Sélectionne la meilleure cible (exemple: la plus proche du joueur)
            if (dist < g_MemoryAimbotTargetDistance) {
                g_MemoryAimbotTarget = entity;
                g_MemoryAimbotTargetHeadPos = headPos;
                g_MemoryAimbotTargetDistance = dist;
            }

            RenderPlayerESP(drawList, entity, screenPos, screenHead, boxWidth, boxHeight,
                centerX, localPos, viewMatrix);

            rendered++;
        }
    }
    catch (...) {
        // Silent fail
    }

    // Spectator window
    if (cfg.spectatorWindow) {
        SpectatorDetection::RenderSpectatorList();
    }
}

// Compatibility
// AJOUT POUR LE MEMORY AIMBOT: cette fonction retourne la vraie bone position du bone demandé
Vector3 GetBonePosition(uint64_t entity, int boneId) {
    try {
        const uint64_t boneMatrix = I::Read<uint64_t>(entity + OFF_BONES);
        if (!boneMatrix) return Vector3();
        Vector3 pos;
        pos.x = I::Read<float>(boneMatrix + (boneId * 0x30) + 0x0C);
        pos.y = I::Read<float>(boneMatrix + (boneId * 0x30) + 0x1C);
        pos.z = I::Read<float>(boneMatrix + (boneId * 0x30) + 0x2C);
        return pos;
    } catch(...) {
        return Vector3();
    }
}