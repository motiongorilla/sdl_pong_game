#include "Game.h"
#include <cstdlib>
#include "SDL3/SDL_render.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_timer.h>

Game::Game() {
	mWindow = nullptr;
    mIsRunning = true;
    mTicksCount = 0;
    int startXVelocity = rand() % 500+500;
    int startYVelocity = (rand() % 500+500) * ((rand() % 1-0.5)*2);
    mBallVelocity = {static_cast<float>(startXVelocity), static_cast<float>(startYVelocity)};
}

bool Game::Initialize() {
    int sdlResult = SDL_Init(SDL_INIT_VIDEO);

    if (sdlResult == false) {
        SDL_Log("Unable to initialize SDL: %s", SDL_GetError());
        return false;
    }

    mWindow = SDL_CreateWindow("Window Chapter 1", 1920, 1080, SDL_WINDOW_FULLSCREEN);

    if (!mWindow) {
        SDL_Log("Failed to create a SDL Window: %s", SDL_GetError());
        return false;
    }

    SDL_GetWindowSize(mWindow, &win_width, &win_height);

    mBallPos.x = static_cast<float>(win_width)/2.f;
    mBallPos.y = static_cast<float>(win_height)/2.f;

    mPaddlePos.x = thickness;
    mPaddlePos.y = static_cast<float>(win_height)/2.f;

    mSecondPaddlePos.x = static_cast<float>(win_width)-thickness*2.f;
    mSecondPaddlePos.y = static_cast<float>(win_height)/2.f;

    mRenderer = SDL_CreateRenderer(mWindow, NULL);
    SDL_SetRenderVSync(mRenderer, 1);

    return true;
}

void Game::Shutdown() {
    SDL_DestroyWindow(mWindow);
    SDL_DestroyRenderer(mRenderer);
    SDL_Quit();
}

void Game::RunLoop() {
    while (mIsRunning) {
        ProcessInput();
        UpdateGame();
        GenerateOutput();
    }
}

void Game::ProcessInput() {
    SDL_Event event;
    while(SDL_PollEvent(&event)) {
        switch(event.type) {
            // Handling different types of events
            case SDL_EVENT_QUIT:
            mIsRunning = false;
            break;
        }
    }

    const bool* keystate = SDL_GetKeyboardState(nullptr);

    if(keystate[SDL_SCANCODE_ESCAPE]) {
        mIsRunning = false;
    }

    mSecondPaddleDir = 0;

    if(keystate[SDL_SCANCODE_I] && (mSecondPaddlePos.y-paddleH/2.f) > (thickness*2.f)) {
        mSecondPaddleDir -= 1;
    }
    if(keystate[SDL_SCANCODE_K] && (mSecondPaddlePos.y+paddleH/2.f) < (win_height-thickness*2.f)) {
        mSecondPaddleDir += 1;
    }

    mPaddleDir = 0;
    if(keystate[SDL_SCANCODE_W] && (mPaddlePos.y-paddleH/2.f) > (thickness*2.f)) {
        mPaddleDir -= 1;
    }
    if(keystate[SDL_SCANCODE_S] && (mPaddlePos.y+paddleH/2.f) < (win_height-thickness*2.f)) {
        mPaddleDir += 1;
    }
}

void Game::UpdateGame() {
    // Delta time is the difference in ticks from last frame
    float deltaTime = (SDL_GetTicks() - mTicksCount) / 1000.f;
    // Updating tick count for next frame
    mTicksCount = SDL_GetTicks();

    if (deltaTime > 0.05f) {
        deltaTime = 0.05f;
    }

    if(mBallPos.y <= thickness && mBallVelocity.y < 0.f) {
        mBallVelocity.y *= -1;
    }

    if(mBallPos.y >= win_height-thickness*2 && mBallVelocity.y > 0.f) {
        mBallVelocity.y *= -1;
    }

    float diff = mBallPos.y - mPaddlePos.y;

    if(mBallPos.x <= mPaddlePos.x+(thickness*3.f) && mBallVelocity.x < 0.f && abs(diff) <= paddleH/2.f ) {
        mBallVelocity.x *= -1;
    }

    float secondDiff = mBallPos.y - mSecondPaddlePos.y;

    if(mBallPos.x >= mSecondPaddlePos.x-(thickness*3.f) && mBallVelocity.x > 0.f && abs(secondDiff) <= paddleH/2.f ) {
        mBallVelocity.x *= -1;
    }

    mBallPos.x += mBallVelocity.x * deltaTime;
    mBallPos.y += mBallVelocity.y * deltaTime;

    mPaddlePos.y += static_cast<float>(mPaddleDir) * 700.f * deltaTime;
    mSecondPaddlePos.y += static_cast<float>(mSecondPaddleDir) * 700.f * deltaTime;

    if (mBallPos.x < 0 || mBallPos.x > win_width) {
        mIsRunning = false;
    }
}

void Game::GenerateOutput() {
    SDL_SetRenderDrawColor(mRenderer, 0, 120, 123, 255);
    //
    // Clearing back buffer
    SDL_RenderClear(mRenderer);

    // Drawing rectangle
    SDL_SetRenderDrawColor(mRenderer, 255, 255, 255, 255);

    SDL_FRect top_wall {
        0.f,
        0.f,
        static_cast<float>(win_width),
        thickness
    };

    SDL_RenderFillRect(mRenderer, &top_wall);

    SDL_FRect bottom_wall {
        0.f,
        static_cast<float>(win_height)-thickness,
        static_cast<float>(win_width),
        thickness
    };

    SDL_RenderFillRect(mRenderer, &bottom_wall);

    SDL_FRect ball {
        mBallPos.x - thickness/2,
        mBallPos.y - thickness/2,
        thickness,
        thickness
    };

    SDL_RenderFillRect(mRenderer, &ball);

    SDL_FRect paddle {
        mPaddlePos.x + thickness,
        mPaddlePos.y - paddleH/2,
        thickness*2,
        paddleH
    };

    SDL_RenderFillRect(mRenderer, &paddle);

    SDL_FRect secondPaddle {
        mSecondPaddlePos.x - thickness,
        mSecondPaddlePos.y - paddleH/2,
        thickness*2,
        paddleH
    };

    SDL_RenderFillRect(mRenderer, &secondPaddle);

    // Swapping back to front
    SDL_RenderPresent(mRenderer);
}
