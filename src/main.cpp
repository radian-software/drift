#include "SDL.h"
#include "SDL_image.h"
#include "SDL_ttf.h"

#include <cmath>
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
  bool loadFromRenderedText(std::string text, SDL_Color color);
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

SDL_Window *gWindow = NULL;
SDL_Renderer *gRenderer = NULL;

TTF_Font *gFont = NULL;
LTexture gTextTexture;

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

bool LTexture::loadFromRenderedText(std::string text, SDL_Color color)
{
  free();

  SDL_Surface *textSurface = TTF_RenderUTF8_Blended(gFont, text.c_str(), color);
  if (textSurface == NULL)
  {
    std::printf("Unable to render text surface: %s\n", TTF_GetError());
    return false;
  }

  mTexture = SDL_CreateTextureFromSurface(gRenderer, textSurface);
  if (mTexture == NULL)
  {
    std::printf("Unable to create texture from rendered text: %s\n", SDL_GetError());
    return false;
  }

  mWidth = textSurface->w;
  mHeight = textSurface->h;

  SDL_FreeSurface(textSurface);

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

  if ((IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG) != IMG_INIT_PNG)
  {
    std::printf("SDL_image could not be initialized: %s\n", IMG_GetError());
    return false;
  }

  if (TTF_Init() != 0)
  {
    std::printf("SDL_ttf could not be initialized: %s\n", TTF_GetError());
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
  gFont = TTF_OpenFont("resources/lazy.ttf", 28);
  if (gFont == NULL)
  {
    printf("Could not load 'lazy' font: %s\n", TTF_GetError());
    return false;
  }

  SDL_Color textColor = {0, 0, 0};
  if (!gTextTexture.loadFromRenderedText("The quick brown fox jumps over the lazy dog", textColor))
    return false;

  return true;
}

void close()
{
  gTextTexture.free();

  TTF_CloseFont(gFont);
  gFont = NULL;

  SDL_DestroyRenderer(gRenderer);
  gRenderer = NULL;

  SDL_DestroyWindow(gWindow);
  gWindow = NULL;

  TTF_Quit();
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
    SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
    SDL_RenderClear(gRenderer);

    gTextTexture.render((SCREEN_WIDTH - gTextTexture.getWidth()) / 2, (SCREEN_HEIGHT - gTextTexture.getHeight()) / 2);

    SDL_RenderPresent(gRenderer);

    while (true)
    {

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
    }
  }

  close();
  return returnCode;
}
