#include "LTexture.h"


LTexture::LTexture(SDL_Renderer* r) :
    //Initialize texture variables
    mTexture{ nullptr },
    gRenderer{ r },
    mWidth{ 0 },
    mHeight{ 0 },
    buttonText{ "" }
{

}
// ussless juz zrobilem automat :sunglasses:
//TO DO: napisac zarzadzanie teksutrami od 0 aktualnie nie ma sensu w projekcie

LTexture::~LTexture()
{
    //Clean up texture
    destroy();
}
// JAK TO ZADZIALA TO MNIE POJEBIE ARMIA JP TO JEST POLONIA POLONIA KLUP.

void LTexture::SetRender(SDL_Renderer *r) {
    gRenderer = r;
}
int LTexture::RectangleToTexture(int w,int h, SDL_Color kolor) {
    mTexture = SDL_CreateTexture(gRenderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET,
        w, h);
    mWidth = w;
    mHeight = h;
    SDL_SetRenderTarget(gRenderer, mTexture);
    SDL_FRect rect;
    rect.x = 0;
    rect.y = 0;
    rect.w = w;
    rect.h = h;
    SDL_RenderFillRect(gRenderer, &rect);
    SDL_SetRenderDrawColor(gRenderer, kolor.r, kolor.g, kolor.b, SDL_ALPHA_OPAQUE);
    SDL_SetRenderTarget(gRenderer, nullptr);
}
int LTexture::SetTextTexture(){

}
LTexture* LTexture::CompressTexture(LTexture* l, int w, int h) {
    mTexture = SDL_CreateTexture(gRenderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET,
        w, h);



    SDL_SetRenderTarget(gRenderer, nullptr);
}
bool LTexture::PrzyciskTexture(int w, int h, const char* buttonName, SDL_Color kolor) {
    mTexture = SDL_CreateTexture(gRenderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET,
        w, h);
    mWidth = w;
    mHeight = h;
    buttonText = buttonName;
    SDL_SetRenderTarget(gRenderer, mTexture);
    //SDL_SetRenderDrawColor(gRenderer, kolor.r, kolor.g, kolor.b, kolor.a);
    SDL_FRect rect;
    SDL_SetRenderDrawColor(gRenderer, 0, 0, 0, SDL_ALPHA_OPAQUE);  //co ja robie tu ?
    rect.x = 0;
    rect.y = 0;
    rect.w = w;
    rect.h = h;
    SDL_RenderFillRect(gRenderer, &rect);
    SDL_SetRenderDrawColor(gRenderer, kolor.r, kolor.g, kolor.b, SDL_ALPHA_OPAQUE);
    rect.x = rect.x + 5;
    rect.y = rect.y + 5;
    rect.w = w - 10;
    rect.h = h - 10;
    SDL_RenderFillRect(gRenderer, &rect); // DZIALA HAHAHHAHAHA 4 GDZINY XDDDD.
    TTF_Init();
    TTF_Font* font = TTF_OpenFont("E:/Repozytorium/DesPix/assets/fonts/ARIALBD.TTF", 20);
    if (!font) {
        SDL_Log("Niezaladowano Czcionki !!");
        return 0;
    }
    SDL_Surface* TextSurface = TTF_RenderText_Solid(font, buttonText, 0, SDL_Color(255, 255, 255, 255));
    SDL_FRect TextPosition{ .x = static_cast<float>((rect.w / 2 + rect.x) - (TextSurface->w / 2)),.y = static_cast<float>((rect.h / 2 + rect.y) - (TextSurface->h / 2)), .w = static_cast<float>(TextSurface->w),.h = static_cast<float>(TextSurface->h) };

    SDL_Texture* TextTexture = SDL_CreateTextureFromSurface(gRenderer, TextSurface);
    SDL_DestroySurface(TextSurface);
    TTF_Quit();
    SDL_RenderTexture(gRenderer, TextTexture, nullptr, &TextPosition);
    SDL_DestroyTexture(TextTexture); // maly wyciek hihi

    SDL_SetRenderTarget(gRenderer, nullptr);
    return 1;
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

void LTexture::render(float x, float y)
{
    //Set texture position
    SDL_FRect dstRect{ x, y, static_cast<float>(mWidth), static_cast<float>(mHeight) };

    //Render texture
    SDL_RenderTexture(gRenderer, mTexture, nullptr, &dstRect);
}
