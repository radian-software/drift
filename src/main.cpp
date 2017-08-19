#include "SDL.h"
#include "SDL_image.h"

#include <cstdio>
#include <string>

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;
const int MOD_INCREMENT = 17;

class LTexture
{
public:
  LTexture();
  ~LTexture();
  bool loadFromFile(std::string path);
  void free();
  void setColor(Uint8 red, Uint8 green, Uint8 blue);
  void render(int x, int y, SDL_Rect *clip = NULL);
  int getWidth();
  int getHeight();
private:
  SDL_Texture* mTexture;
  int mWidth;
  int mHeight;
};

SDL_Window *gWindow;
SDL_Renderer *gRenderer;

LTexture gModulatedTexture;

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

void LTexture::render(int x, int y, SDL_Rect *clip)
{
  SDL_Rect renderQuad = { x, y, mWidth, mHeight };

  if (clip != NULL)
  {
    renderQuad.w = clip->w;
    renderQuad.h = clip->h;
  }

  SDL_RenderCopy(gRenderer, mTexture, clip, &renderQuad);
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
  return gModulatedTexture.loadFromFile("resources/colors.png");
}

void close()
{
  gModulatedTexture.free();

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
    Uint8 r = 255, g = 255, b = 255;

    while (true)
    {
      SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
      SDL_RenderClear(gRenderer);

      gModulatedTexture.setColor(r, g, b);
      gModulatedTexture.render(0, 0);

      SDL_RenderPresent(gRenderer);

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
      else if (e.type == SDL_KEYDOWN)
      {
        switch (e.key.keysym.sym)
        {
        case SDLK_q:
          if (r <= 255 - MOD_INCREMENT)
            r += MOD_INCREMENT;
          break;
        case SDLK_w:
          if (g <= 255 - MOD_INCREMENT)
            g += MOD_INCREMENT;
          break;
        case SDLK_e:
          if (b <= 255 - MOD_INCREMENT)
            b += MOD_INCREMENT;
          break;
        case SDLK_a:
          if (r >= MOD_INCREMENT)
            r -= MOD_INCREMENT;
          break;
        case SDLK_s:
          if (g >= MOD_INCREMENT)
            g -= MOD_INCREMENT;
          break;
        case SDLK_d:
          if (b >= MOD_INCREMENT)
            b -= MOD_INCREMENT;
          break;
        }
      }
    }
  }

  close();
  return returnCode;
}
