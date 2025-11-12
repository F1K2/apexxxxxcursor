// game/KnockedDetection.hpp
#pragma once
#include "../Structs.hpp"
#include "../Memory/Interface.hpp"
#include "../globals.hpp"
#include "Offsets.hpp"
#include "../OS-ImGui/imgui/imgui.h"

namespace KnockedDetection {

    // États de bleedout
    enum BleedoutState {
        ALIVE = 0,
        KNOCKED = 1,
        BLEEDING = 2
    };

    // Structure pour l'état d'un joueur
    struct PlayerState {
        bool isKnocked;
        bool isDead;
        bool isAlive;
        int bleedoutState;
        int lifeState;
        ImColor statusColor;
        std::string statusText;
    };

    // Vérifier si un joueur est knocked
    inline bool IsKnocked(uint64_t entity) {
        if (!entity) return false;

        try {
            const int bleedoutState = I::Read<int>(entity + OFF_BLEEDOUT_STATE);
            return bleedoutState > 0;
        }
        catch (...) {
            return false;
        }
    }

    // Vérifier si un joueur est mort
    inline bool IsDead(uint64_t entity) {
        if (!entity) return true;

        try {
            const int lifeState = I::Read<int>(entity + OFF_LIFE_STATE);
            return lifeState != 0;
        }
        catch (...) {
            return true;
        }
    }

    // Obtenir l'état complet d'un joueur
    inline PlayerState GetPlayerState(uint64_t entity) {
        PlayerState state;
        state.isKnocked = false;
        state.isDead = true;
        state.isAlive = false;
        state.bleedoutState = 0;
        state.lifeState = 1;

        if (!entity) return state;

        try {
            state.lifeState = I::Read<int>(entity + OFF_LIFE_STATE);
            state.bleedoutState = I::Read<int>(entity + OFF_BLEEDOUT_STATE);

            state.isDead = (state.lifeState != 0);
            state.isKnocked = (state.bleedoutState > 0);
            state.isAlive = (!state.isDead && !state.isKnocked);

            // Déterminer la couleur et le texte
            if (state.isDead) {
                state.statusColor = ImColor(100, 100, 100); // Gris
                state.statusText = "DEAD";
            }
            else if (state.isKnocked) {
                state.statusColor = ImColor(255, 150, 0); // Orange
                state.statusText = "KNOCKED";
            }
            else {
                state.statusColor = ImColor(0, 255, 0); // Vert
                state.statusText = "ALIVE";
            }

            return state;
        }
        catch (...) {
            return state;
        }
    }

    // Afficher l'indicateur de statut knocked
    inline void DrawKnockedIndicator(ImDrawList* drawList, float x, float y,
        const PlayerState& state, float alpha = 1.0f) {
        if (!drawList || !state.isKnocked) return;

        const float size = 8.0f;

        // Dessiner un cercle orange clignotant
        static auto startTime = std::chrono::steady_clock::now();
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - startTime).count();

        float pulse = 0.5f + 0.5f * sin(elapsed * 0.005f); // Effet de pulsation

        ImColor color = state.statusColor;
        color.Value.w *= alpha * pulse;

        drawList->AddCircleFilled(ImVec2(x, y), size, color, 16);

        // Border noir
        ImColor borderColor = ImColor(0, 0, 0, static_cast<int>(255 * alpha));
        drawList->AddCircle(ImVec2(x, y), size, borderColor, 16, 1.5f);
    }

    // Afficher le texte de statut
    inline void DrawStatusText(ImDrawList* drawList, float x, float y,
        const PlayerState& state, float alpha = 1.0f) {
        if (!drawList) return;

        ImColor textColor = state.statusColor;
        textColor.Value.w *= alpha;

        // Outline
        ImU32 outlineColor = IM_COL32(0, 0, 0, static_cast<int>(200 * alpha));
        drawList->AddText(ImVec2(x - 1, y), outlineColor, state.statusText.c_str());
        drawList->AddText(ImVec2(x + 1, y), outlineColor, state.statusText.c_str());
        drawList->AddText(ImVec2(x, y - 1), outlineColor, state.statusText.c_str());
        drawList->AddText(ImVec2(x, y + 1), outlineColor, state.statusText.c_str());

        // Texte principal
        drawList->AddText(ImVec2(x, y), textColor, state.statusText.c_str());
    }

    // Version simple : juste une icône
    inline void DrawSimpleKnockedIcon(ImDrawList* drawList, float x, float y,
        uint64_t entity, float alpha = 1.0f) {
        if (!IsKnocked(entity)) return;

        const float size = 6.0f;
        ImColor color = ImColor(255, 150, 0, static_cast<int>(255 * alpha));

        // Croix pour knocked
        drawList->AddLine(ImVec2(x - size, y - size), ImVec2(x + size, y + size), color, 2.0f);
        drawList->AddLine(ImVec2(x + size, y - size), ImVec2(x - size, y + size), color, 2.0f);
    }

    // Vérifier si c'est une cible valide (pas knocked, pas mort)
    inline bool IsValidTarget(uint64_t entity) {
        if (!entity) return false;
        return !IsDead(entity) && !IsKnocked(entity);
    }

    // Obtenir le nombre de joueurs knocked dans une équipe
    inline int CountKnockedInTeam(int teamId) {
        int count = 0;

        try {
            for (int i = 0; i < 100; i++) {
                const uint64_t entity = GetEntityById(i, GameBase);
                if (!entity) continue;

                const int entityTeam = I::Read<int>(entity + OFF_TEAM_NUMBER);
                if (entityTeam != teamId) continue;

                if (IsKnocked(entity)) {
                    count++;
                }
            }
        }
        catch (...) {
            // Silent fail
        }

        return count;
    }

    // Obtenir le nombre total de joueurs vivants dans une équipe
    inline int CountAliveInTeam(int teamId) {
        int count = 0;

        try {
            for (int i = 0; i < 100; i++) {
                const uint64_t entity = GetEntityById(i, GameBase);
                if (!entity) continue;

                const int entityTeam = I::Read<int>(entity + OFF_TEAM_NUMBER);
                if (entityTeam != teamId) continue;

                const PlayerState state = GetPlayerState(entity);
                if (state.isAlive) {
                    count++;
                }
            }
        }
        catch (...) {
            // Silent fail
        }

        return count;
    }

    // Afficher une barre d'état complète
    inline void DrawFullStatusBar(ImDrawList* drawList, float x, float y, float width,
        const PlayerState& state, float alpha = 1.0f) {
        if (!drawList) return;

        const float barHeight = 3.0f;

        // Background
        ImColor bgColor = ImColor(30, 30, 30, static_cast<int>(200 * alpha));
        drawList->AddRectFilled(ImVec2(x, y), ImVec2(x + width, y + barHeight), bgColor, 2.0f);

        // Fill selon l'état
        ImColor fillColor = state.statusColor;
        fillColor.Value.w *= alpha;

        if (state.isAlive) {
            drawList->AddRectFilled(ImVec2(x, y), ImVec2(x + width, y + barHeight), fillColor, 2.0f);
        }
        else if (state.isKnocked) {
            // Barre partielle pour knocked
            drawList->AddRectFilled(ImVec2(x, y), ImVec2(x + width * 0.5f, y + barHeight), fillColor, 2.0f);
        }
        // Pas de fill si mort

        // Border
        ImColor borderColor = ImColor(0, 0, 0, static_cast<int>(200 * alpha));
        drawList->AddRect(ImVec2(x, y), ImVec2(x + width, y + barHeight), borderColor, 2.0f, 0, 1.0f);
    }
}