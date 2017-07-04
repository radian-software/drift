#include <SDL.h>
#include <SDL_image.h>

#include <stdio.h>
#include <string>

////////////////////////////////////////////////////////////////////////////////
//// Constants

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

////////////////////////////////////////////////////////////////////////////////
//// Global variables

SDL_Window *gWindow = NULL;
SDL_Renderer *gRenderer = NULL;
SDL_Texture *gTexture = NULL;

////////////////////////////////////////////////////////////////////////////////
//// Function declarations

bool init()
{
  if (SDL_Init(SDL_INIT_VIDEO) != 0)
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

  gRenderer = SDL_CreateRenderer(gWindow, -1, SDL_RENDERER_ACCELERATED);
  if (gRenderer == NULL)
  {
    printf("Rendered could not be created: %s\n", SDL_GetError());
    return false;
  }

  return true;
}

SDL_Texture *loadTexture(std::string path)
{
  SDL_Surface *surface = IMG_Load(path.c_str());
  if (surface == NULL)
  {
    printf("Unable to load image %s: %s\n", path.c_str(), SDL_GetError());
    return NULL;
  }

  SDL_Texture *texture = SDL_CreateTextureFromSurface(gRenderer, surface);
  if (texture == NULL)
  {
    printf("Unable to create texture for %s: %s\n", path.c_str(), SDL_GetError());
    return NULL;
  }

  SDL_FreeSurface(surface);
  return texture;
}

bool loadMedia()
{
  gTexture = loadTexture("resources/viewport.png");
  return gTexture != NULL;
}

void close()
{
  SDL_DestroyTexture(gTexture);
  gTexture = NULL;

  SDL_DestroyWindow(gWindow);
  gWindow = NULL;

  SDL_Quit();
}

int main(int argc, char* args[])
{
  int returnCode = 0;

  if (!(init() && loadMedia()))
  {
    returnCode = 1;
  }
  else
  {
    SDL_Rect topLeft = { 0, 0, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };
    SDL_Rect topRight = { SCREEN_WIDTH / 2, 0, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };
    SDL_Rect bottom = { 0, SCREEN_HEIGHT / 2, SCREEN_WIDTH, SCREEN_HEIGHT / 2 };

    SDL_RenderSetViewport(gRenderer, &topLeft);
    SDL_RenderCopy(gRenderer, gTexture, NULL, NULL);

    SDL_RenderSetViewport(gRenderer, &topRight);
    SDL_RenderCopy(gRenderer, gTexture, NULL, NULL);

    SDL_RenderSetViewport(gRenderer, &bottom);
    SDL_RenderCopy(gRenderer, gTexture, NULL, NULL);

    SDL_RenderPresent(gRenderer);

    while (true)
    {
      SDL_Event e;
      if (!SDL_WaitEvent(&e))
      {
        printf("Error while waiting for event: %s\n", SDL_GetError());
        returnCode = 1;
        break;
      }
      if (e.type == SDL_QUIT)
      {
        break;
      }
    }

  }

  close();
  return returnCode;
}
