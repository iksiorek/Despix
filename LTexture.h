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
    //Cleans up texture variables
    ~LTexture();

    LTexture(const LTexture&) = delete;             // konstruktor kopiuj�cy � zabroniony
    LTexture& operator=(const LTexture&) = delete;  // operator przypisania � zabroniony
    void ClearTexture();


    //Loads texture from disk
    bool loadFromFile(std::string path);

    void SetButtonText(const char* txt);
    void CreateTexture(int w, int h);
    //to sa potrzebne wszystkie funkcje by zrobic  kazdy element xD.
    void SetTexttoTexturePosition(std::string text, int sizetext, float xpos, float ypos, SDL_Color kolor = { 0,0,0,255 }, const char* fontpath = "assets/fonts/minecraftia.ttf");
    void CreateTextTexture(const char* text, int size, const char* fontpath = "assets/fonts/minecraftia.ttf", SDL_Color c = { 0,0,0,255 });
    void SetRender(SDL_Renderer* r);
    int SetTexttoTexture(const char* text, int size, int textalign = 0, const char* fontpath = "assets/fonts/minecraftia.ttf", SDL_Color c = { 0,0,0,255 });
    void CreateFillRectangleToTexture(int w, int h, SDL_Color, float xpos, float ypos);
    
    //bool TextInputTexture(int w, int h, SDL_Color kolor);
    //Cleans up texture
    void destroy();

    //Draws texture
    void render(float x, float y);

    //Gets texture attributes
    int getWidth();
    int getHeight();
    bool isLoaded();
    SDL_Texture* GetTexture() const;
private:
    //Contains texture data
    SDL_Texture* mTexture;
    SDL_Renderer* gRenderer;

    //Texture dimensions
    int mWidth;
    int mHeight;
    const char* buttonText;
};

