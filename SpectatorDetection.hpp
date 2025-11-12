// game/SpectatorDetection.hpp
#pragma once
#include "../Structs.hpp"
#include "../Memory/Interface.hpp"
#include "../globals.hpp"
#include "Offsets.hpp"
#include <vector>
#include <string>
#include <chrono>
#include "../OS-ImGui/imgui/imgui_impl_win32.h"
#include "../OS-ImGui/imgui/imgui_internal.h"
#include "../OS-ImGui/imgui/imgui.h"


namespace SpectatorDetection {

    struct Spectator {
        uint64_t entity;
        std::string name;
        int teamId;
        float detectionTime;
    };

    inline std::vector<Spectator> currentSpectators;
    inline bool alertShown = false;
    inline auto lastCheckTime = std::chrono::steady_clock::now();

    // Lire le nom d'un joueur
    inline std::string GetPlayerName(uint64_t entity) {
        if (!entity) return "Unknown";

        try {
            const int nameIndex = I::Read<int>(entity + OFF_NAME_INDEX);
            if (nameIndex < 1 || nameIndex > 10000) return "Player";

            const uint64_t nameList = GameBase + OFF_NAME_LIST;
            const uint64_t nameAddress = I::Read<uint64_t>(nameList + (static_cast<uint64_t>(nameIndex) * 0x10));
            if (!nameAddress) return "Player";

            char nameBuffer[128] = { 0 };
            I::ReadBytes(nameAddress, reinterpret_cast<unsigned char*>(nameBuffer), sizeof(nameBuffer) - 1);

            std::string result;
            for (int i = 0; i < 128 && nameBuffer[i] != '\0'; i++) {
                if (nameBuffer[i] >= 32 && nameBuffer[i] <= 126) {
                    result += nameBuffer[i];
                }
                else break;
            }
            return result.empty() ? "Player" : result;
        }
        catch (...) {
            return "Error";
        }
    }

    // Détecter les spectateurs
    inline void Update() {
        // Vérifier toutes les 500ms pour ne pas surcharger
        auto now = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastCheckTime).count() < 500) {
            return;
        }
        lastCheckTime = now;

        try {
            const uint64_t localPlayer = I::Read<uint64_t>(GameBase + OFF_LOCAL_PLAYER);
            if (!localPlayer) return;

            const int localTeam = I::Read<int>(localPlayer + OFF_TEAM_NUMBER);
            currentSpectators.clear();

            // Lire la liste d'observateurs
            const uint64_t observerList = I::Read<uint64_t>(GameBase + OFF_OBSERVER_LIST);
            if (!observerList) return;

            // Scanner les entités pour trouver les spectateurs
            for (int i = 0; i < 100; i++) {
                const uint64_t entity = GetEntityById(i, GameBase);
                if (!entity || entity == localPlayer) continue;

                // Vérifier si l'entité est en mode spectateur
                const int lifeState = I::Read<int>(entity + OFF_LIFE_STATE);
                if (lifeState != 0) continue; // Seulement les vivants peuvent être spectateurs actifs

                // Lire la cible d'observation (qui regarde-t-il ?)
                const uint64_t observerTarget = I::Read<uint64_t>(observerList + (i * 8));

                // Si cette entité regarde le joueur local
                if (observerTarget == localPlayer) {
                    const int entityTeam = I::Read<int>(entity + OFF_TEAM_NUMBER);

                    Spectator spec;
                    spec.entity = entity;
                    spec.name = GetPlayerName(entity);
                    spec.teamId = entityTeam;
                    spec.detectionTime = static_cast<float>(
                        std::chrono::duration_cast<std::chrono::seconds>(now.time_since_epoch()).count()
                        );

                    currentSpectators.push_back(spec);
                }
            }

            // Alertes
            if (!currentSpectators.empty() && !alertShown) {
                printf("\n⚠️  [SPECTATOR ALERT] %zu spectator(s) detected!\n", currentSpectators.size());
                for (const auto& spec : currentSpectators) {
                    printf("   - %s (Team %d)\n", spec.name.c_str(), spec.teamId);
                }
                alertShown = true;
            }
            else if (currentSpectators.empty() && alertShown) {
                printf("\n✓ [SPECTATOR CLEAR] No more spectators\n");
                alertShown = false;
            }

        }
        catch (...) {
            // Silent fail
        }
    }

    // Afficher les spectateurs dans l'UI
    inline void RenderSpectatorList() {
        if (currentSpectators.empty()) return;

        ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_Once);
        ImGui::SetNextWindowSize(ImVec2(300, 0), ImGuiCond_Always);

        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.8f, 0.1f, 0.1f, 0.9f)); // Rouge vif
        ImGui::Begin("⚠️ SPECTATOR ALERT", nullptr,
            ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize);

        ImGui::Text("You are being watched by:");
        ImGui::Separator();

        for (const auto& spec : currentSpectators) {
            ImGui::BulletText("%s", spec.name.c_str());
            ImGui::SameLine();
            ImGui::TextDisabled("(Team %d)", spec.teamId);
        }

        ImGui::Separator();
        ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "⚠️ Be careful with your actions!");

        ImGui::End();
        ImGui::PopStyleColor();
    }

    // Obtenir le nombre de spectateurs
    inline int GetSpectatorCount() {
        return static_cast<int>(currentSpectators.size());
    }

    // Vérifier si on est observé
    inline bool IsBeingWatched() {
        return !currentSpectators.empty();
    }

    // Mode furtif automatique
    inline bool ShouldEnableStealthMode() {
        return GetSpectatorCount() > 0;
    }
}