#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>

struct Vector2 {
    float x;
    float y;
};

class Game {
  public:
    Game();
    bool Initialize();
    void RunLoop();
    void Shutdown();
  private:
    void ProcessInput();
    void UpdateGame();
    void GenerateOutput();

    // Window created by SDL
    SDL_Window* mWindow;
    SDL_Renderer* mRenderer;
    bool mIsRunning;

    const float thickness = 15;
    int win_height;
    int win_width;

    Vector2 mPaddlePos;
    float paddleH = (thickness*20);
    Vector2 mBallPos;
    Vector2 mBallVelocity;

    Uint32 mTicksCount;

    int mPaddleDir = 0;
};
