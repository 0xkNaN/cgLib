#include <iostream>

#include <SDL3/SDL.h>
// #include <SDL3_image/SDL_image.h>
// #include <SDL3_ttf/SDL_ttf.h>
// #include <SDL3_mixer/SDL_mixer.h>
// #include <SDL3_net/SDL_net.h>
// #include <SDL3_rtf/SDL_rtf.h>

SDL_Window *g_pWindow = nullptr;
SDL_Renderer *g_pRenderer = nullptr;

int main(int argc, char *args[])
{
  //? Init SDL
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS) <= 0)
  {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SDL init :: %s\n", SDL_GetError());
    return 1;
  }

  //? Create Window
  g_pWindow = SDL_CreateWindow("Demo with SDL3", 640, 480, SDL_WINDOW_ALWAYS_ON_TOP);
  if (g_pWindow == NULL)
  {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SDL window :: %s\n", SDL_GetError());
    return 1;
  }

  //? Create Renderer
  g_pRenderer = SDL_CreateRenderer(g_pWindow, NULL);
  if (g_pRenderer == NULL)
  {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "SDL renderer :: %s\n", SDL_GetError());
    return 1;
  }

  //? Draw
  SDL_SetRenderDrawColor(g_pRenderer, 255, 255, 255, 255);
  SDL_RenderClear(g_pRenderer);
  SDL_RenderPresent(g_pRenderer);

  //! TMP
  SDL_Delay(10000);
  SDL_Quit();

  //...
  return 0;
}
