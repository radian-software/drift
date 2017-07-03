#include <SDL.h>

#include <string>

////////////////////////////////////////////////////////////////////////////////
//// Enums

enum KeyPressSurfaces
{
  KEY_PRESS_SURFACE_DEFAULT,
  KEY_PRESS_SURFACE_UP,
  KEY_PRESS_SURFACE_DOWN,
  KEY_PRESS_SURFACE_LEFT,
  KEY_PRESS_SURFACE_RIGHT,
  KEY_PRESS_SURFACE_COUNT,
};

////////////////////////////////////////////////////////////////////////////////
//// Constants

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

////////////////////////////////////////////////////////////////////////////////
//// Global variables

SDL_Window *gWindow = NULL;
SDL_Surface *gScreenSurface = NULL;
SDL_Surface *gKeyPressSurfaces[KEY_PRESS_SURFACE_COUNT];
SDL_Surface *gCurrentSurface = NULL;

////////////////////////////////////////////////////////////////////////////////
//// Function declarations

bool init()
{
  if (SDL_Init(SDL_INIT_VIDEO) < 0)
  {
    printf("SDL could not be initialized: %s\n", SDL_GetError());
    return false;
  }

  gWindow = SDL_CreateWindow("SDL Tutorial", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

  if (gWindow == NULL)
  {
    printf("Window could not be created: %s\n", SDL_GetError());
    return false;
  }

  gScreenSurface = SDL_GetWindowSurface(gWindow);
  return true;
}

SDL_Surface *loadSurface(std::string path)
{
  SDL_Surface *rawSurface = SDL_LoadBMP(path.c_str());
  if (rawSurface == NULL)
  {
    printf("Unable to load image %s: %s\n", path.c_str(), SDL_GetError());
    return NULL;
  }

  SDL_Surface *optimizedSurface = SDL_ConvertSurface(rawSurface, gScreenSurface->format, 0);
  if (optimizedSurface == NULL)
  {
    printf("Unable to optimize image %s: %s\n", path.c_str(), SDL_GetError());
    return NULL;
  }

  return optimizedSurface;
}

bool loadMedia()
{
  for (int surface = 0; surface < KEY_PRESS_SURFACE_COUNT; surface++)
  {
    std::string path;
    switch (surface)
    {
    case KEY_PRESS_SURFACE_DEFAULT:
      path = "resources/press.bmp";
      break;
    case KEY_PRESS_SURFACE_UP:
      path = "resources/up.bmp";
      break;
    case KEY_PRESS_SURFACE_DOWN:
      path = "resources/down.bmp";
      break;
    case KEY_PRESS_SURFACE_LEFT:
      path = "resources/left.bmp";
      break;
    case KEY_PRESS_SURFACE_RIGHT:
      path = "resources/right.bmp";
      break;
    default:
      printf("Internal error: unexpected KeyPressSurfaces value\n");
      return false;
    }
    gKeyPressSurfaces[surface] = loadSurface(path);
    if (gKeyPressSurfaces[surface] == NULL)
    {
      return false;
    }
  }
  return true;
}

void close()
{
  for (int surface = 0; surface < KEY_PRESS_SURFACE_COUNT; surface++)
  {
    SDL_FreeSurface(gKeyPressSurfaces[surface]);
    gKeyPressSurfaces[surface] = NULL;
  }

  SDL_DestroyWindow(gWindow);
  gWindow = NULL;

  SDL_Quit();
}

int main(int argc, char* args[])
{
  int returnCode;

  if (!(init() && loadMedia()))
  {
    printf("Initialization failed. Aborting.\n");
    returnCode = 1;
  }
  else
  {
    bool quit = false;
    gCurrentSurface = gKeyPressSurfaces[KEY_PRESS_SURFACE_DEFAULT];
    while (!quit)
    {
      SDL_Event e;
      while (SDL_PollEvent(&e) != 0)
      {
        switch (e.type)
        {
        case SDL_QUIT:
          quit = true;
          break;
        case SDL_KEYDOWN:
          switch (e.key.keysym.sym)
          {
          case SDLK_UP:
            gCurrentSurface = gKeyPressSurfaces[KEY_PRESS_SURFACE_UP];
            break;
          case SDLK_DOWN:
            gCurrentSurface = gKeyPressSurfaces[KEY_PRESS_SURFACE_DOWN];
            break;
          case SDLK_LEFT:
            gCurrentSurface = gKeyPressSurfaces[KEY_PRESS_SURFACE_LEFT];
            break;
          case SDLK_RIGHT:
            gCurrentSurface = gKeyPressSurfaces[KEY_PRESS_SURFACE_RIGHT];
            break;
          default:
            gCurrentSurface = gKeyPressSurfaces[KEY_PRESS_SURFACE_DEFAULT];
            break;
          }
        }
        if (quit) break;
      }
      if (quit) break;
      SDL_BlitSurface(gCurrentSurface, NULL, gScreenSurface, NULL);
      SDL_UpdateWindowSurface(gWindow);
    }

    returnCode = 0;
  }

  close();
  return returnCode;
}
