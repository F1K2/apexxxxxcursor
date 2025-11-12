// game/WeaponInfo.hpp - VERSION SIMPLIFIÉE ET FONCTIONNELLE
#pragma once
#include <string>
#include <unordered_map>

namespace WeaponInfo {

    // Map des IDs d'armes vers leurs noms (liste complète)
    inline const std::unordered_map<int, std::string> weaponNames = {
        // Assault Rifles
        {0, "R-301"},
        {1, "VK-47 Flatline"},
        {84, "Hemlok"},
        {85, "Nemesis"},

        // SMGs
        {2, "Alternator"},
        {3, "Prowler"},
        {5, "R-99"},
        {20, "Volt"},
        {109, "CAR"},

        // LMGs
        {6, "Devotion"},
        {7, "L-STAR"},
        {19, "Rampage"},
        {80, "Spitfire"},

        // Marksman
        {8, "G7 Scout"},
        {87, "30-30 Repeater"},
        {90, "Bocek"},

        // Snipers
        {10, "Longbow"},
        {88, "Sentinel"},
        {89, "Charge Rifle"},
        {1, "Kraber"},

        // Shotguns
        {11, "EVA-8"},
        {95, "Mastiff"},
        {96, "Mozambique"},
        {97, "Peacekeeper"},

        // Pistols
        {13, "P2020"},
        {77, "RE-45"},
        {78, "Wingman"},

        // Special
        {91, "Throwing Knife"},
        {-1, "Melee"}
    };

    // Obtenir le nom de l'arme depuis son ID
    inline std::string GetWeaponName(int weaponId) {
        // Chercher dans la map
        auto it = weaponNames.find(weaponId);
        if (it != weaponNames.end()) {
            return it->second;
        }

        // Si l'ID est dans une plage connue mais pas mappé
        if (weaponId >= 0 && weaponId < 200) {
            return "Weapon";
        }

        return "Melee";
    }
}