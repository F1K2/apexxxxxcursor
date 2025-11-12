#pragma once

#include "../Structs.hpp" // Pour Vector3

// Configuration de l'Aimbot
namespace AimbotConfig {
    extern float fov;
    extern float smooth;
    extern bool enabled;
    extern int aimKey;
}

struct QAngle {
    float pitch;
    float yaw;
    float roll;
};

// Fonctions utilitaires
float Dot(const Vector3& a, const Vector3& b);
float Magnitude(const Vector3& v);
Vector3 Normalize(const Vector3& v);
QAngle CalcAngle(const Vector3& src, const Vector3& dst);
float GetFov(const QAngle& viewAngle, const QAngle& targetAngle);

// Fonction principale pour exécuter l'Aimbot
void RunAimbot();

