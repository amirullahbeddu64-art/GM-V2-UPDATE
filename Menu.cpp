#include "imgui.h"
#include <string.h>

// State
bool aimbot = false, silent_aim = false, aim_head = false, aim_body = false;
float fov = 47.0f;
bool esp_box = false, esp_line = false, esp_health = false, esp_name = false, esp_distance = false;

void DrawMenu() {
    ImGui::SetNextWindowSize(ImVec2(350, 450), ImGuiCond_FirstUseEver);
    ImGui::Begin("GM MODS V2", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize);

    // TAB COMBAT
    if (ImGui::CollapsingHeader("Combat", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Checkbox("Aimbot", &aimbot);
        ImGui::Checkbox("Silent Aim", &silent_aim);
        ImGui::Checkbox("Aim Head", &aim_head);
        ImGui::Checkbox("Aim Body", &aim_body);
        ImGui::SliderFloat("FOV", &fov, 10.0f, 180.0f, "%.0f");
    }

    // TAB VISUALS
    if (ImGui::CollapsingHeader("Visuals", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Checkbox("ESP Box", &esp_box);
        ImGui::Checkbox("ESP Line", &esp_line);
        ImGui::Checkbox("ESP Health", &esp_health);
        ImGui::Checkbox("ESP Name", &esp_name);
        ImGui::Checkbox("ESP Distance", &esp_distance);
    }

    ImGui::End();
}
