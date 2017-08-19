#include "SDL.h"
#include "SDL_image.h"

#include <cstdio>
#include <string>

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

class LTexture
{
public:
  LTexture();
  ~LTexture();
  bool loadFromFile(std::string path);
  void free();
  void render(int x, int y);
  int getWidth();
  int getHeight();
private:
  SDL_Texture* mTexture;
  int mWidth;
  int mHeight;
};

SDL_Window *gWindow = NULL;
SDL_Renderer *gRenderer = NULL;

LTexture gFooTexture;
LTexture gBackgroundTexture;

LTexture::LTexture()
{
  mTexture = NULL;
  mWidth = 0;
  mHeight = 0;
}

LTexture::~LTexture()
{
  free();
}

bool LTexture::loadFromFile(std::string path)
{
  free();

  SDL_Surface *loadedSurface = IMG_Load(path.c_str());

  if (loadedSurface == NULL)
  {
    std::printf("Unable to load image %s: %s\n", path.c_str(), IMG_GetError());
    return false;
  }

  SDL_SetColorKey(loadedSurface, SDL_TRUE, SDL_MapRGB(loadedSurface->format, 0, 0xFF, 0xFF));

  mTexture = SDL_CreateTextureFromSurface(gRenderer, loadedSurface);

  if (mTexture == NULL)
  {
    std::printf("Unable to create texture from %s: %s\n", path.c_str(), SDL_GetError());
    return false;
  }

  mWidth = loadedSurface->w;
  mHeight = loadedSurface->h;

  SDL_FreeSurface(loadedSurface);

  return true;
}

void LTexture::free()
{
  if (mTexture != NULL)
  {
    SDL_DestroyTexture(mTexture);
    mTexture = NULL;
    mWidth = 0;
    mHeight = 0;
  }
}

void LTexture::render(int x, int y)
{
  SDL_Rect renderQuad = { x, y, mWidth, mHeight };
  SDL_RenderCopy(gRenderer, mTexture, NULL, &renderQuad);
}

int LTexture::getWidth()
{
  return mWidth;
}

int LTexture::getHeight()
{
  return mHeight;
}

bool init()
{
  if (SDL_Init(SDL_INIT_VIDEO) != 0)
  {
    std::printf("SDL could not be initialized: %s\n", SDL_GetError());
    return false;
  }

  gWindow = SDL_CreateWindow("SDL Tutorial", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
  if (gWindow == NULL)
  {
    std::printf("Window could not be created: %s\n", SDL_GetError());
    return false;
  }

  gRenderer = SDL_CreateRenderer(gWindow, -1, SDL_RENDERER_ACCELERATED);
  if (gRenderer == NULL)
  {
    std::printf("Renderer could not be created: %s\n", SDL_GetError());
    return false;
  }

  return true;
}

bool loadMedia()
{
  return gFooTexture.loadFromFile("resources/foo.png") && gBackgroundTexture.loadFromFile("resources/background.png");
}

void close()
{
  gFooTexture.free();
  gBackgroundTexture.free();

  SDL_DestroyRenderer(gRenderer);
  SDL_DestroyWindow(gWindow);

  gWindow = NULL;
  gRenderer = NULL;

  IMG_Quit();
  SDL_Quit();
}

int main(int argc, char *argv[])
{
  int returnCode = 0;

  if (!(init() && loadMedia()))
  {
    returnCode = 1;
  }
  else
  {
    SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
    SDL_RenderClear(gRenderer);

    gBackgroundTexture.render(0, 0);
    gFooTexture.render(240, 190);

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
