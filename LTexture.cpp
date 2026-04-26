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
    SDL_SetRenderDrawColor(gRenderer, kolor.r, kolor.g, kolor.b, SDL_ALPHA_OPAQUE);
    SDL_RenderFillRect(gRenderer, &rect);
    SDL_SetRenderTarget(gRenderer, nullptr);
    return 0;
}
//tworze pustą teksturę o konkrektnych wymiarach i przelaczam na nia render wsm to chyba dam na inicjalizatora potem
void LTexture::CreateTexture(int w,int h) {
        mWidth = w;
        mHeight = h;
        mTexture = SDL_CreateTexture(gRenderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET,
        w, h);
        SDL_SetTextureBlendMode(mTexture, SDL_BLENDMODE_BLEND);
        SDL_SetRenderTarget(gRenderer, mTexture);
        SDL_SetRenderDrawColor(gRenderer, 255, 255,255, 255);
        SDL_RenderClear(gRenderer);
        SDL_SetRenderTarget(gRenderer, nullptr);
        //tworze i czyszcze nowo stworzona teksture
}
void LTexture::CreateFillRectangleToTexture(int w, int h,SDL_Color kolor,int xpos, int ypos) {
    SDL_SetRenderTarget(gRenderer, mTexture);
    SDL_FRect rect;
    rect.x = xpos;
    rect.y = ypos;
    rect.w = w;
    rect.h = h;
    SDL_SetRenderDrawColor(gRenderer, kolor.r, kolor.g, kolor.b, SDL_ALPHA_OPAQUE);
    SDL_RenderFillRect(gRenderer, &rect);
    SDL_SetRenderTarget(gRenderer, nullptr);
}



int LTexture::SetTexttoTexture(){
    return 0;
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
    SDL_ClearError(); //szpont GPT
    //Set texture position
    SDL_FRect dstRect{ x, y, static_cast<float>(mWidth), static_cast<float>(mHeight) };
    //SDL_Log("render: x=%f y=%f w=%d h=%d texture=%p", x, y, mWidth, mHeight, mTexture);
    //Render texture
    bool result = SDL_RenderTexture(gRenderer, mTexture, nullptr, &dstRect);
    //SDL_Log("SDL_RenderTexture result: %d error: %s", result, SDL_GetError());
}

LTexture::LTexture(LTexture&& other) noexcept {
    mTexture = other.mTexture;
    mWidth = other.mWidth;
    mHeight = other.mHeight;
    gRenderer = other.gRenderer;
    buttonText = other.buttonText;
    other.mTexture = nullptr;  
}
