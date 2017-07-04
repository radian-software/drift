#include <SDL.h>

#include <string>

////////////////////////////////////////////////////////////////////////////////
//// Constants

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

////////////////////////////////////////////////////////////////////////////////
//// Global variables

SDL_Window *gWindow = NULL;
SDL_Surface *gScreenSurface = NULL;
SDL_Surface *gBackgroundImage = NULL;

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
  gBackgroundImage = loadSurface("resources/stretch.bmp");
  return gBackgroundImage != NULL;
}

void close()
{
  SDL_FreeSurface(gBackgroundImage);
  gBackgroundImage = NULL;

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
    SDL_Rect stretchRect;
    stretchRect.x = 0;
    stretchRect.y = 0;
    stretchRect.w = SCREEN_WIDTH;
    stretchRect.h = SCREEN_HEIGHT;
    while (!quit)
    {
      SDL_Event e;
      while (SDL_PollEvent(&e) != 0)
      {
        if (e.type == SDL_QUIT) {
          quit = true;
          break;
        }
      }
      if (quit) break;
      SDL_BlitScaled(gBackgroundImage, NULL, gScreenSurface, &stretchRect);
      SDL_UpdateWindowSurface(gWindow);
    }

    returnCode = 0;
  }

  close();
  return returnCode;
}
