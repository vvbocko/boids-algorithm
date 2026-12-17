#include <SDL2/SDL.h>
#include <stdio.h>

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

SDL_Window* gWindow = NULL;
SDL_Surface* gScreenSurface = NULL;
SDL_Surface* gBingusPic = NULL;
SDL_Renderer* gRenderer = NULL;


bool init();
bool loadMedia();
void close();


bool init()
{
    //Initialize SDL
    if(SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return false;
    }

    //Create window
    gWindow = SDL_CreateWindow("SDL Boids", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    if(gWindow == NULL)
    {
        printf("Window could not be created. SDL_Error: %s\n", SDL_GetError());
        return false;
    }

    //Create renderer for window
    gRenderer = SDL_CreateRenderer(gWindow, -1, SDL_RENDERER_ACCELERATED);
    if(gRenderer == NULL)
    {
        printf("Renderer could not be created. SDL Error: %s\n", SDL_GetError());
        return false;
    }

    //Get window surface
    gScreenSurface = SDL_GetWindowSurface(gWindow);

    return true;
}

bool loadMedia()
{
    //Loading success flag
    bool success = true;

    gBingusPic = SDL_LoadBMP("../bingus.bmp");
    if(gBingusPic == NULL)
    {
        printf("Unable to load image %s! SDL Error: %s\n", "../bingus.bmp", SDL_GetError());
        success = false;
    }

    return success;
}

void close()
{
    //Deallocate surface
    SDL_FreeSurface(gBingusPic);
    gBingusPic = NULL;

    //Destroy window
    SDL_DestroyRenderer(gRenderer);
    SDL_DestroyWindow(gWindow);
    gRenderer = NULL;
    gWindow = NULL;

    //Quit SDL subsystems
    SDL_Quit();
}


int main(int argc, char* argv[])
{
    if(!init())
    {
        printf("Failed to initialize.\n");
        return 1;
    }

    if(!loadMedia())
    {
        printf("Failed to load media!\n");
        return 1;
    }
    SDL_Texture* bingusTexture = SDL_CreateTextureFromSurface(gRenderer, gBingusPic);
    if (bingusTexture == NULL) 
    {
        printf("Unable to create texture: %s\n", SDL_GetError());
    }

    //SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
    SDL_RenderClear(gRenderer);

    SDL_RenderCopy(gRenderer, bingusTexture, NULL, NULL);
    
    //Render red filled quad
    SDL_Rect fillRect = {SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2};
    SDL_SetRenderDrawColor(gRenderer, 0xFF, 0x00, 0x00, 0xFF);        
    SDL_RenderFillRect(gRenderer, &fillRect);

    //Draw blue horizontal line
    SDL_SetRenderDrawColor(gRenderer, 0x00, 0x00, 0xFF, 0xFF);        
    SDL_RenderDrawLine(gRenderer, 0, SCREEN_HEIGHT / 2, SCREEN_WIDTH, SCREEN_HEIGHT / 2);
    
    //Draw vertical line of yellow dots
    SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0x00, 0xFF);
    for(int i = 0; i < SCREEN_HEIGHT; i += 4)
    {
        SDL_RenderDrawPoint(gRenderer, SCREEN_WIDTH / 2, i);
    }

    //Update screen
    SDL_RenderPresent(gRenderer);
    
    //Hack to get window to stay up
    SDL_Event event; 
    bool quit = false; 
    
    while(!quit)
    { 
        while(SDL_PollEvent(&event) != 0)
        { 
            if(event.type == SDL_QUIT) 
            {
                quit = true;   
            } 
        } 
    }

    //Free resources and close SDL
    close();

    return 0;
}