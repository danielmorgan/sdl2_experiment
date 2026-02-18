#include <SDL.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 640;
const int TARGET_FPS = 60;
const int FRAME_DELAY = 1000 / TARGET_FPS;

typedef struct
{
  float x;
  float y;
} Vec2;
typedef struct
{
  float x;
  float y;
  float z;
} Vec3;

Vec3 vs[] = {
    {0.5f, 0.5f, 0.5f},
    {-0.5f, 0.5f, 0.5f},
    {-0.5f, -0.5f, 0.5f},
    {0.5f, -0.5f, 0.5f},

    {0.5f, 0.5f, -0.5f},
    {-0.5f, 0.5f, -0.5f},
    {-0.5f, -0.5f, -0.5f},
    {0.5f, -0.5f, -0.5f},
};
const int NUM_VS = sizeof(vs) / sizeof(vs[0]);

typedef struct
{
  int *indices;
  int count;
} Face;

Face fs[] = {
    {(int[]){0, 1, 2, 3}, 4},
    {(int[]){4, 5, 6, 7}, 4},
    {(int[]){0, 4, 7, 3}, 4},
    {(int[]){1, 5, 6, 2}, 4},
};
const int NUM_FS = sizeof(fs) / sizeof(fs[0]);

void drawPoint(SDL_Renderer *renderer, Vec2 p)
{
  int s = 10;
  SDL_FRect square = {p.x - s / 2, p.y - s / 2, s, s};
  SDL_RenderFillRectF(renderer, &square);
}

void drawLine(SDL_Renderer *renderer, Vec2 a, Vec2 b)
{
  SDL_RenderDrawLineF(renderer, a.x, a.y, b.x, b.y);
}

Vec2 screen(Vec2 p)
{
  return (Vec2){
      (p.x + 1) / 2 * SCREEN_WIDTH,
      (1 - (p.y + 1) / 2) * SCREEN_HEIGHT};
}

Vec2 project(Vec3 p)
{
  return (Vec2){
      p.x / p.z,
      p.y / p.z};
}

Vec3 translate_z(Vec3 p, float z)
{
  return (Vec3){p.x, p.y, p.z + z};
}

Vec3 rotate_xz(Vec3 p, float angle)
{
  return (Vec3){
      p.x * cos(angle) - p.z * sin(angle),
      p.y,
      p.x * sin(angle) + p.z * cos(angle)};
}

int main(int argc, char *args[])
{
  SDL_Window *window = NULL;
  SDL_Renderer *renderer = NULL;

  if (SDL_Init(SDL_INIT_VIDEO) < 0)
  {
    printf("SDL could not initialise. SDL_Error: %s\n", SDL_GetError());
    return 1;
  }

  window = SDL_CreateWindow(
      "SDL Test",
      SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
      SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

  if (window == NULL)
  {
    printf("Window could not be created. SDL_Error: %s\n", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

  if (renderer == NULL)
  {
    printf("Renderer could not be created. SDL_Error: %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  SDL_Event e;
  bool quit = false;

  float angle = 1;
  float z_offset = -1.5;

  while (!quit)
  {
    Uint32 frame_start = SDL_GetTicks();
    static Uint32 last_time = 0;
    float dt = (frame_start - last_time) / 1000.0f;
    last_time = frame_start;

    /*
    |--------------------------------------------------------------------------
    | Input
    |--------------------------------------------------------------------------
    */
    while (SDL_PollEvent(&e))
    {
      if (e.type == SDL_QUIT)
        quit = true;
      if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE)
        quit = true;
    }

    /*
    |--------------------------------------------------------------------------
    | Update
    |--------------------------------------------------------------------------
    */

    z_offset = -2.5f + sinf(frame_start / 1000.0f);
    angle += 1.0f * dt;

    /*
    |--------------------------------------------------------------------------
    | Render
    |--------------------------------------------------------------------------
    */

    SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0xFF);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0x00, 0xFF, 0x00, 0xFF);

    for (int i = 0; i < NUM_VS; i++)
    {
      Vec3 worldPos = translate_z(rotate_xz(vs[i], angle), z_offset);
      drawPoint(renderer, screen(project(worldPos)));
    }

    for (int f = 0; f < NUM_FS; f++)
    {
      for (int v = 0; v < fs[f].count; v++)
      {
        Vec3 a = translate_z(rotate_xz(vs[fs[f].indices[v]], angle), z_offset);
        Vec3 b = translate_z(rotate_xz(vs[fs[f].indices[(v + 1) % fs[f].count]], angle), z_offset);
        drawLine(renderer, screen(project(a)), screen(project(b)));
      }
    }

    SDL_RenderPresent(renderer);

    /*
    |--------------------------------------------------------------------------
    | Limit framerate
    |--------------------------------------------------------------------------
    */
    Uint32 frame_time = SDL_GetTicks() - frame_start;
    if (frame_time < FRAME_DELAY)
      SDL_Delay(FRAME_DELAY - frame_time);
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}
