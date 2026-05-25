#include "ContainerEntry.h"
#include "GameWindow.h"
#include "Objects/Button.h" // na pozniej
#include "Objects/TextInputField.h"
#include "Diagram/FunctionDraw.h"
#include "Objects/ViewBlock.h"

ContainerEntry::ContainerEntry(GameWindow& w){
	tlo = new ViewBlock(w);
	sizeWidth = w.GetLogicWidth();
	sizeHeight = 100;
	border = 5;
	xPos =0;
	yPos=500;
	if(w.GetContainerListLength() != 0){
		yPos = yPos+sizeHeight*w.GetContainerListLength();
	} 

	tlo->CreateFillRectangle(sizeWidth, sizeHeight, SDL_Color(0, 0, 0, 0), 0, yPos);
	tlo->addFillRectangle(sizeWidth - 2*border, sizeHeight - 2*border, border, border, SDL_Color(50, 50, 50, 0));
	graf = new FunctionDraw(w);
	InputFunction = new TextInputField(w, 300, 80, 800, yPos, SDL_Color(255, 255, 255, 255), SDL_Color(0, 0, 0, 255), 5);
	ColorFunctionBlock = new ViewBlock(w); // dlaczego wywala error poza tablica ? Zwiazne z tym ze "tekstura" jest pusta trzeba sie temu przyjrzeć
	ColorFunctionBlock->CreateFillRectangle(100,50, SDL_Color(0, 0, 0),50,yPos+25);
	ColorFunctionBlock->addFillRectangle(ColorFunctionBlock->GetWidth() - 2 * border, ColorFunctionBlock->GetHeight() - 2 * border, border, border, SDL_Color(255, 255, 0));

	for(int i=0;i<3;i++){
		RGBcolors.push_back(new TextInputField(w, 60, 50, 200+gap*i, yPos, SDL_Color(255, 255, 255, 255), SDL_Color(0, 0, 0, 255), border));
	}
	w.AddContainerEntry(this);
}

ContainerEntry::~ContainerEntry(){
	// dodac usuwanie elementow ?


}