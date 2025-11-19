#include <iostream>

#include "SDL3/SDL.h"
// #include "SDL3_image/SDL_image.h"
// #include "SDL3_ttf/SDL_ttf.h"
// #include "SDL3_mixer/SDL_mixer.h"
// #include "SDL3_net/SDL_net.h"
// #include "SDL3_rtf/SDL_rtf.h"

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

#include "flecs.h"

SDL_Window *g_pWindow = nullptr;
SDL_Renderer *g_pRenderer = nullptr;

int WIN_WIDTH = 1280;
int WIN_HEIGHT = 800;

float imgui_scale = 1.0f;

bool is_running = false;

//! TMP
float rect_wh = 100.0f;
int button_clicked_inc = 0;

bool initTheThing()
{
  //? SDL - Init
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS) <= 0)
  {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SDL init :: %s\n", SDL_GetError());
    return false;
  }

  //? SDL - Create Window
  g_pWindow = SDL_CreateWindow("Demo with SDL3", WIN_WIDTH, WIN_HEIGHT, SDL_WINDOW_ALWAYS_ON_TOP);
  if (g_pWindow == NULL)
  {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SDL window :: %s\n", SDL_GetError());
    return false;
  }

  //? SDL - Create Renderer
  g_pRenderer = SDL_CreateRenderer(g_pWindow, NULL);
  if (g_pRenderer == NULL)
  {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SDL renderer :: %s\n", SDL_GetError());
    return false;
  }

  //? ImGui
  //? ImGui
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();

  //? ImGui IO
  ImGui::GetStyle().ScaleAllSizes(imgui_scale);
  ImGui::GetIO().FontGlobalScale = imgui_scale;

  //? ImGui SDL backend
  ImGui_ImplSDL3_InitForSDLRenderer(g_pWindow, g_pRenderer);
  ImGui_ImplSDLRenderer3_Init(g_pRenderer);

  //...
  is_running = true;
  return true;
}

void handle_inputs()
{
  SDL_Event event;
  while (SDL_PollEvent(&event))
  {
    ImGui_ImplSDL3_ProcessEvent(&event); //? Forward event to ImGui

    if (event.type == SDL_EVENT_QUIT)
    {
      is_running = false;
    }

    if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
    {
      is_running = false;
    }
  }
}

void cleanupTheThing()
{
  //? ImGui
  ImGui_ImplSDLRenderer3_Shutdown();
  ImGui_ImplSDL3_Shutdown();
  ImGui::DestroyContext();

  //? SDL
  SDL_DestroyWindow(g_pWindow);
  SDL_DestroyRenderer(g_pRenderer);
  SDL_Quit();
}

int main(int argc, char *args[])
{
  //? Init SDL
  if (!initTheThing())
  {
    return 1;
  }

  //? Game loop
  while (is_running)
  {
    handle_inputs();

    //? Clear Renderer
    SDL_SetRenderDrawColor(g_pRenderer, 255, 255, 255, 255);
    SDL_RenderClear(g_pRenderer);

    //? Draw a Rect
    SDL_SetRenderDrawColor(g_pRenderer, 0, 0, 0, 255);
    SDL_FRect rect = {100.0f, 100.0f, rect_wh, rect_wh};
    SDL_RenderRect(g_pRenderer, &rect);

    //? ImGui - Start of the Frame
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    //? ImGui - the window
    bool imGuiWinOpen = true;
    ImGui::Begin("ImGui window", &imGuiWinOpen);
    // ImGui::SetWindowPos(ImVec2(475, 250));
    // ImGui::SetWindowSize(ImVec2(240, 90));

    //? ImGui - Button
    if (ImGui::Button("Click me!", ImVec2(100, 25)))
    {
      std::cout << "The button was clicked " << ++button_clicked_inc << " times" << std::endl;
    }

    //? ImGui - Text input of type float
    if (ImGui::InputFloat("Rect size", &rect_wh))
    {
      std::cout << "The input int :: " << rect_wh << std::endl;
    }

    ImGui::End();

    //? ImGui - End of the Frame
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), g_pRenderer);

    //? Present to the view
    SDL_RenderPresent(g_pRenderer);
  }

  cleanupTheThing();

  //...
  return 0;
}
