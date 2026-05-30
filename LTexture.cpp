#pragma once
#include "LTexture.h"


LTexture::LTexture(SDL_Renderer* r) :
    //Initialize texture variables
    mTexture{ nullptr },
    gRenderer{ r },
    mWidth{ 0 },
    mHeight{ 0 },
    buttonText{ " " }
{

}

LTexture::~LTexture()
{
    //Clean up texture
    destroy();
}

void LTexture::SetRender(SDL_Renderer *r) {
    gRenderer = r;
}
void LTexture::ClearTexture() {
    SDL_SetRenderTarget(gRenderer, mTexture);
    SDL_SetRenderDrawColor(gRenderer, 0, 0, 0, 0);
    SDL_SetRenderDrawBlendMode(gRenderer, SDL_BLENDMODE_NONE);
    SDL_RenderClear(gRenderer);
    SDL_SetTextureBlendMode(mTexture, SDL_BLENDMODE_BLEND);
    SDL_SetRenderTarget(gRenderer, nullptr);
    SDL_SetRenderDrawBlendMode(gRenderer, SDL_BLENDMODE_BLEND);
}


//tworze pustą teksturę o konkrektnych wymiarach i przelaczam na nia render wsm to chyba dam na inicjalizatora potem
void LTexture::CreateTexture(int w,int h) {
        mWidth = w;
        mHeight = h;
        mTexture = SDL_CreateTexture(gRenderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET,
        w, h);
        SDL_SetTextureBlendMode(mTexture, SDL_BLENDMODE_BLEND); // kolejnosc ma znaczenie :).
        SDL_SetRenderTarget(gRenderer, mTexture);
        SDL_SetRenderDrawColor(gRenderer, 0, 0,0, 0);
        SDL_RenderClear(gRenderer);
        SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
        SDL_SetRenderTarget(gRenderer, nullptr);
        //tworze i czyszcze nowo stworzona teksture
}
void LTexture::CreateFillRectangleToTexture(int w, int h,SDL_Color kolor,float xpos, float ypos) {
    SDL_SetRenderTarget(gRenderer, mTexture);
    
    SDL_FRect rect;
    rect.x = xpos;
    rect.y = ypos;
    rect.w = w;
    rect.h = h;
    SDL_SetRenderDrawColor(gRenderer, kolor.r, kolor.g, kolor.b, SDL_ALPHA_OPAQUE);
    SDL_RenderFillRect(gRenderer, &rect);
    SDL_SetRenderDrawBlendMode(gRenderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderTarget(gRenderer, nullptr);
}

// lepiej pozycjonowac tekst ?
// textalign: 0 -> center; 1 -> left 2 -> right; default -> center
int LTexture::SetTexttoTexture(const char *text, int size,int textalign,const char* fontpath, SDL_Color c) {
    SDL_SetRenderTarget(gRenderer, mTexture);
    SDL_Log("SetTexttoTexture: text='%s' size=%d", text, size);
    if (text == "") {
        return 0;
        SDL_Log("Text is null");
    }
    
    TTF_Font* font = TTF_OpenFont(fontpath, size);
    if (!font) {
        SDL_Log("Font is not loaded");
        return 1;
    }
    SDL_Surface* TextSurface = TTF_RenderText_Solid(font, text, 0, c);
    if (!TextSurface) {
        TextSurface = TTF_RenderText_Solid(font, " ", 0, c);
    }
    SDL_FRect TextPosition{ .x = static_cast<float>((mWidth / 2) - (TextSurface->w / 2)),.y = static_cast<float>((mHeight / 2) - (TextSurface->h / 2)), .w = static_cast<float>(TextSurface->w),.h = static_cast<float>(TextSurface->h) };
    switch(textalign) {
    case 0: // CENTER
        TextPosition.x = (mWidth - TextSurface->w) / 2.0f;
        TextPosition.y = (mHeight - TextSurface->h) / 2.0f;
        break;
    case 1: // LEFT
        TextPosition.x = 5.0f; 
        TextPosition.y = (mHeight - TextSurface->h) / 2.0f;
        break;
    case 2: // RIGHT
        TextPosition.x = static_cast<float>(mWidth - TextSurface->w - 5);
        TextPosition.y = (mHeight - TextSurface->h) / 2.0f;
        break;
    default: // DEFAULT CENTER
        TextPosition.x = (mWidth - TextSurface->w) / 2.0f;
        TextPosition.y = (mHeight - TextSurface->h) / 2.0f;
        break;
    }

    SDL_Texture* TextTexture = SDL_CreateTextureFromSurface(gRenderer, TextSurface);
    SDL_DestroySurface(TextSurface);
    TTF_CloseFont(font);
    SDL_RenderTexture(gRenderer, TextTexture, nullptr, &TextPosition);
    SDL_DestroyTexture(TextTexture); 

    SDL_SetRenderTarget(gRenderer, nullptr);
    return 0;
}

SDL_Texture* LTexture::GetTexture() const {
    return mTexture;
}
//TO DO: zabezpieczyc przed ""(Null)
void LTexture::CreateTextTexture(const char* text, int size, const char* fontpath, SDL_Color c) {
    destroy();
    //SDL_SetRenderTarget(gRenderer, nullptr);
    TTF_Font* font = TTF_OpenFont(fontpath, size);
    if (!font) {
        SDL_Log("Font is not loaded");
       
    }
    

    SDL_Surface* TextSurface = TTF_RenderText_Solid(font, text, 0, c);
    if (!TextSurface) {
        TextSurface = TTF_RenderText_Solid(font, " ", 0, c);
    }
    mWidth = TextSurface->w;
    mHeight = TextSurface->h;
    mTexture = SDL_CreateTextureFromSurface(gRenderer, TextSurface);

    SDL_DestroySurface(TextSurface);
    TTF_CloseFont(font);
}
void LTexture::SetButtonText(const char* txt) {
    buttonText = txt;
}

bool LTexture::loadFromFile(std::string path)
{
    //Clean up texture if it already exists
    destroy();

    //Load surface
    if (SDL_Surface* loadedSurface = IMG_Load(path.c_str()); loadedSurface == nullptr)
    {
        SDL_Log("Unable to load image %s! SDL_image error: %s\n", path.c_str(), SDL_GetError());
    }
    else
    {
        //Create texture from surface
        if (mTexture = SDL_CreateTextureFromSurface(gRenderer, loadedSurface); mTexture == nullptr)
        {
            SDL_Log("Unable to create texture from loaded pixels! SDL error: %s\n", SDL_GetError());
        }
        else
        {
            //Get image dimensions
            mWidth = loadedSurface->w;
            mHeight = loadedSurface->h;
            SDL_SetRenderVSync(gRenderer, 1);
            SDL_SetTextureScaleMode(mTexture, SDL_SCALEMODE_NEAREST);
        }

        //Clean up loaded surface
        SDL_DestroySurface(loadedSurface);
    }

    //Return success if texture loaded
    return mTexture != nullptr;
}

void LTexture::destroy()
{
    //Clean up texture
    SDL_DestroyTexture(mTexture);
    mTexture = nullptr;
    mWidth = 0;
    mHeight = 0;
}
int LTexture::getWidth()
{
    return mWidth;
}

int LTexture::getHeight()
{
    return mHeight;
}

bool LTexture::isLoaded()
{
    return mTexture != nullptr;
}

void LTexture::SetTexttoTexturePosition(std::string text, int sizetext, float xpos, float ypos, SDL_Color kolor, const char* fontpath) {
    SDL_SetRenderTarget(gRenderer, mTexture);

    TTF_Font* font = TTF_OpenFont(fontpath, sizetext);
    if (!font) {
        SDL_Log("Font is not loaded");
    }

    SDL_Surface* TextSurface = TTF_RenderText_Solid(font, text.c_str(), 0, kolor);
    /*
    if (!TextSurface) {
        TextSurface = TTF_RenderText_Solid(font, " ", 0, kolor);
    }
    */
    SDL_FRect rect;
    rect.x = xpos;
    rect.y = ypos;
    rect.w = TextSurface->w;
    rect.h = TextSurface->h;
    SDL_Texture* TextTexture = SDL_CreateTextureFromSurface(gRenderer, TextSurface);
    SDL_DestroySurface(TextSurface);
    TTF_CloseFont(font);
    SDL_RenderTexture(gRenderer, TextTexture, nullptr, &rect);
    SDL_DestroyTexture(TextTexture);
    SDL_SetRenderDrawBlendMode(gRenderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderTarget(gRenderer, nullptr);
}

void LTexture::render(float x, float y)
{
    SDL_ClearError(); 
    //Set texture position
    SDL_SetTextureBlendMode(mTexture, SDL_BLENDMODE_BLEND);
    SDL_FRect dstRect{ x, y, static_cast<float>(mWidth), static_cast<float>(mHeight) };
    //SDL_Log("render: x=%f y=%f w=%d h=%d texture=%p", x, y, mWidth, mHeight, mTexture);
    //Render texture
    bool result = SDL_RenderTexture(gRenderer, mTexture, nullptr, &dstRect);
    //SDL_Log("SDL_RenderTexture result: %d error: %s", result, SDL_GetError());
}
