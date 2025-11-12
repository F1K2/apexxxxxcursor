// game/Config.hpp - Version optimisée et organisée
#pragma once
#include "../OS-ImGui/imgui/imgui.h"

struct Config {
    // ========================================
    // MENU
    // ========================================
    bool showMenu = false;

    // ========================================
    // ESP - AFFICHAGE PRINCIPAL
    // ========================================
    bool enableESP = true;
    bool showBoxes = true;
    int boxType = 0; // 0=Cornered, 1=Full, 2=Filled, 3=3D

    // ========================================
    // ESP - INFORMATIONS (limité pour clarté)
    // ========================================
    bool espName = true;
    bool espDistance = true;
    bool espHealth = true;
    bool showShieldBar = true;

    // ========================================
    // ESP - INFORMATIONS AVANCÉES (désactivé par défaut)
    // ========================================
    bool showWeaponInfo = false;      // Arme équipée
    bool showArmorInfo = false;       // Type d'armure (regroupe type + barre)
    bool showKnockedStatus = true;    // Indicateur knocked

    // ========================================
    // ESP - OPTIONS VISUELLES
    // ========================================
    bool headdot = false;             // Point sur la tête
    bool showSkeleton = false;        // Skeleton
    bool snaplines = false;           // Lignes depuis le centre

    // ========================================
    // ESP - FILTRES
    // ========================================
    bool espTeamCheck = false;        // Ne pas afficher les coéquipiers
    bool espVisibleOnly = false;      // Seulement les visibles
    bool skipKnockedPlayers = false;  // Ignorer les knocked

    // ========================================
    // ESP - DISTANCE & LIMITES
    // ========================================
    bool distanceLimit = true;
    float espMaxDistance = 300.0f;
    int maxPlayers = 60;

    // ========================================
    // ESP - STYLE & COULEURS
    // ========================================
    ImVec4 boxColor = ImVec4(1.0f, 1.0f, 1.0f, 0.8f);
    ImVec4 visibleColor = ImVec4(0.2f, 1.0f, 0.3f, 1.0f);    // Vert pour visible
    ImVec4 notVisibleColor = ImVec4(1.0f, 0.3f, 0.2f, 1.0f); // Rouge pour non visible

    float boxThickness = 1.5f;
    float skeletonThickness = 1.5f;
    float snaplineThickness = 1.0f;
    float espAlpha = 0.85f; // Opacité globale

    // ========================================
    // AIMBOT
    // ========================================
    bool aimbotEnabled = false;
    bool aimbotVisibleOnly = true;
    bool aimbotTeamCheck = true;
    bool aimbotSkipKnocked = true;

    float aimbotFOV = 30.0f;
    float aimbotSmooth = 5.0f;
    float maxDistance = 200.0f;
    int targetBone = 2; // 0=head, 1=neck, 2=chest

    // ========================================
    // SPECTATOR DETECTION
    // ========================================
    bool spectatorAlert = true;
    bool spectatorWindow = true;
    bool autoStealthMode = true;

    // ========================================
    // AUTRES
    // ========================================
    int snaplinePosition = 1; // 0=Bottom, 1=Center, 2=Top
    bool showSpectators = true;
    bool reducedEffects = false;
};

// Global config instance
inline Config cfg;