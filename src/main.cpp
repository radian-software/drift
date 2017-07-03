#include <SDL.h>

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

bool init();
bool loadMedia();
void close();

SDL_Window *gWindow = NULL;
SDL_Surface *gScreenSurface = NULL;
SDL_Surface *gBackgroundImage = NULL;

bool init() {
  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    printf("SDL could not be initialized: %s\n", SDL_GetError());
    return false;
  }

  gWindow = SDL_CreateWindow("SDL Tutorial", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

  if (gWindow == NULL) {
    printf("Window could not be created: %s\n", SDL_GetError());
    return false;
  }

  gScreenSurface = SDL_GetWindowSurface(gWindow);
  return true;
}

bool loadMedia() {
  gBackgroundImage = SDL_LoadBMP("resources/quit.bmp");

  if (gBackgroundImage == NULL) {
    printf("Unable to load image: %s\n", SDL_GetError());
    return false;
  }

  return true;
}

void close() {
  SDL_FreeSurface(gBackgroundImage);
  gBackgroundImage = NULL;

  SDL_DestroyWindow(gWindow);
  gWindow = NULL;

  SDL_Quit();
}

int main(int argc, char* args[]) {
  int returnCode;

  if (!(init() && loadMedia())) {
    printf("Initialization failed. Aborting.\n");
    returnCode = 1;
  }
  else {

    bool quit = false;
    while (!quit) {
      SDL_Event e;
      while (SDL_PollEvent(&e) != 0) {
        if (e.type == SDL_QUIT) {
          quit = true;
          break;
        }
      }
      if (quit) break;
      SDL_BlitSurface(gBackgroundImage, NULL, gScreenSurface, NULL);
      SDL_UpdateWindowSurface(gWindow);
    }

    returnCode = 0;
  }

  close();
  return 0;
}
