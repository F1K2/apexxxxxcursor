// overlay/Menu.hpp - Version simplifiée et organisée
#pragma once
#include "../OS-ImGui/imgui/imgui.h"
#include "../game/Config.hpp"
#include "../game/Aimbot.hpp"
#include "../game/SpectatorDetection.hpp"
#include "../globals.hpp"
#include <chrono>
#include <vector>
#include <string>
#include <mutex>
#include <deque>

namespace Menu
{
    // ===== GESTION DES LOGS =====
    class LogSystem {
    private:
        std::deque<std::string> logs;
        std::mutex mutex;
        static constexpr size_t MAX_LOGS = 150;

    public:
        static LogSystem& Get() {
            static LogSystem instance;
            return instance;
        }

        void Add(const std::string& msg) {
            std::lock_guard<std::mutex> lock(mutex);
            logs.push_back(msg);
            if (logs.size() > MAX_LOGS) {
                logs.pop_front();
            }
        }

        std::vector<std::string> GetAll() {
            std::lock_guard<std::mutex> lock(mutex);
            return std::vector<std::string>(logs.begin(), logs.end());
        }

        void Clear() {
            std::lock_guard<std::mutex> lock(mutex);
            logs.clear();
        }
    };

    inline void AddLog(const std::string& msg) {
        LogSystem::Get().Add(msg);
    }

    inline std::vector<std::string> GetLogs() {
        return LogSystem::Get().GetAll();
    }

    // ===== CALCUL FPS =====
    inline float GetFPS() {
        static auto lastTime = std::chrono::steady_clock::now();
        static int frameCount = 0;
        static float fps = 0.0f;

        frameCount++;
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration<float>(now - lastTime).count();

        if (elapsed >= 0.5f) {
            fps = frameCount / elapsed;
            frameCount = 0;
            lastTime = now;
        }
        return fps;
    }

    // ===== STYLE =====
    inline void ApplyStyle() {
        ImGuiStyle& style = ImGui::GetStyle();
        ImVec4* colors = style.Colors;

        // Couleurs modernes et discrètes
        colors[ImGuiCol_Text] = ImVec4(0.95f, 0.95f, 0.95f, 1.00f);
        colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
        colors[ImGuiCol_WindowBg] = ImVec4(0.06f, 0.06f, 0.08f, 0.95f);
        colors[ImGuiCol_ChildBg] = ImVec4(0.08f, 0.08f, 0.10f, 1.00f);
        colors[ImGuiCol_PopupBg] = ImVec4(0.08f, 0.08f, 0.10f, 0.95f);
        colors[ImGuiCol_Border] = ImVec4(0.25f, 0.25f, 0.30f, 0.80f);
        colors[ImGuiCol_FrameBg] = ImVec4(0.12f, 0.12f, 0.15f, 1.00f);
        colors[ImGuiCol_FrameBgHovered] = ImVec4(0.18f, 0.18f, 0.22f, 1.00f);
        colors[ImGuiCol_FrameBgActive] = ImVec4(0.22f, 0.22f, 0.28f, 1.00f);
        colors[ImGuiCol_TitleBg] = ImVec4(0.04f, 0.04f, 0.06f, 1.00f);
        colors[ImGuiCol_TitleBgActive] = ImVec4(0.08f, 0.08f, 0.12f, 1.00f);
        colors[ImGuiCol_Button] = ImVec4(0.15f, 0.15f, 0.20f, 1.00f);
        colors[ImGuiCol_ButtonHovered] = ImVec4(0.22f, 0.22f, 0.30f, 1.00f);
        colors[ImGuiCol_ButtonActive] = ImVec4(0.28f, 0.28f, 0.38f, 1.00f);
        colors[ImGuiCol_Header] = ImVec4(0.18f, 0.18f, 0.25f, 1.00f);
        colors[ImGuiCol_HeaderHovered] = ImVec4(0.22f, 0.22f, 0.32f, 1.00f);
        colors[ImGuiCol_HeaderActive] = ImVec4(0.28f, 0.28f, 0.40f, 1.00f);
        colors[ImGuiCol_CheckMark] = ImVec4(0.40f, 0.70f, 1.00f, 1.00f);
        colors[ImGuiCol_SliderGrab] = ImVec4(0.40f, 0.70f, 1.00f, 1.00f);
        colors[ImGuiCol_SliderGrabActive] = ImVec4(0.50f, 0.80f, 1.00f, 1.00f);
        colors[ImGuiCol_Tab] = ImVec4(0.12f, 0.12f, 0.18f, 1.00f);
        colors[ImGuiCol_TabHovered] = ImVec4(0.22f, 0.22f, 0.32f, 1.00f);
        colors[ImGuiCol_TabActive] = ImVec4(0.18f, 0.18f, 0.28f, 1.00f);

        style.WindowRounding = 6.0f;
        style.FrameRounding = 4.0f;
        style.GrabRounding = 4.0f;
        style.Alpha = 0.96f;
    }

    // ===== HEADER =====
    inline void DrawHeader() {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.6f, 0.75f, 0.9f, 1.0f));
        ImGui::Text("ESP & Assist System");
        ImGui::PopStyleColor();

        ImGui::SameLine(ImGui::GetWindowWidth() - 80);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.5f, 0.5f, 0.6f, 1.0f));
        ImGui::Text("v4.1");
        ImGui::PopStyleColor();

        if (SpectatorDetection::IsBeingWatched()) {
            ImGui::SameLine();
            ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), " ⚠️");
        }

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
    }

    // ===== STATUS BAR =====
    inline void DrawStatusBar() {
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.6f, 0.6f, 0.7f, 1.0f));
        ImGui::Text("FPS: %.0f", GetFPS());

        if (SpectatorDetection::GetSpectatorCount() > 0) {
            ImGui::SameLine(ImGui::GetWindowWidth() - 180);
            ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "Watched: %d",
                SpectatorDetection::GetSpectatorCount());
        }
        ImGui::PopStyleColor();
    }

    // ===== INPUT =====
    inline void HandleInput() {
        static bool insertPressed = false;
        static bool endPressed = false;

        const bool insertDown = (GetAsyncKeyState(VK_INSERT) & 0x8000) != 0;
        const bool endDown = (GetAsyncKeyState(VK_END) & 0x8000) != 0;

        if (insertDown && !insertPressed) {
            cfg.showMenu = !cfg.showMenu;
            HijackedOverlay::SetInteractive(cfg.showMenu);
        }
        insertPressed = insertDown;

        if (endDown && !endPressed) {
            isRunning = false;
        }
        endPressed = endDown;
    }

    // ===== RENDER =====
    inline void Render() {
        HandleInput();

        if (!cfg.showMenu) return;

        static bool initialized = false;
        if (!initialized) {
            ApplyStyle();
            initialized = true;
        }

        ImGui::SetNextWindowSize(ImVec2(700, 580), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowPos(ImVec2(100, 100), ImGuiCond_FirstUseEver);

        ImGui::Begin("Control Panel", &cfg.showMenu, ImGuiWindowFlags_NoCollapse);

        DrawHeader();

        if (ImGui::BeginTabBar("MainTabs"))
        {
            // ===== TAB ESP =====
            if (ImGui::BeginTabItem("ESP"))
            {
                ImGui::BeginChild("ESPChild", ImVec2(0, -40), true);

                ImGui::SeparatorText("Main Settings");
                ImGui::Checkbox("Enable ESP", &cfg.enableESP);

                ImGui::Spacing();
                ImGui::SeparatorText("Visual Elements");
                ImGui::Checkbox("Boxes", &cfg.showBoxes);
                if (cfg.showBoxes) {
                    ImGui::Indent();
                    const char* types[] = { "Cornered", "Full", "Filled", "3D" };
                    ImGui::Combo("Style", &cfg.boxType, types, 4);
                    ImGui::SliderFloat("Thickness", &cfg.boxThickness, 0.5f, 3.0f);
                    ImGui::ColorEdit3("Color", (float*)&cfg.boxColor, ImGuiColorEditFlags_NoInputs);
                    ImGui::Unindent();
                }

                ImGui::Spacing();
                ImGui::Checkbox("Skeleton", &cfg.showSkeleton);
                ImGui::Checkbox("Snaplines", &cfg.snaplines);
                ImGui::Checkbox("Head Dot", &cfg.headdot);

                ImGui::Spacing();
                ImGui::SeparatorText("Information Display");
                ImGui::Checkbox("Player Name", &cfg.espName);
                ImGui::Checkbox("Distance", &cfg.espDistance);
                ImGui::Checkbox("Health Bar", &cfg.espHealth);
                ImGui::Checkbox("Shield Bar", &cfg.showShieldBar);

                ImGui::Spacing();
                ImGui::SeparatorText("Advanced Info");
                ImGui::Checkbox("Weapon Info", &cfg.showWeaponInfo);
                ImGui::SameLine();
                ImGui::TextDisabled("(?)");
                if (ImGui::IsItemHovered()) {
                    ImGui::SetTooltip("Shows weapon name and ammo");
                }

                ImGui::Checkbox("Armor Info", &cfg.showArmorInfo);
                ImGui::SameLine();
                ImGui::TextDisabled("(?)");
                if (ImGui::IsItemHovered()) {
                    ImGui::SetTooltip("Shows armor type and shield amount");
                }

                ImGui::Checkbox("Knocked Status", &cfg.showKnockedStatus);

                ImGui::Spacing();
                ImGui::SeparatorText("Filters");
                ImGui::Checkbox("Team Check", &cfg.espTeamCheck);
                ImGui::Checkbox("Visible Only", &cfg.espVisibleOnly);
                ImGui::Checkbox("Skip Knocked", &cfg.skipKnockedPlayers);

                ImGui::Spacing();
                ImGui::SeparatorText("Performance");
                ImGui::SliderFloat("Max Distance", &cfg.espMaxDistance, 50.0f, 500.0f, "%.0fm");
                ImGui::SliderFloat("Opacity", &cfg.espAlpha, 0.2f, 1.0f);
                ImGui::SliderInt("Max Players", &cfg.maxPlayers, 10, 60);

                ImGui::EndChild();
                ImGui::EndTabItem();
            }

            // ===== TAB AIMBOT =====
            if (ImGui::BeginTabItem("Assist"))
            {
                ImGui::BeginChild("AimbotChild", ImVec2(0, -40), true);

                ImGui::SeparatorText("Aim Assist");
                ImGui::Checkbox("Enable", &cfg.aimbotEnabled);
                if (cfg.aimbotEnabled) {
                    ImGui::SameLine();
                    ImGui::TextColored(ImVec4(1.0f, 0.7f, 0.2f, 1.0f), "Active");
                }

                ImGui::Spacing();
                ImGui::SeparatorText("Settings");
                ImGui::SliderFloat("FOV", &cfg.aimbotFOV, 5.0f, 90.0f, "%.0f°");
                ImGui::SliderFloat("Smoothness", &cfg.aimbotSmooth, 1.0f, 20.0f, "%.1f");
                ImGui::SliderFloat("Max Range", &cfg.maxDistance, 10.0f, 300.0f, "%.0fm");

                ImGui::Spacing();
                ImGui::SeparatorText("Target");
                const char* bones[] = { "Head", "Neck", "Chest" };
                ImGui::Combo("Bone", &cfg.targetBone, bones, 3);

                ImGui::Spacing();
                ImGui::SeparatorText("Filters");
                ImGui::Checkbox("Visible Only", &cfg.aimbotVisibleOnly);
                ImGui::Checkbox("Team Check", &cfg.aimbotTeamCheck);
                ImGui::Checkbox("Skip Knocked", &cfg.aimbotSkipKnocked);

                ImGui::Spacing();
                ImGui::TextWrapped("Keybind: Right Mouse Button");
                ImGui::TextColored(ImVec4(1.0f, 0.7f, 0.2f, 1.0f),
                    "⚠️ Use responsibly");

                ImGui::EndChild();
                ImGui::EndTabItem();
            }

            // ===== TAB SECURITY =====
            if (ImGui::BeginTabItem("Security"))
            {
                ImGui::BeginChild("SecurityChild", ImVec2(0, -40), true);

                ImGui::SeparatorText("Spectator Detection");
                ImGui::Checkbox("Enable Alerts", &cfg.spectatorAlert);
                ImGui::Checkbox("Show Window", &cfg.spectatorWindow);
                ImGui::Checkbox("Auto Stealth", &cfg.autoStealthMode);
                ImGui::SameLine();
                ImGui::TextDisabled("(?)");
                if (ImGui::IsItemHovered()) {
                    ImGui::SetTooltip("Reduces ESP opacity when being watched");
                }

                ImGui::Spacing();
                ImGui::SeparatorText("Status");

                if (SpectatorDetection::IsBeingWatched()) {
                    ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f),
                        "⚠️ WATCHED BY %d PLAYER(S)",
                        SpectatorDetection::GetSpectatorCount());

                    ImGui::Spacing();
                    ImGui::Text("Spectators:");
                    ImGui::BeginChild("SpectatorList", ImVec2(0, 100), true);
                    for (const auto& spec : SpectatorDetection::currentSpectators) {
                        ImGui::BulletText("%s (Team %d)", spec.name.c_str(), spec.teamId);
                    }
                    ImGui::EndChild();
                }
                else {
                    ImGui::TextColored(ImVec4(0.3f, 1.0f, 0.3f, 1.0f),
                        "✓ No spectators");
                }

                ImGui::Spacing();
                ImGui::SeparatorText("Tips");
                ImGui::TextWrapped("• Spectators appear when someone watches you die");
                ImGui::TextWrapped("• Not all spectators are suspicious");
                ImGui::TextWrapped("• Auto stealth reduces detection risk");

                ImGui::EndChild();
                ImGui::EndTabItem();
            }

            // ===== TAB PRESETS =====
            if (ImGui::BeginTabItem("Presets"))
            {
                ImGui::BeginChild("PresetsChild", ImVec2(0, -40), true);

                ImGui::SeparatorText("Quick Configurations");

                if (ImGui::Button("Minimal ESP", ImVec2(200, 40))) {
                    cfg.showBoxes = true;
                    cfg.boxType = 0;
                    cfg.espName = false;
                    cfg.espDistance = true;
                    cfg.espHealth = true;
                    cfg.showShieldBar = false;
                    cfg.showWeaponInfo = false;
                    cfg.showArmorInfo = false;
                    cfg.showSkeleton = false;
                    cfg.snaplines = false;
                    cfg.espAlpha = 0.7f;
                    AddLog("[Preset] Minimal ESP loaded");
                }
                ImGui::TextWrapped("Simple boxes + distance + health");

                ImGui::Spacing();
                ImGui::Spacing();

                if (ImGui::Button("Balanced", ImVec2(200, 40))) {
                    cfg.showBoxes = true;
                    cfg.boxType = 1;
                    cfg.espName = true;
                    cfg.espDistance = true;
                    cfg.espHealth = true;
                    cfg.showShieldBar = true;
                    cfg.showWeaponInfo = false;
                    cfg.showArmorInfo = true;
                    cfg.showSkeleton = false;
                    cfg.snaplines = false;
                    cfg.espAlpha = 0.8f;
                    AddLog("[Preset] Balanced loaded");
                }
                ImGui::TextWrapped("Good balance of info without clutter");

                ImGui::Spacing();
                ImGui::Spacing();

                if (ImGui::Button("Full Information", ImVec2(200, 40))) {
                    cfg.showBoxes = true;
                    cfg.boxType = 2;
                    cfg.espName = true;
                    cfg.espDistance = true;
                    cfg.espHealth = true;
                    cfg.showShieldBar = true;
                    cfg.showWeaponInfo = true;
                    cfg.showArmorInfo = true;
                    cfg.showKnockedStatus = true;
                    cfg.showSkeleton = false;
                    cfg.snaplines = false;
                    cfg.espAlpha = 0.9f;
                    AddLog("[Preset] Full Info loaded");
                }
                ImGui::TextWrapped("All information displayed");

                ImGui::Spacing();
                ImGui::Spacing();

                if (ImGui::Button("Stealth Mode", ImVec2(200, 40))) {
                    cfg.showBoxes = true;
                    cfg.boxType = 0;
                    cfg.espName = false;
                    cfg.espDistance = true;
                    cfg.espHealth = false;
                    cfg.showShieldBar = false;
                    cfg.showWeaponInfo = false;
                    cfg.showArmorInfo = false;
                    cfg.showSkeleton = false;
                    cfg.snaplines = false;
                    cfg.headdot = false;
                    cfg.espAlpha = 0.4f;
                    cfg.reducedEffects = true;
                    AddLog("[Preset] Stealth mode loaded");
                }
                ImGui::TextWrapped("Minimal visual footprint");

                ImGui::EndChild();
                ImGui::EndTabItem();
            }

            ImGui::EndTabBar();
        }

        DrawStatusBar();
        ImGui::End();
    }
}