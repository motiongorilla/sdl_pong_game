#pragma once

#include <vector>
#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>

struct Vector2 {
    float x;
    float y;
};

class mBall {
public:
    Vector2 mPosition;
    Vector2 mVelocity;

    void Initialize();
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
    int mPaddleDir = 0;

    Vector2 mSecondPaddlePos;
    int mSecondPaddleDir = 0;

    float paddleH = (thickness*20);

    Uint32 mTicksCount;

    std::vector<mBall> PongBalls;
};
