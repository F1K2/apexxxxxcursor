// game/ArmorDetection.hpp - VERSION SIMPLIFIÉE ET FONCTIONNELLE
#pragma once
#include "../OS-ImGui/imgui/imgui.h"
#include <string>

namespace ArmorDetection {

    // Obtenir la couleur selon le type d'armure
    inline ImColor GetArmorColor(int armorType) {
        switch (armorType) {
        case 0: return ImColor(200, 200, 200); // Gris (pas d'armure)
        case 1: return ImColor(255, 255, 255); // Blanc
        case 2: return ImColor(100, 150, 255); // Bleu
        case 3: return ImColor(200, 100, 255); // Violet
        case 4: return ImColor(255, 50, 50);   // Rouge (Evo max)
        case 5: return ImColor(255, 215, 0);   // Or
        default: return ImColor(200, 200, 200);
        }
    }

    // Obtenir le nom de l'armure
    inline std::string GetArmorName(int armorType) {
        switch (armorType) {
        case 0: return "No Armor";
        case 1: return "White";
        case 2: return "Blue";
        case 3: return "Purple";
        case 4: return "Red";
        case 5: return "Gold";
        default: return "Unknown";
        }
    }
}