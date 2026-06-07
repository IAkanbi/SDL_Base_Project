#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>

int main(int argc, char* argv[])
{
    // 1. Initialize Native SDL Video Subsystem
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return -1;
    }

    // 2. Create Window and Renderer (900x650)
    SDL_Window* window = SDL_CreateWindow("2D Rendering Gallery", 900, 650, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    if (!window || !renderer) {
        std::cerr << "Failed to create Window or Renderer! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return -1;
    }

    // ========================================================================
    // LOADING PNG ASSETS DIRECTLY (No IMG_Init needed!)
    // ========================================================================

    // 1. Background Brick Wall
    SDL_Surface* bgSurface = IMG_Load("C:\\Users\\Ibukun\\Desktop\\brick.png");
    if (!bgSurface) std::cerr << "Failed to load brick.png! Error: " << SDL_GetError() << std::endl;
    SDL_Texture* bgTexture = SDL_CreateTextureFromSurface(renderer, bgSurface);
    SDL_DestroySurface(bgSurface);

    // 2. Top-Left Frame (Garage Scene)
    SDL_Surface* surfaceLeft = IMG_Load("C:\\Users\\Ibukun\\Desktop\\Still Night.png");
    if (!surfaceLeft) std::cerr << "Failed to load garage_scene.png! Error: " << SDL_GetError() << std::endl;
    SDL_Texture* textureLeft = SDL_CreateTextureFromSurface(renderer, surfaceLeft);
    SDL_DestroySurface(surfaceLeft);

    // 3. Top-Right Frame (Bedroom Scene)
    SDL_Surface* surfaceRight = IMG_Load("C:\\Users\\Ibukun\\Desktop\\After Hours.png");
    if (!surfaceRight) std::cerr << "Failed to load bedroom_scene.png! Error: " << SDL_GetError() << std::endl;
    SDL_Texture* textureRight = SDL_CreateTextureFromSurface(renderer, surfaceRight);
    SDL_DestroySurface(surfaceRight);

    // 4. Bottom-Center Frame (Cube Sketch)
    SDL_Surface* surfaceBottom = IMG_Load("C:\\Users\\Ibukun\\Desktop\\cube.png");
    if (!surfaceBottom) std::cerr << "Failed to load cube_sketch.png! Error: " << SDL_GetError() << std::endl;
    SDL_Texture* textureBottom = SDL_CreateTextureFromSurface(renderer, surfaceBottom);
    SDL_DestroySurface(surfaceBottom);

    // ========================================================================
    // POSITIONING COORDINATES (SDL_FRect)
    // ========================================================================
    SDL_FRect bgRect = { 0.0f, 0.0f, 900.0f, 650.0f };

    float frameWidth = 350.0f;
    float frameHeight = 220.0f;

    SDL_FRect rectLeft = { 60.0f, 80.0f, frameWidth, frameHeight };
    SDL_FRect rectRight = { 900.0f - frameWidth - 60.0f, 80.0f, frameWidth, frameHeight };
    SDL_FRect rectBottom = { (900.0f / 2.0f) - (frameWidth / 2.0f), 350.0f, frameWidth, frameHeight };

    // Application Window Loop
    SDL_Event event;
    bool running = true;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) running = false;
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) running = false;
        }

        // Reset frame buffer background to dark gray baseline
        SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
        SDL_RenderClear(renderer);

        // ========================================================================
        // RENDERING LAYERS
        // ========================================================================

        // Render background texture wall first
        if (bgTexture) {
            SDL_RenderTexture(renderer, bgTexture, NULL, &bgRect);
        }

        // Render the artwork frames on top of the wall background
        if (textureLeft)   SDL_RenderTexture(renderer, textureLeft, NULL, &rectLeft);
        if (textureRight)  SDL_RenderTexture(renderer, textureRight, NULL, &rectRight);
        if (textureBottom) SDL_RenderTexture(renderer, textureBottom, NULL, &rectBottom);

        SDL_RenderPresent(renderer);
    }

    // Free all textures from the graphics pipeline
    SDL_DestroyTexture(bgTexture);
    SDL_DestroyTexture(textureLeft);
    SDL_DestroyTexture(textureRight);
    SDL_DestroyTexture(textureBottom);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}