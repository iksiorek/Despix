#include "ContainerEntry.h"
#include "GameWindow.h"
#include "Objects/Button.h" // na pozniej
#include "Objects/TextInputField.h"
#include "Diagram/FunctionDraw.h"
#include "Objects/ViewBlock.h"

void ContainerEntry::DodajTekst(std::string text,int fontsize, float xpos, float ypos,SDL_Color c) {
    SDL_Log("Dodaje Tekst");
    ViewBlock* ObjectPointer = new ViewBlock(*window);
    ObjectPointer->CreateText(text.c_str(), fontsize, xpos, ypos,c);
    ObjectPointer->isOwned = true;
    TextBlockVariables.push_back(ObjectPointer);
}


ContainerEntry::ContainerEntry(GameWindow& w) : ObjectRender(w, 2){
	tlo = new ViewBlock(w);
	tlo->isOwned = true;
	sizeWidth = w.GetLogicWidth();
	sizeHeight = 100;
	border = 5;
	xPos =0;
	yPos=465;
	if(w.GetContainerListLength() != 0){
		yPos = yPos+sizeHeight*w.GetContainerListLength();
	} 

	tlo->CreateFillRectangle(sizeWidth, sizeHeight, SDL_Color(0, 0, 0, 0), 0, yPos);
	tlo->addFillRectangle(sizeWidth - 2*border, sizeHeight - 2*border, border, border, SDL_Color(50, 50, 50, 0));
	graf = new FunctionDraw(w);
	graf->isOwned = true;
	InputFunction = new TextInputField(w, 300, 60, 800, yPos+20, SDL_Color(255, 255, 255, 255), SDL_Color(0, 0, 0, 255), 5);
	InputFunction->isOwned = true;
	ColorFunctionBlock = new ViewBlock(w);
	ColorFunctionBlock->isOwned = true;
	ColorFunctionBlock->CreateFillRectangle(100,50, SDL_Color(0, 0, 0),50,yPos+25);
	ColorFunctionBlock->addFillRectangle(ColorFunctionBlock->GetWidth() - 2 * border, ColorFunctionBlock->GetHeight() - 2 * border, border, border, SDL_Color(255, 255, 0));
    std::string rgbstrings[3] = {"R:","G:","B:"};
	for(int i=0;i<3;i++){
		RGBcolors.push_back(new TextInputField(w, 60, 50, 200+gap*i, yPos+25, SDL_Color(255, 255, 255, 255), SDL_Color(0, 0, 0, 255), border));
		RGBcolors.back()->isOwned = true;
        DodajTekst(rgbstrings[i], 20, 200 + gap * i - 25, yPos + 35, {255,255,255,255});
	}
	w.AddContainerEntry(this);
}

bool ContainerEntry::czyPoleIstnieje(std::string nazwa) {
    for (auto* field : variableInputs) {
        if (field->getAssignedVariable() == nazwa) return true;
    }
    return false;
}
void ContainerEntry::AddOffset() {
    xoffset = xoffset + offsetValue;
    VariablePosition += offsetValue;
}
void ContainerEntry::SubTractOffset() {
    if (xoffset == 0) {
        xoffset = 0;
    }
    else {
        xoffset = xoffset - offsetValue;
    }
    if (VariablePosition == 0) {
        VariablePosition = 0;
    }
    else {
        VariablePosition -= offsetValue;
    }
}
void ContainerEntry::dodajDynamicznePole(std::string nazwa, double wartosc) {
    //int xoffset = variableInputs.size() * (50 + 30);
    if (static_cast<int>(VariablePosition) % (offsetValue*3) == 0 || VariablePosition == 0) {
        yoffset = ((VariablePosition/3)/1.5);
        xoffset = 0;
    }
    SDL_Log("Stworzono NOWE pole");
    DodajTekst(nazwa, 20, 550 + xoffset-25, yPos + 12 + yoffset); 

	TextInputField* nowe = new TextInputField(*window, 40, 40, 550 + xoffset, yPos + 7 + yoffset,
		SDL_Color{ 255,255,255,255 }, SDL_Color{ 0,0,0,255 }, border);
	nowe->isOwned = true;

	nowe->setAssignedVariable(nazwa); 
	nowe->SetText(std::to_string((int)wartosc));
	variableInputs.push_back(nowe);
}

ContainerEntry::~ContainerEntry(){
    window->RemoveContainerContents(this);
    delete graf;
    delete tlo;
    delete InputFunction;
    delete ColorFunctionBlock;
    for (auto* v : variableInputs)    delete v;
    for (auto* v : TextBlockVariables) delete v;
    for (auto* v : RGBcolors)         delete v;
}
