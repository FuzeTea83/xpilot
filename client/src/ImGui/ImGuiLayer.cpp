#include "ImGuiLayer.h"

#include <filesystem>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

SDL_Renderer* ImGuiLayer::s_Renderer = nullptr;

#define BIND_FN(fn) [this](auto&&... args) -> decltype(auto) { return this->fn(std::forward<decltype(args)>(args)...); }

void ImGuiLayer::Init(SDL_Window* window, SDL_Renderer* renderer)
{
    s_Renderer = renderer;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();
	SetStyle();

    ImFontConfig config;
    config.OversampleH = 3;
    config.OversampleV = 3;
    config.PixelSnapH = true;

    float baseSize = 16.f;
    io.FontDefault = io.Fonts->AddFontFromFileTTF("client/assets/fonts/Inter_18pt-Regular.ttf", baseSize, &config);

    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);
}

void ImGuiLayer::Shutdown()
{
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

void ImGuiLayer::BeginFrame()
{
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

void ImGuiLayer::EndFrame()
{
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), s_Renderer);
}

void ImGuiLayer::OnEvent(Event& event)
{
    ImGui_ImplSDL3_ProcessEvent(event.SDLEvent);
}

void ImGuiLayer::SetStyle()
{
ImGuiStyle& style = ImGui::GetStyle();
		auto& colors = style.Colors;

		// Style
		style.WindowPadding = ImVec2(12, 12);
		style.FramePadding = ImVec2(6, 6);
		style.ItemSpacing = ImVec2(8, 6);
		style.ItemInnerSpacing = ImVec2(6, 6);
		style.ScrollbarSize = 16.0f;
		style.GrabMinSize = 8.0f;

		// Rounding
		style.WindowRounding = 8.0f;
		style.ChildRounding = 6.0f;
		style.FrameRounding = 6.0f;
		style.PopupRounding = 6.0f;
		style.ScrollbarRounding = 12.0f;
		style.GrabRounding = 4.0f;
		style.TabRounding = 6.0f;

		// Alignement
		style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
		style.WindowMenuButtonPosition = ImGuiDir_None;
		style.ColorButtonPosition = ImGuiDir_Right;
		style.ButtonTextAlign = ImVec2(0.5f, 0.5f);
		style.SelectableTextAlign = ImVec2(0.0f, 0.5f);

		// Border
		style.WindowBorderSize = 1.0f;
		style.ChildBorderSize = 1.0f;
		style.PopupBorderSize = 1.0f;
		style.FrameBorderSize = 0.0f;
		style.TabBorderSize = 0.0f;

		// Main
		colors[ImGuiCol_WindowBg] = ImVec4(0.119f, 0.123f, 0.129f, 1.0f);
		colors[ImGuiCol_PopupBg] = ImVec4(0.08f, 0.08f, 0.10f, 0.94f);
		colors[ImGuiCol_Border] = ImVec4(0.15f, 0.16f, 0.18f, 1.00f);
		colors[ImGuiCol_FrameBg] = ImVec4(0.15f, 0.16f, 0.18f, 1.0f);
		colors[ImGuiCol_FrameBgHovered] = ImVec4(0.19f, 0.20f, 0.22f, 1.0f);
		colors[ImGuiCol_FrameBgActive] = ImVec4(0.24f, 0.25f, 0.29f, 1.0f);

		// Menu Bars
		colors[ImGuiCol_MenuBarBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);

		// Titles
		colors[ImGuiCol_TitleBg] = ImVec4(0.09f, 0.09f, 0.09f, 1.00f);
		colors[ImGuiCol_TitleBgActive] = ImVec4(0.12f, 0.30f, 0.35f, 1.00f);
		colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.09f, 0.09f, 0.11f, 0.75f);

		// Accent colors
		ImVec4 accentColor = ImVec4(0.18f, 0.59f, 0.71f, 1.00f);         // Main accent
		ImVec4 accentColorHovered = ImVec4(0.22f, 0.65f, 0.77f, 1.00f);  // Lighter shade
		ImVec4 accentColorActive = ImVec4(0.15f, 0.51f, 0.63f, 1.00f);   // Darker shade
		ImVec4 accentColorTransparent = ImVec4(0.18f, 0.59f, 0.71f, 0.40f); // Transparent version

		// Interactive elements
		colors[ImGuiCol_CheckMark] = accentColor;
		colors[ImGuiCol_SliderGrab] = accentColor;
		colors[ImGuiCol_SliderGrabActive] = accentColorActive;
		colors[ImGuiCol_Button] = accentColorTransparent;
		colors[ImGuiCol_ButtonHovered] = accentColorHovered;
		colors[ImGuiCol_ButtonActive] = accentColorActive;

		// Headers
		colors[ImGuiCol_Header] = ImVec4(0.18f, 0.59f, 0.71f, 0.31f);
		colors[ImGuiCol_HeaderHovered] = ImVec4(0.22f, 0.65f, 0.77f, 0.40f);
		colors[ImGuiCol_HeaderActive] = ImVec4(0.15f, 0.51f, 0.63f, 0.50f);

		// Tabs
		colors[ImGuiCol_Tab] = ImVec4(0.11f, 0.27f, 0.32f, 0.80f);
		colors[ImGuiCol_TabHovered] = accentColorHovered;
		colors[ImGuiCol_TabActive] = ImVec4(0.18f, 0.59f, 0.71f, 0.84f);
		colors[ImGuiCol_TabSelected] = accentColor;
		colors[ImGuiCol_TabSelectedOverline].w = 0.0f;
		colors[ImGuiCol_TabUnfocused] = ImVec4(0.13f, 0.14f, 0.16f, 0.97f);
		colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.15f, 0.44f, 0.53f, 0.89f);

		// Resizing
		colors[ImGuiCol_ResizeGrip] = ImVec4(0.18f, 0.59f, 0.71f, 0.20f);
		colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.22f, 0.65f, 0.77f, 0.67f);
		colors[ImGuiCol_ResizeGripActive] = ImVec4(0.15f, 0.51f, 0.63f, 0.95f);

		// Text and selection
		colors[ImGuiCol_Text] = ImVec4(0.95f, 0.95f, 0.95f, 1.00f);
		colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
		colors[ImGuiCol_TextSelectedBg] = ImVec4(0.18f, 0.59f, 0.71f, 0.35f);

		// Separators
		colors[ImGuiCol_Separator] = ImVec4(0.2f, 0.22f, 0.25f, 1.0f);
		colors[ImGuiCol_SeparatorHovered] = ImVec4(0.22f, 0.65f, 0.77f, 0.78f);
		colors[ImGuiCol_SeparatorActive] = ImVec4(0.15f, 0.51f, 0.63f, 1.00f);

		// Scrollbar
		colors[ImGuiCol_ScrollbarBg] = ImVec4(0.02f, 0.02f, 0.02f, 0.53f);
		colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.31f, 0.31f, 0.31f, 1.00f);
		colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.41f, 0.41f, 0.41f, 1.00f);
		colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.51f, 0.51f, 0.51f, 1.00f);
}
