#pragma once

// === Core Offsets ===
#define OFF_LEVEL 0x1f5a144
#define OFF_LOCAL_PLAYER 0x2a7beb8
#define OFF_ENTITY_LIST 0x65fe758
#define OFF_NAME_LIST 0x9039140
#define OFF_NAME_INDEX 0x38
#define OFF_INPUT_SYSTEM 0x29436e0
#define OFF_MOUSE_SENSITIVITY 0x25abe40
#define OFF_OBSERVER_LIST 0x6602840  // (0x6600778 + 0x20C8)
#define OFF_OBSERVER_ARRAY 0x94C  // (0x950 - 0x0004)
#define OFF_GAMEMODE 0x271ab40
#define OFF_VIEWRENDER 0x40d8ab8
#define OFF_VIEWMATRIX 0x11a350
#define OFF_CAMERAORIGIN 0x1fb4

// === Player & Entity Stats ===
#define OFF_XP 0x388c
#define OFF_HEALTH 0x324
#define OFF_MAXHEALTH 0x468
#define OFF_SHIELD 0x1a0
#define OFF_MAXSHIELD 0x1A4
#define OFF_ARMORTYPE 0x485c
#define OFF_CUSTOM_SPIRIT 0x15d4
#define OFF_STUDIOHDR 0xff0
#define OFF_BONES 0xE30  // (0xde8 + 0x48)
#define OFF_LOCAL_ORIGIN 0x017c
#define OFF_ENTITY_ROTATION 0x384
#define OFF_ABSVELOCITY 0x0170
#define OFF_Collision 0x3b0
#define OFF_Collision_m_vecMins 0x10
#define OFF_Collision_m_vecMaxs 0x1C
#define OFF_PROP_SCRIPT_NETWORKFLAG 0x2d4
#define OFF_ZOOMING 0x1ca1
#define OFF_TEAM_NUMBER 0x334
#define OFF_TEAM_SQUADID 0x0340
#define OFF_NAME 0x0479
#define OFF_LIFE_STATE 0x0690
#define OFF_BLEEDOUT_STATE 0x2828
#define OFF_LAST_VISIBLE_TIME 0x1a54
#define OFF_LAST_AIMEDAT_TIME 0x1a5c
#define OFF_VIEW_ANGLES 0x25DC  // (0x25f0 - 0x14)
#define OFF_BREATH_ANGLES 0x25CC  // (OFF_VIEW_ANGLES - 0x10)
#define OFF_PUNCH_ANGLES 0x2500
#define OFF_YAW 0x22EC  // (0x22f4 - 0x8)
#define OFF_WEAPON_HANDLE 0x19b4
#define OFF_WEAPON_INDEX 0x1818
#define OFF_PROJECTILESPEED 0x27F0
#define OFF_PROJECTILESCALE 0x27F8  // (OFF_PROJECTILESPEED + 0x8)
#define OFF_OFFHAND_WEAPON 0x19a4
#define OFF_CURRENTZOOMFOV 0x17A0  // (0x16e8 + 0x00b8)
#define OFF_TARGETZOOMFOV 0x17A8  // (0x16ec + 0x00bc)
#define OFF_WEAPON_AMMO 0x1600
#define OFF_RELOADING 0x161a
#define OFF_ACTIVE_WEAPON 0x1980
#define OFF_WEAPON_BITFIELD 0x1778
#define OFF_TIME_BASE 0x2150

// === Movement & Traversal ===
#define OFF_TRAVERSAL_START_TIME 0x2bc8
#define OFF_TRAVERSAL_PROGRESS 0x2bc4
#define OFF_Wall_RunStart_TIME 0x36fc
#define OFF_Wall_RunClear_TIME 0x3700

// === Player Identity ===
#define OFF_UID 0x25a8
#define OFF_NucleusId 0x25b0
#define OFF_VIEWMODEL 0x2de0
#define OFF_MODELNAME 0x0030

// === Input Buttons (Direct Memory) ===
#define OFF_INATTACK 0x40d9468
#define OFF_IN_JUMP 0x40d9560
#define OFF_IN_DUCK 0x40d9658
#define OFF_IN_FORWARD 0x40d8ae0
#define OFF_IN_BACKWARD 0x40d8b08
#define OFF_IN_MOVELEFT 0x40d8ad0
#define OFF_IN_MOVERIGHT 0x40d8af8
#define OFF_IN_RELOAD 0x40d94a8
#define OFF_IN_ZOOM 0x40d95e0

// === Grapple & Mobility ===
#define OFF_GRAPPLE 0x2d08
#define OFF_GRAPPLEACTIVED 0x2d90
#define OFF_GRAPPLEATTACHED 0x48

// === Flags & State ===
#define OFF_FLAGS 0x00c8
#define OFF_SET_FLAGS 0x00c8
#define OFF_SignifierName 0x0470
#define OFF_SET_SKYDRIVESTATE 0x484c
#define OFF_SET_IN_DUCKSTATE 0x2ab8

// === Netvar & Network ===
#define OFF_NETVAR_TABLE_PTR 0x8f35400
#define OFF_NETVAR_GLOBAL 0x47e0
#define OFF_NETVAR_RANGES 0x0b72
#define OFF_NETVAR_INT32S 0x0bb8

// === Additional Core Pointers ===
#define OFF_CHLCLIENT 0x28bffb0
#define OFF_CLIENTSTATE 0x2d9b60
#define OFF_GLOBALVARS 0x1f59cc0
#define OFF_SIGNONSTATE 0x1f5a02c
#define OFF_NETCHANNEL 0x1f59fd0
#define OFF_CINPUT 0x29436e0
#define OFF_LOCALPLAYER_HANDLE 0x2513bc8
#define OFF_HIGHLIGHTSETTING 0x6d48f30
#define OFF_GLOW_ENABLE 0x26c
#define OFF_GLOW_THROUGH_WALL 0x26c
#define OFF_GLOW_HIGHLIGHT_ID 0x29C
#define OFF_HIGHLIGHT_TYPE_SIZE 0x34
#define OFF_GLOW_FIX 0x278
#define OFF_GLOW_DISTANCE 0x294

// === Misc ===
#define OFF_M_VECABSORIGIN 0x17c
#define OFF_COMMANDNUMBER 0x1bfc95c

// === Compatibility Aliases (pour le code existant) ===
#define OFF_iHealth OFF_HEALTH
#define OFF_iMaxHealth OFF_MAXHEALTH
#define OFF_shieldHealth OFF_SHIELD
#define OFF_shieldHealthMax OFF_MAXSHIELD
#define OFF_iTeamNum OFF_TEAM_NUMBER
#define OFF_lifeState OFF_LIFE_STATE
#define OFF_VecAbsOrigin OFF_LOCAL_ORIGIN
#define OFF_BoneMatrix OFF_BONES
#define OFF_VIEW_RENDER OFF_VIEWRENDER
#define OFF_VIEW_MATRIX OFF_VIEWMATRIX

// Bone IDs pour Apex Legends
enum BoneId {
    BONE_HEAD = 8,
    BONE_NECK = 7,
    BONE_CHEST = 6,
    BONE_PELVIS = 5,

    BONE_L_SHOULDER = 13,
    BONE_L_ELBOW = 14,
    BONE_L_HAND = 15,

    BONE_R_SHOULDER = 40,
    BONE_R_ELBOW = 41,
    BONE_R_HAND = 42,

    BONE_L_HIP = 71,
    BONE_L_KNEE = 72,
    BONE_L_FOOT = 73,

    BONE_R_HIP = 78,
    BONE_R_KNEE = 79,
    BONE_R_FOOT = 80
};

// Armor Types
enum ArmorType {
    ARMOR_NONE = 0,
    ARMOR_WHITE = 1,
    ARMOR_BLUE = 2,
    ARMOR_PURPLE = 3,
    ARMOR_RED = 4,
    ARMOR_GOLD = 5
};