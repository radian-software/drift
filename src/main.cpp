#include "SDL.h"
#include "SDL_image.h"

#include <cstdio>
#include <string>

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

const int WALKING_ANIMATION_FRAMES = 4;

class LTexture
{
public:
  LTexture();
  ~LTexture();
  bool loadFromFile(std::string path);
  void free();
  void setColor(Uint8 red, Uint8 green, Uint8 blue);
  void setBlendMode(SDL_BlendMode blending);
  void setAlpha(Uint8 alpha);
  void render(int x, int y, SDL_Rect *clip = NULL, double angle = 0.0, SDL_Point *center = NULL, SDL_RendererFlip flip = SDL_FLIP_NONE);
  int getWidth();
  int getHeight();
private:
  SDL_Texture* mTexture;
  int mWidth;
  int mHeight;
};

SDL_Window *gWindow;
SDL_Renderer *gRenderer;

LTexture gArrowTexture;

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

void LTexture::setColor(Uint8 red, Uint8 green, Uint8 blue)
{
  SDL_SetTextureColorMod(mTexture, red, green, blue);
}

void LTexture::setBlendMode(SDL_BlendMode blending)
{
  SDL_SetTextureBlendMode(mTexture, blending);
}

void LTexture::setAlpha(Uint8 alpha)
{
  SDL_SetTextureAlphaMod(mTexture, alpha);
}

void LTexture::render(int x, int y, SDL_Rect *clip, double angle, SDL_Point *center, SDL_RendererFlip flip)
{
  SDL_Rect renderQuad = { x, y, mWidth, mHeight };

  if (clip != NULL)
  {
    renderQuad.w = clip->w;
    renderQuad.h = clip->h;
  }

  SDL_RenderCopyEx(gRenderer, mTexture, clip, &renderQuad, angle, center, flip);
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

  gRenderer = SDL_CreateRenderer(gWindow, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (gRenderer == NULL)
  {
    std::printf("Renderer could not be created: %s\n", SDL_GetError());
    return false;
  }

  return true;
}

bool loadMedia()
{
  if (!gArrowTexture.loadFromFile("resources/arrow.png"))
    return false;

  return true;
}

void close()
{
  gArrowTexture.free();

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
    returnCode = 1;
  else
  {
    double degrees = 0;
    SDL_RendererFlip flipType = SDL_FLIP_NONE;

    while (true)
    {
      SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
      SDL_RenderClear(gRenderer);

      gArrowTexture.render(
        (SCREEN_WIDTH - gArrowTexture.getWidth()) / 2,
        (SCREEN_HEIGHT - gArrowTexture.getHeight()) / 2,
        NULL, degrees, NULL, flipType);

      SDL_RenderPresent(gRenderer);

      SDL_Event e;
      if (!SDL_WaitEvent(&e))
      {
        std::printf("Error while waiting for event: %s\n", SDL_GetError());
        returnCode = 1;
        break;
      }
      else if (e.type == SDL_QUIT) {
        break;
      }
      else if (e.type == SDL_KEYDOWN)
      {
        switch (e.key.keysym.sym)
        {
        case SDLK_a:
          degrees -= 60;
          break;
        case SDLK_d:
          degrees += 60;
          break;
        case SDLK_q:
          flipType = SDL_FLIP_HORIZONTAL;
          break;
        case SDLK_w:
          flipType = SDL_FLIP_NONE;
          break;
        case SDLK_e:
          flipType = SDL_FLIP_VERTICAL;
          break;
        }
      }
    }
  }

  close();
  return returnCode;
}
