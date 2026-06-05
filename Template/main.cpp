#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>


int main(int argc, char* argv[])
{
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow(
        "Framed Gallery",
        1200,
        900,
        0
    );

    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);

    SDL_Surface* wallSurface = SDL_LoadBMP("assets/wall.bmp");
    SDL_Texture* wall = SDL_CreateTextureFromSurface(renderer, wallSurface);
    SDL_DestroySurface(wallSurface);

    SDL_Surface* image1Surface = SDL_LoadBMP("assets/image1.bmp");
    SDL_Texture* image1 = SDL_CreateTextureFromSurface(renderer, image1Surface);
    SDL_DestroySurface(image1Surface);

    SDL_Surface* image2Surface = SDL_LoadBMP("assets/image2.bmp");
    SDL_Texture* image2 = SDL_CreateTextureFromSurface(renderer, image2Surface);
    SDL_DestroySurface(image2Surface);

    SDL_Surface* image3Surface = SDL_LoadBMP("assets/image3.bmp");
    SDL_Texture* image3 = SDL_CreateTextureFromSurface(renderer, image3Surface);
    SDL_DestroySurface(image3Surface);

    bool running = true;
    SDL_Event event;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                running = false;
        }

        SDL_RenderClear(renderer);

        // Wall background
        SDL_FRect wallRect = { 0, 0, 1200, 900 };
        SDL_RenderTexture(renderer, wall, NULL, &wallRect);

        // Gold frame color
        SDL_SetRenderDrawColor(renderer, 212, 175, 55, 255);

        // Frame 1
        SDL_FRect frame1 = { 100, 150, 380, 250 };
        SDL_RenderRect(renderer, &frame1);

        SDL_FRect pic1 = { 110, 160, 360, 230 };
        SDL_RenderTexture(renderer, image1, NULL, &pic1);

        // Frame 2
        SDL_FRect frame2 = { 700, 150, 380, 250 };
        SDL_RenderRect(renderer, &frame2);

        SDL_FRect pic2 = { 710, 160, 360, 230 };
        SDL_RenderTexture(renderer, image2, NULL, &pic2);

        // Frame 3
        SDL_FRect frame3 = { 400, 520, 420, 280 };
        SDL_RenderRect(renderer, &frame3);

        SDL_FRect pic3 = { 410, 530, 400, 260 };
        SDL_RenderTexture(renderer, image3, NULL, &pic3);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(wall);
    SDL_DestroyTexture(image1);
    SDL_DestroyTexture(image2);
    SDL_DestroyTexture(image3);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
    return 0;
}