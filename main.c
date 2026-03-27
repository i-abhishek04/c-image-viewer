#include<stdio.h>
#include<stdlib.h>
#include<SDL3/SDL.h>

int main(int argc, char* argv[])
{
  SDL_Init(SDL_INIT_VIDEO);

  FILE *fptr;
  
  SDL_Window *pwindow;
  SDL_Surface *psurface;
  SDL_Rect *pixel;
  SDL_Event event;
  
  int width = 900;
  int height = 600;
  char str[1000];
  bool done = false;
  
  Uint8 r = 0, g = 0, b = 0;
  Uint32 color;

  
  if(argc != 2) {
    printf("invalid number of program arguments...\n");
    printf("correct usage: ./program filename.format\n");
    exit(EXIT_FAILURE);
  }
  
  fptr = fopen(argv[1], "r");
  if(fptr == NULL) {
    printf("unable to open file: %s\n", argv[1]);
    exit(0); 
  }

  fgets(str, 1000, fptr); // first line of ppm file -ignored
  fgets(str, 1000, fptr); // comment line - ignored
  fgets(str, 1000, fptr); // dimension of the image

  
  sscanf(str, "%d %d\n", &width, &height);
  // printf("width = %d, height = %d\n", width, height);
  fgets(str, 1000, fptr); // max color range value

  
  pwindow = SDL_CreateWindow("IMG viewer", width, height, 0);

  if (!pwindow) {
    printf("Window creation error: %s\n", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  psurface = SDL_GetWindowSurface(pwindow);

  if (!psurface) {
    printf("Get window surface error:%s", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  
  pixel = malloc(sizeof(SDL_Rect));
  pixel -> w = 1;
  pixel -> h = 1;

  for (int j = 0; j < height; ++j) {
    for (int i = 0; i < width; ++i) {
      r =  fgetc(fptr);
      g =  fgetc(fptr);
      b =  fgetc(fptr);
      pixel -> x = i;
      pixel -> y = j;
      color = SDL_MapRGB(SDL_GetPixelFormatDetails(psurface -> format), NULL, r, g, b);
      SDL_FillSurfaceRect(psurface, pixel, color);
    }
  }

  SDL_UpdateWindowSurface(pwindow);
 
  while(!done) {
    while(SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        done = true;
      }
    }
  }
  

  // printf("Hello world\n");
  fclose(fptr);

  SDL_DestroyWindow(pwindow);
  SDL_Quit();

  return 0; 

}
