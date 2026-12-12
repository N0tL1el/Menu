#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

#include "game/frontend/Menu.hpp"
#include "core/frontend/manager/UIManager.hpp"
#include "game/frontend/submenus/Settings/GUISettings.hpp"

namespace YimMenu
{
    namespace
    {
        constexpr ImVec4 kBackground{0.035f, 0.045f, 0.065f, 1.0f};
        constexpr ImVec4 kPanel{0.055f, 0.070f, 0.095f, 1.0f};
        constexpr ImVec4 kPanelHover{0.085f, 0.115f, 0.150f, 1.0f};
        constexpr ImVec4 kAccent{0.20f, 0.72f, 0.96f, 1.0f};
        constexpr ImVec4 kText{0.91f, 0.95f, 0.99f, 1.0f};
        constexpr ImVec4 kMuted{0.48f, 0.56f, 0.66f, 1.0f};

        ImVec4 Blend(const ImVec4& from, const ImVec4& to, float amount)
        {
            amount = std::clamp(amount, 0.0f, 1.0f);
            return ImVec4(
                from.x + (to.x - from.x) * amount,
                from.y + (to.y - from.y) * amount,
                from.z + (to.z - from.z) * amount,
                from.w + (to.w - from.w) * amount);
        }

        float AnimationStep(float deltaTime, float speed)
        {
            return 1.0f - std::exp(-speed * std::clamp(deltaTime, 0.0f, 0.1f));
        }
    }

    void RenderAuroraTheme()
    {
        SyncColorCommandsToStyle();

        ImGuiIO& io = ImGui::GetIO();
        const auto& submenus = UIManager::GetSubmenus();
        auto activeSubmenu = UIManager::GetActiveSubmenu();

        if (submenus.empty())
            return;

        const float windowWidth = std::min(980.0f, io.DisplaySize.x - 40.0f);
        const float windowHeight = std::min(620.0f, io.DisplaySize.y - 40.0f);
        const float bodyHeight = windowHeight - 92.0f;

        static float contentAnimation = 1.0f;
        const float animationStep = AnimationStep(io.DeltaTime, 13.0f);
        const float contentTarget = UIManager::ShowingContentWindow() ? 1.0f : 0.0f;
        contentAnimation += (contentTarget - contentAnimation) * animationStep;
        contentAnimation = std::clamp(contentAnimation, 0.0f, 1.0f);

        static std::vector<float> hoverAnimations;
        static std::vector<float> activeAnimations;
        hoverAnimations.resize(submenus.size(), 0.0f);
        activeAnimations.resize(submenus.size(), 0.0f);

        ImGui::SetNextWindowSize(ImVec2(windowWidth, windowHeight), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowPos(
            ImVec2((io.DisplaySize.x - windowWidth) * 0.5f, (io.DisplaySize.y - windowHeight) * 0.5f),
            ImGuiCond_FirstUseEver);

        ImGui::PushStyleColor(ImGuiCol_WindowBg, kBackground);
        ImGui::PushStyleColor(ImGuiCol_ChildBg, kPanel);
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.20f, 0.28f, 0.37f, 0.55f));
        ImGui::PushStyleColor(ImGuiCol_Button, kPanel);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, kPanelHover);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.10f, 0.25f, 0.34f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.08f, 0.22f, 0.30f, 0.75f));
        ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0.10f, 0.32f, 0.43f, 0.85f));
        ImGui::PushStyleColor(ImGuiCol_HeaderActive, ImVec4(0.12f, 0.40f, 0.54f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, kText);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 14.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 10.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 7.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8.0f, 7.0f));

        if (ImGui::Begin("##AuroraRoot", nullptr,
                ImGuiWindowFlags_NoTitleBar |
                ImGuiWindowFlags_NoCollapse |
                ImGuiWindowFlags_NoScrollbar))
        {
            const ImVec2 rootPos = ImGui::GetWindowPos();
            const ImVec2 rootSize = ImGui::GetWindowSize();
            ImDrawList* drawList = ImGui::GetWindowDrawList();

            // A restrained accent strip gives the header a little depth without costly effects.
            drawList->AddRectFilled(
                rootPos,
                ImVec2(rootPos.x + rootSize.x, rootPos.y + 3.0f),
                ImGui::ColorConvertFloat4ToU32(kAccent),
                2.0f);

            ImGui::SetCursorPos(ImVec2(22.0f, 17.0f));
            ImGui::TextColored(kAccent, "YIMMENU");
            ImGui::SameLine(0.0f, 8.0f);
            ImGui::TextDisabled("/");
            ImGui::SameLine(0.0f, 8.0f);
            ImGui::Text("AURORA");

            ImGui::SetCursorPos(ImVec2(rootSize.x - 190.0f, 19.0f));
            ImGui::TextDisabled("GTA V  /  STORY MODE");

            ImGui::SetCursorPos(ImVec2(18.0f, 54.0f));
            ImGui::Separator();

            ImGui::SetCursorPos(ImVec2(18.0f, 68.0f));
            if (ImGui::BeginChild("##AuroraSidebar", ImVec2(184.0f, bodyHeight), true))
            {
                ImGui::SetCursorPos(ImVec2(14.0f, 14.0f));
                ImGui::TextDisabled("NAVIGATION");
                ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 8.0f);

                for (size_t i = 0; i < submenus.size(); ++i)
                {
                    const auto& submenu = submenus[i];
                    if (!submenu)
                        continue;

                    const bool isActive = submenu == activeSubmenu;
                    hoverAnimations[i] += ((ImGui::IsMouseHoveringRect(
                        ImGui::GetCursorScreenPos(),
                        ImGui::GetCursorScreenPos() + ImVec2(ImGui::GetContentRegionAvail().x, 42.0f))
                        ? 1.0f : 0.0f) - hoverAnimations[i]) * animationStep;
                    activeAnimations[i] += ((isActive ? 1.0f : 0.0f) - activeAnimations[i]) * animationStep;

                    const ImVec2 rowPos = ImGui::GetCursorScreenPos();
                    const ImVec2 rowSize(ImGui::GetContentRegionAvail().x, 42.0f);
                    const std::string buttonId = "##AuroraNav" + std::to_string(i);

                    ImGui::PushID(static_cast<int>(i));
                    ImGui::InvisibleButton(buttonId.c_str(), rowSize);
                    const bool hovered = ImGui::IsItemHovered();
                    if (ImGui::IsItemClicked())
                    {
                        if (isActive)
                            UIManager::SetShowContentWindow(!UIManager::ShowingContentWindow());
                        else
                        {
                            UIManager::SetActiveSubmenu(submenu);
                            UIManager::SetShowContentWindow(true);
                            activeSubmenu = submenu;
                        }
                    }

                    // Re-evaluate after the click so the selected row responds immediately.
                    const bool selectedNow = submenu == UIManager::GetActiveSubmenu();
                    activeAnimations[i] += ((selectedNow ? 1.0f : 0.0f) - activeAnimations[i]) * animationStep;
                    hoverAnimations[i] += ((hovered ? 1.0f : 0.0f) - hoverAnimations[i]) * animationStep;

                    const ImVec4 rowColor = Blend(kPanel, kPanelHover,
                        std::max(hoverAnimations[i] * 0.72f, activeAnimations[i] * 0.95f));
                    drawList->AddRectFilled(
                        rowPos, rowPos + rowSize,
                        ImGui::ColorConvertFloat4ToU32(rowColor), 8.0f);

                    if (activeAnimations[i] > 0.01f)
                    {
                        const ImVec4 indicatorColor = Blend(
                            ImVec4(kAccent.x, kAccent.y, kAccent.z, 0.0f), kAccent, activeAnimations[i]);
                        drawList->AddRectFilled(
                            rowPos + ImVec2(3.0f, 10.0f),
                            rowPos + ImVec2(6.0f, 32.0f),
                            ImGui::ColorConvertFloat4ToU32(indicatorColor), 2.0f);
                    }

                    const ImU32 iconColor = ImGui::ColorConvertFloat4ToU32(
                        Blend(kMuted, kAccent, activeAnimations[i] * 0.85f));
                    const ImU32 labelColor = ImGui::ColorConvertFloat4ToU32(
                        Blend(kMuted, kText, activeAnimations[i]));

                    if (Menu::Font::g_AwesomeFont)
                    {
                        ImGui::PushFont(Menu::Font::g_AwesomeFont);
                        const ImVec2 iconSize = ImGui::CalcTextSize(submenu->m_Icon.c_str());
                        const ImVec2 iconPos(rowPos.x + 16.0f,
                            rowPos.y + (rowSize.y - iconSize.y) * 0.5f);
                        drawList->AddText(Menu::Font::g_AwesomeFont, 0.0f, iconPos,
                            iconColor, submenu->m_Icon.c_str());
                        ImGui::PopFont();
                    }

                    const ImVec2 labelPos(rowPos.x + 48.0f, rowPos.y + 13.0f);
                    drawList->AddText(labelPos, labelColor, submenu->m_Name.c_str());
                    ImGui::PopID();

                    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 4.0f);
                }

                ImGui::SetCursorPosY(std::max(ImGui::GetCursorPosY(), bodyHeight - 42.0f));
                ImGui::Separator();
                ImGui::TextDisabled("AURORA  /  UI THEME");
            }
            ImGui::EndChild();

            ImGui::SameLine(0.0f, 12.0f);
            if (ImGui::BeginChild("##AuroraMain", ImVec2(0.0f, bodyHeight), true))
            {
                if (contentAnimation > 0.025f && activeSubmenu)
                {
                    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, contentAnimation);
                    ImGui::SetCursorPos(ImVec2(20.0f, 16.0f));
                    ImGui::TextDisabled("CURRENT SECTION");
                    ImGui::SetCursorPosX(20.0f);
                    ImGui::Text("%s", activeSubmenu->m_Name.c_str());

                    ImGui::SetCursorPos(ImVec2(20.0f, 60.0f));
                    ImGui::Separator();

                    ImGui::SetCursorPos(ImVec2(20.0f, 72.0f));
                    if (ImGui::BeginChild("##AuroraCategories", ImVec2(0.0f, 48.0f), false,
                            ImGuiWindowFlags_NoScrollbar))
                    {
                        activeSubmenu->DrawCategorySelectors();
                    }
                    ImGui::EndChild();

                    ImGui::SetCursorPos(ImVec2(20.0f, 128.0f));
                    if (ImGui::BeginChild("##AuroraOptions", ImVec2(0.0f, 0.0f), false))
                    {
                        ImFont* optionsFont = UIManager::GetOptionsFont();
                        if (optionsFont)
                            ImGui::PushFont(optionsFont);

                        activeSubmenu->Draw();

                        if (optionsFont)
                            ImGui::PopFont();
                    }
                    ImGui::EndChild();
                    ImGui::PopStyleVar();
                }
                else
                {
                    ImGui::SetCursorPos(ImVec2(24.0f, 24.0f));
                    ImGui::TextDisabled("AURORA");
                    ImGui::SetCursorPos(ImVec2(24.0f, 52.0f));
                    ImGui::Text("Choose a section from the navigation.");
                    ImGui::SetCursorPos(ImVec2(24.0f, 82.0f));
                    ImGui::TextDisabled("Click the selected section again to collapse its panel.");
                }
            }
            ImGui::EndChild();
        }
        ImGui::End();

        ImGui::PopStyleVar(5);
        ImGui::PopStyleColor(10);
    }
}
