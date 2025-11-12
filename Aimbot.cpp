#include "Aimbot.hpp"
#include "../Structs.hpp"
#include "Offsets.hpp"
#include "../driver/Memory.hpp"
#include <windows.h>
#include <cmath>
#include <cstdint>

// Définir M_PI si non défini
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Offsets définis depuis le header ou la doc
#define OFF_ENTITY_LIST      0x65fe758
#define OFF_LOCAL_PLAYER     0x2a7beb8
#define OFF_VIEW_ANGLES      0x25DC
#define OFF_BONES            0xE30
#define BONE_HEAD            8
#define OFF_TEAM_NUMBER      0x334
#define OFF_HEALTH           0x324
#define OFF_M_VECABSORIGIN   0x17c

namespace AimbotConfig {
    float fov = 15.0f;
    float smooth = 5.0f;
    bool enabled = true;
    int aimKey = VK_RBUTTON;
}

// Fonctions utilitaires mémoire
template <typename T>
T RPM(uint64_t addr) {
    return read<T>(addr);
}

template <typename T>
void WPM(uint64_t addr, const T& value) {
    write<T>(addr, value);
}

static inline bool IsKeyDown(int vk) {
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

// Lit la position d'origine d'une entité
Vector3 GetEntityPosition(uint64_t entity) {
    return RPM<Vector3>(entity + OFF_M_VECABSORIGIN);
}

// Lit la position d'un os d'une entité
Vector3 GetEntityBonePosition(uint64_t entity, int boneId) {
    uint64_t bones = RPM<uint64_t>(entity + OFF_BONES);
    if (!bones) 
        return {0.0f, 0.0f, 0.0f};
    // Chaque bone = matrix3x4 = 0x30 octets
    return RPM<Vector3>(bones + boneId * 0x30);
}

// Vérifie si une entité a des points de vie positifs
bool IsPlayer(uint64_t entity) {
    int hp = RPM<int>(entity + OFF_HEALTH);
    return hp > 0;
}

// Calcul l'angle d'un point A vers un point B
QAngle CalcAngle(const Vector3& src, const Vector3& dst) {
    QAngle angle = {};
    Vector3 delta = { dst.x - src.x, dst.y - src.y, dst.z - src.z };
    float hyp = sqrtf(delta.x * delta.x + delta.y * delta.y);
    angle.pitch = -atan2f(delta.z, hyp) * (180.0f / static_cast<float>(M_PI));
    angle.yaw = atan2f(delta.y, delta.x) * (180.0f / static_cast<float>(M_PI));
    angle.roll = 0.0f;
    return angle;
}

// FOV entre deux angles
float GetFov(const QAngle& view, const QAngle& target) {
    float dp = target.pitch - view.pitch;
    float dy = target.yaw - view.yaw;
    if (dy > 180.f) dy -= 360.f;
    if (dy < -180.f) dy += 360.f;
    return sqrtf(dp * dp + dy * dy);
}

void RunAimbot() {
    if (!AimbotConfig::enabled)
        return;

    uintptr_t GameBase = mem::find_image();
    if (!GameBase)
        return;

    uint64_t localPlayer = RPM<uint64_t>(GameBase + OFF_LOCAL_PLAYER);
    if (!localPlayer)
        return;

    int localTeam = RPM<int>(localPlayer + OFF_TEAM_NUMBER);
    Vector3 localHead = GetEntityBonePosition(localPlayer, BONE_HEAD);
    QAngle viewAngle = RPM<QAngle>(localPlayer + OFF_VIEW_ANGLES);

    float bestFov = AimbotConfig::fov;
    QAngle bestAngle = {};
    bool foundTarget = false;

    // Parcours des 70 entités potentielles
    for (int i = 0; i < 70; ++i) {
        uint64_t entity = RPM<uint64_t>(GameBase + OFF_ENTITY_LIST + (i * 0x20));
        if (!entity || entity == localPlayer)
            continue;
        if (!IsPlayer(entity))
            continue;
        int entityTeam = RPM<int>(entity + OFF_TEAM_NUMBER);
        if (entityTeam == localTeam)
            continue;

        Vector3 enemyHead = GetEntityBonePosition(entity, BONE_HEAD);
        QAngle angleTo = CalcAngle(localHead, enemyHead);
        float fovTo = GetFov(viewAngle, angleTo);

        if (fovTo < bestFov) {
            bestFov = fovTo;
            bestAngle = angleTo;
            foundTarget = true;
        }
    }

    if (foundTarget && IsKeyDown(AimbotConfig::aimKey)) {
        QAngle delta;
        delta.pitch = (bestAngle.pitch - viewAngle.pitch) / AimbotConfig::smooth;
        delta.yaw   = (bestAngle.yaw - viewAngle.yaw) / AimbotConfig::smooth;
        delta.roll  = 0.0f;

        QAngle newAngle;
        newAngle.pitch = viewAngle.pitch + delta.pitch;
        newAngle.yaw   = viewAngle.yaw   + delta.yaw;
        newAngle.roll  = 0.0f;

        // Clamp pitch
        if (newAngle.pitch > 89.f) newAngle.pitch = 89.f;
        if (newAngle.pitch < -89.f) newAngle.pitch = -89.f;
        // Clamp yaw
        if (newAngle.yaw > 180.f)  newAngle.yaw -= 360.f;
        if (newAngle.yaw < -180.f) newAngle.yaw += 360.f;

        WPM<QAngle>(localPlayer + OFF_VIEW_ANGLES, newAngle);
    }
}
