#include "ContainerEntry.h"
#include "GameWindow.h"
#include "Objects/Button.h" // na pozniej
#include "Objects/TextInputField.h"
#include "Diagram/FunctionDraw.h"
#include "Objects/ViewBlock.h"

ContainerEntry::ContainerEntry(GameWindow& w) : ObjectRender(w, 2){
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
	//InputFunction->SetText("a*(x^2)+b");


	for(int i=0;i<3;i++){
		RGBcolors.push_back(new TextInputField(w, 60, 50, 200+gap*i, yPos, SDL_Color(255, 255, 255, 255), SDL_Color(0, 0, 0, 255), border));
	}
	w.AddContainerEntry(this);
}

void ContainerEntry::syncVariables(GameWindow& w) {
    // Pobieramy mapę parametrów z grafu (Szefa)
    auto& params = graf->GetFunctionVariablesList();

    // Sprawdzamy, czy każda zmienna z mapy ma swoje pole
    for (auto const& [name, value] : params) {

        // Pomiń 'x', bo x nie potrzebuje pola tekstowego (jest zmienną wykresu)
        if (name == "x") continue;

        // Szukamy, czy nazwa zmiennej jest już na naszej liście
        bool exists = false;
        for (const auto& existingName : variableNames) {
            if (existingName == name) { exists = true; break; }
        }

        if (!exists) {
            // Tworzymy nowe pole dla nowej zmiennej
            // Ustawiamy je np. obok pól RGB lub poniżej (yPos + offset)
            int offset = variableInputs.size() * 70;
            TextInputField* newVar = new TextInputField(w, 60, 50, 450 + offset, yPos + 25,
                SDL_Color(200, 200, 255, 255), SDL_Color(0, 0, 0, 255), border);

            newVar->SetText("1"); // Domyślna wartość
            variableInputs.push_back(newVar);
            variableNames.push_back(name);
        }
    }
}

bool ContainerEntry::czyPoleIstnieje(std::string nazwa) {
    for (auto* field : variableInputs) {
        if (field->getAssignedVariable() == nazwa) return true;
    }
    return false;
}

void ContainerEntry::dodajDynamicznePole(std::string nazwa, double wartosc) {
    // Obliczamy pozycję: yPos to góra kontenera, dodajemy margines
    int offset = variableInputs.size() * 60;
    TextInputField* nowe = new TextInputField(*window, 60, 40, 1150, yPos + 10 + offset,
        SDL_Color{ 255,255,255,255 }, SDL_Color{ 0,0,0,255 }, 2);

    nowe->setAssignedVariable(nazwa); // Musisz dodać tę metodę do TextInputField!
    nowe->SetText(std::to_string((int)wartosc));
    variableInputs.push_back(nowe);
}

ContainerEntry::~ContainerEntry(){
	// dodac usuwanie elementow ?


}