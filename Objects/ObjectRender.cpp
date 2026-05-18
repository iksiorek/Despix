#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "../LTexture.h"
#include "../GameWindow.h"
#include "ObjectRender.h"
//#include "../LTexture.h"

//#include "GameWindow.h" // jakie to jest nieintuicyjne moze nie glupie ale nieintuicyjne xD

ObjectRender::ObjectRender(GameWindow& w, int warstwa) : window(&w) {
	window->AddtoList(this,warstwa);
}
ObjectRender::~ObjectRender() {
    /*
    for (auto tex : TextureList) {
        if (tex != nullptr) {
            tex->destroy();
            delete tex;
        }
    }
    TextureList.clear();
    */
}