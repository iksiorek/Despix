#pragma once
#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <string>
#include <SDL3_ttf/SDL_ttf.h>

class LTexture
{
public:
    //Initializes texture variables
    LTexture(SDL_Renderer*);
    LTexture();
    //Cleans up texture variables
    ~LTexture();

    //Loads texture from disk
    bool loadFromFile(std::string path);
    bool PrzyciskTexture(int w, int h, const char* buttonName, SDL_Color kolor);
    void SetButtonText(const char* txt);
    //to sa potrzebne wszystkie funkcje by zrobic  kazdy element xD.


    int RectangleToTexture(int w, int h, SDL_Color kolor);
    LTexture* CompressTexture(LTexture* l, int w, int h);
    void SetRender(SDL_Renderer* r);
    int SetTextTexture();

    //bool TextInputTexture(int w, int h, SDL_Color kolor);
    //Cleans up texture
    void destroy();

    //Draws texture
    void render(float x, float y);

    //Gets texture attributes
    int getWidth();
    int getHeight();
    bool isLoaded();
private:
    //Contains texture data
    SDL_Texture* mTexture;
    SDL_Renderer* gRenderer;


    //Texture dimensions
    int mWidth;
    int mHeight;
    const char* buttonText;
};

