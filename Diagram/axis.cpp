#pragma once	
#include "axis.h"
#include <SDL3/SDL.h>
#include "../GameWindow.h"
axis::axis(GameWindow& win) : DiagramTemplate(win, 0) {
    sizeWidth = window->GetViewPortWidth();
    sizeHeight = window->GetViewPortHeight();
    xPos = 0;
    yPos = 0;
    oldPixelSize = window->GetPixelSize();
    oldScale = static_cast<int>(window->GetXscale());
    LTexture* textureY = new LTexture(window->renderer);
    textureY->CreateTexture(sizeWidth, sizeHeight);
    textureY->ClearTexture();
    TextureList.push_back(textureY);
    LTexture* textureX = new LTexture(window->renderer);
    textureX->CreateTexture(sizeWidth, sizeHeight);
    textureX->ClearTexture();
    TextureList.push_back(textureX);
}

void axis::rysuj() {
    
    PixelSize = window->GetPixelSize();
    scaleDiagram = static_cast<int>(window->GetXscale());

    if (PixelSize != oldPixelSize || scaleDiagram != oldScale || CheckPanChange(window)) {
        oldPixelSize = PixelSize;
        oldScale = scaleDiagram;
        changed = true;
        SDL_Log("ZMIENIONO Klatke lub skale AXIS");
    }
    if (changed) {
        float cx = sizeWidth / 2.0f + window->GetPanX();
        float cy = sizeHeight / 2.0f + window->GetPanY();
        int step = scaleDiagram * PixelSize;
        // --- Os Y ---
        TextureList.at(0)->ClearTexture();
        TextureList.at(0)->CreateFillRectangleToTexture(PixelSize, sizeHeight,
            SDL_Color(0, 0, 0, 255), cx - PixelSize / 2, 0);
        if (scaleDiagram > 1) {
            for (int i = step; i < cy + 5; i += step) {
                TextureList.at(0)->CreateFillRectangleToTexture(PixelSize * 3, PixelSize,
                    SDL_Color(0, 0, 0, 255), cx - PixelSize * 1.5f,
                    cy + i - PixelSize / 2.0f);
                TextureList.at(0)->CreateFillRectangleToTexture(PixelSize * 3, PixelSize,
                    SDL_Color(0, 0, 0, 255), cx - PixelSize * 1.5f,
                    cy - i - PixelSize / 2.0f);
            }
            TextureList.at(0)->CreateFillRectangleToTexture(PixelSize * 3, PixelSize,
                SDL_Color(0, 128, 0, 255), cx - PixelSize * 1.5f,
                cy - PixelSize / 2.0f);
        }
        // --- Os X ---
        TextureList.at(1)->ClearTexture();
        TextureList.at(1)->CreateFillRectangleToTexture(sizeWidth, PixelSize,
            SDL_Color(0, 0, 0, 255), 0, cy - PixelSize / 2.0f);
        if (scaleDiagram > 1) {
            for (int i = step; i < cx + 5; i += step) {
                TextureList.at(1)->CreateFillRectangleToTexture(PixelSize, PixelSize * 3,
                    SDL_Color(0, 0, 0, 255), cx + i - PixelSize / 2.0f,
                    cy - PixelSize * 1.5f);
                TextureList.at(1)->CreateFillRectangleToTexture(PixelSize, PixelSize * 3,
                    SDL_Color(0, 0, 0, 255), cx - i - PixelSize / 2.0f,
                    cy - PixelSize * 1.5f);
            }
            TextureList.at(1)->CreateFillRectangleToTexture(PixelSize, PixelSize * 3,
                SDL_Color(0, 128, 0, 255), cx - PixelSize / 2.0f,
                cy - PixelSize * 1.5f);
        }

        auto inBounds = [&](float x, float y, LTexture* t) {
            return x >= 0 && y >= 0 &&
                x + t->getWidth() <= sizeWidth &&
                y + t->getHeight() <= sizeHeight;
            };

        // --- Etykiety  ---
        for (auto& l : labels) { 
            l.tex->destroy(); delete l.tex; 
        }
        labels.clear();
        if (scaleDiagram > 1) {
            for (int i = step; i < cx + 5; i += step) {
                int val = i / step;
                // X  prawo
                LTexture* t = new LTexture(window->renderer);
                t->CreateTextTexture(std::to_string(val).c_str(), 2 * PixelSize, "assets/fonts/minecraftia.ttf", { 0,0,0,255 });
                labels.push_back({ t, cx + i - t->getWidth() / 2.0f, cy + PixelSize * 2.0f });
                // X  lewo
                t = new LTexture(window->renderer);
                t->CreateTextTexture(std::to_string(-val).c_str(), 2 * PixelSize, "assets/fonts/minecraftia.ttf", { 0,0,0,255 });
                labels.push_back({ t, cx - i - t->getWidth() / 2.0f, cy + PixelSize * 2.0f });
            }
            for (int i = step; i < cy + 5; i += step) {
                int val = i / step;
                // Y dół (screen +Y = math -Y)
                LTexture* t = new LTexture(window->renderer);
                t->CreateTextTexture(std::to_string(-val).c_str(), 2 * PixelSize, "assets/fonts/minecraftia.ttf", { 0,0,0,255 });
                labels.push_back({ t, cx - PixelSize * 2.0f - t->getWidth(),
                    cy + i - t->getHeight() / 2.0f });
                // Y  góra
                t = new LTexture(window->renderer);
                t->CreateTextTexture(std::to_string(val).c_str(), 2 * PixelSize, "assets/fonts/minecraftia.ttf", { 0,0,0,255 });
                labels.push_back({ t, cx - PixelSize * 2.0f - t->getWidth(),
                    cy - i - t->getHeight() / 2.0f });
            }
        }
        changed = false;
    }
    TextureList.at(0)->render(0, 0);
    TextureList.at(1)->render(0, 0);
    for (auto& l : labels) l.tex->render(l.x, l.y);
    
}


axis::~axis() {
    for (auto& l : labels) { l.tex->destroy(); delete l.tex; }
    labels.clear();
}
