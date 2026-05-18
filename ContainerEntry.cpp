#include "ContainerEntry.h"
#include "GameWindow.h"
#include "Objects/Button.h" // na pozniej
#include "Objects/TextInputField.h"
#include "Diagram/FunctionDraw.h"
#include "Objects/ViewBlock.h"

ContainerEntry::ContainerEntry(GameWindow& w){
	ViewBlock *tlo = new ViewBlock(w);
	tlo->CreateFillRectangle(w.GetLogicWidth(), 100, SDL_Color(0, 0, 0, 0), 0, 400);
	tlo->addFillRectangle(w.GetLogicWidth() - 10, 100 - 10, 5, 5, SDL_Color(50, 50, 50, 0));
	graf = new FunctionDraw(w);
	InputFunction = new TextInputField(w, 300, 80, 500, 400, SDL_Color(255, 255, 255, 255), SDL_Color(0, 0, 0, 255), 5);

	w.AddContainerEntry(this);
}

ContainerEntry::~ContainerEntry(){
	// wyciek au


}