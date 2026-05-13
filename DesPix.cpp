// DesPix.cpp: definiuje punkt wejścia dla aplikacji.
//
// TO DO: 1.dodac Viewport do funkcji zeby skalowalo autmatynzie glowna petla na szyi jak hudini do osbuli jesli w obrebie funkcji + scroll do skalowania(PRIORYTET)
// 2. Dodac mozliwosc skalowania tylko jednej osi (OPCJONALNE)
// 3. Dodac jeden blok do automatycznego tworzenia kolejnego bloku funkcja edycja koloru itp kolejna lista japidi.
// 4. Dodac dynamiczne tworzenie ilosci zmiennych do edycji prócz "x" (PRIORYTET)
// 5. SPrzeżyć funkcje z z polem specjalnym do tego TextInput (PRIORYTET)
#include "DesPix.h"

class ObjectRender;  // deklaracja "do przodu"

class GameWindow {
private:
	bool dziala = true;
	std::vector<ObjectRender*> listaobiektow;
	struct Window {
		int logicwidth = 0;
		int logicheight = 0;
		int width = 0;
		int height = 0;
		std::string namewindow = " ";
		SDL_Color backgroundColor = { 0,0,0 };
	};
	Window WindowObject;


	void renderWindow();  
	void eventLoop();     
protected:

public:
	float logicY = 0;
	float logicX = 0;
	float deltaTime = 0;
	int MouseClicked = 0;
	SDL_Renderer* renderer = nullptr;
	SDL_Window* window = nullptr;
	GameWindow() = delete;
	GameWindow(int w, int h, std::string name) {
		WindowObject.width = w;
		WindowObject.height = h;
		WindowObject.namewindow = name;

	}
	void SetBackgroundColor(SDL_Color c) {
		WindowObject.backgroundColor = c;
	}
	int InitWindow() {
		if (!SDL_Init(SDL_INIT_VIDEO)) { // jesli jakims cudem cos by sie zjebalo
			SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
			return SDL_APP_FAILURE;
		}

		if (!SDL_CreateWindowAndRenderer(WindowObject.namewindow.c_str(), WindowObject.width, WindowObject.height, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
			SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
			return SDL_APP_FAILURE;
		}
		
		return SDL_APP_CONTINUE;
	}
	void SetLogicWindowSize(int w, int h) {
		WindowObject.logicheight = h;
		WindowObject.logicwidth = w;
	}
	int InitLogicWindowSize() {
		if (!SDL_SetRenderLogicalPresentation(renderer, WindowObject.logicwidth, WindowObject.logicheight, SDL_LOGICAL_PRESENTATION_STRETCH)) {
			SDL_Log("Logical presentation error: %s", SDL_GetError());
			SDL_Log("LogicWidth/height: %d %d", WindowObject.logicwidth, WindowObject.logicheight);
			return SDL_APP_FAILURE;
		}
		else {
			return SDL_APP_CONTINUE;
		}
	}
	void SetLogicAspectRatio(float lowAspect1, float lowAspect2, float maxAspect1, float maxAspect2) {
		SDL_SetWindowAspectRatio(window, lowAspect1 / lowAspect2, maxAspect1 / maxAspect2);
	}
	std::string GetNameWindow() {
		return WindowObject.namewindow;
	}
	/* ciekawe zachowanie na windowsie wzgledem linuxa ta funkcja :)
	int* GetLogicSize() const{
		int lista[2] = { WindowObject.logicwidth,WindowObject.logicheight };
		return lista;
	}
	*/
	int GetLogicWidth() { return WindowObject.logicwidth; }
	int GetLogicHeight() { return WindowObject.logicheight; }

	void AddtoList(ObjectRender* obiekt) {
		listaobiektow.push_back(obiekt);
	}
	void Run();

	virtual ~GameWindow() {
		TTF_Quit();
		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		SDL_Quit();

	}
};
class ObjectRender {
protected:
	std::vector<LTexture*> TextureList;
	GameWindow* window = nullptr;
	float xPos=0;
	float yPos=0;
	float sizeWidth=0;
	float sizeHeight=0;
	int TargetTexture = 0;
public:
	virtual void rysuj() = 0;
	virtual void handleEvent(SDL_Event& ev) = 0;
	virtual ~ObjectRender() {};
	ObjectRender() :window(nullptr) {
	
	};
	ObjectRender(GameWindow& w) : window(&w) {
		window->AddtoList(this);
	}

};


void GameWindow::renderWindow() {
	 // wyczyszczenie tla koloru
	SDL_SetRenderDrawColor(renderer, WindowObject.backgroundColor.r, WindowObject.backgroundColor.g, WindowObject.backgroundColor.b, 255); // ustawienie kolorku tla
	SDL_RenderClear(renderer);
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
	for (auto& obj : listaobiektow) {
		obj->rysuj();  // 
	}
	SDL_RenderPresent(renderer); //renderowanie klatki
}

void GameWindow::eventLoop() {
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_EVENT_QUIT) dziala = false;
		if (event.type == SDL_EVENT_WINDOW_RESIZED) {
			WindowObject.width = event.window.data1;
			WindowObject.height = event.window.data2;
		}else
		if (event.type == SDL_EVENT_MOUSE_MOTION) {
			SDL_RenderCoordinatesFromWindow(renderer, event.button.x, event.button.y, &logicX, &logicY);
		}else
		if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
			MouseClicked = 1;
		}else
		if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
			MouseClicked = 0;
		}
		for (auto& obj : listaobiektow) {
			obj->handleEvent(event);  // 
		}
	}
}
// cyrk w chuj ale forward implementation jest OP
void GameWindow::Run() {
	uint64_t prevTicks = SDL_GetTicks();

	while (dziala) {
		uint64_t currentTicks = SDL_GetTicks();
		deltaTime = (currentTicks - prevTicks) / 1000.0f;
		prevTicks = currentTicks;
		eventLoop();
		renderWindow();
	}
}

class Przycisk : public ObjectRender {
private:
	void (*callback)() = nullptr;
	int used = 0;
public:
	 void rysuj() override {
		 //SDL_Log("rysuj wywolane! TextureList size: %d", (int)TextureList.size());
		 //SDL_Log("xPos: %f yPos: %f", xPos, yPos);
		 //SDL_Log("isLoaded: %d", TextureList.at(TargetTexture).isLoaded());

		 TextureList.at(TargetTexture)->render(xPos, yPos);
		 //SDL_Log("Tekstura Rysowana.");
	}
	 void handleEvent(SDL_Event& ev) override {
		 const SDL_FPoint p = { window->logicX,window->logicY};
		 SDL_FRect button{.x =xPos,.y=yPos,.h=sizeHeight};
		 button.w = sizeWidth; // chuj wie czego sie czepia
		 if (ev.button.button == 1 && window->MouseClicked == 1 && SDL_PointInRectFloat(&p, &button)) {
				 TargetTexture = 1;

				 if (callback && used == 1) {
					 callback();
					 used = 0;
				 } 
				 SDL_Log("Wcisnieto przycisk myszy !!!!");
		}
		else {
				 TargetTexture = 0;
				 used = 1;
			 }			 
	 }
	 Przycisk() = delete;
	 // zdefiniowanie listy tektur rozmariu i przycisku
	 // "spakowac" tekstury do jednej na kazdy stan przycisku
	 Przycisk(GameWindow& win,float w,float h, float xpos, float ypos,SDL_Color buttonColor, SDL_Color borderColor, int borderWidth, const char* text, void cfun()): ObjectRender(win) {
		 callback = *cfun;
		 LTexture* texture= new LTexture(window->renderer);
		 //LTexture Clicked(window->renderer);
		 xPos = xpos;
		 yPos = ypos;
		 sizeWidth = w;
		 sizeHeight = h;
		 texture->CreateTexture(sizeWidth, sizeHeight);
		 //SDL_Log("Tekstura stworzona: %d x %d", (int)sizeWidth, (int)sizeHeight);
		 texture->CreateFillRectangleToTexture(sizeWidth, sizeHeight, borderColor, 0, 0);
		 //SDL_Log("Border narysowany");
		 texture->CreateFillRectangleToTexture(sizeWidth - (borderWidth*2), sizeHeight - (borderWidth*2), buttonColor, 0 + borderWidth, 0 + borderWidth);
		 texture->SetTexttoTexture(text,40,0);
		 //SDL_Log("Fill narysowany");
		 //SDL_Log("isLoaded: %d", Idle.isLoaded());
		 TextureList.push_back(texture); // sluzy do referencyjnego kopiowania czyli przenoszenia :) warto wiedzieźć nawet o tym nie iwedizalem ze musi miec wlasny kostruktor przenoszacy :) ja nawet kopiuijacego nie mialem xD
		 //SDL_Log("TextureList size: %d", (int)TextureList.size());
		 texture = nullptr;
		 texture = new LTexture(window->renderer);
		 texture->CreateTexture(sizeWidth, sizeHeight);
		 texture->CreateFillRectangleToTexture(sizeWidth, sizeHeight, borderColor, 0, 0);
		 SDL_Color ciemnuch = {buttonColor.r>>1,buttonColor.g>>1,buttonColor.b>>1};
		 texture->CreateFillRectangleToTexture(sizeWidth - (borderWidth * 2), sizeHeight - (borderWidth * 2), ciemnuch, 0 + borderWidth, 0 + borderWidth);
		 texture->SetTexttoTexture(text, 40, 0);
		 TextureList.push_back(texture);
	 }
	 ~Przycisk(){
		 for (auto& obj : TextureList) {
			 obj->destroy();   
			 delete obj;
		 }
	}
};



class TextInputField : public ObjectRender {
private:
	bool activeInput = false;
	bool changed = false;
	std::string TextValue = "";
public:
	std::string GetText() {

		return TextValue;
	}
	bool GetStateInput() {
		return activeInput;
	}
	void rysuj() override {
		for (auto& obj : TextureList) {
			obj->render(xPos, yPos);
		}
		if (changed) {
			TextureList.at(1)->ClearTexture();
			TextureList.at(1)->SetTexttoTexture(TextValue.c_str(),20,1);
			changed = false;
		}
	}
	void handleEvent(SDL_Event& ev) override {
		const SDL_FPoint p = { window->logicX,window->logicY };
		SDL_FRect button{ .x = xPos,.y = yPos,.h = sizeHeight };
		button.w = sizeWidth; // chuj wie czego sie czepia
		if (ev.button.button == 1 && window->MouseClicked == 1 && SDL_PointInRectFloat(&p, &button)) {
			SDL_Log("Wlaczono tryb wpierdolu!!!!");
			activeInput = true;
			SDL_StartTextInput(window->window);
		}
		else if (ev.button.button == 1 && window->MouseClicked == 1 && !(SDL_PointInRectFloat(&p, &button))) {
			activeInput = false;
			SDL_Log("Wylaczono tryb KYSu");
			SDL_StopTextInput(window->window);
		}
		if (ev.type == SDL_EVENT_TEXT_INPUT) {
			if (activeInput) {
				TextValue += ev.text.text;
				changed = true;  // przebuduj teksturę!
			}
		}
		if (ev.type == SDL_EVENT_KEY_DOWN) {
			if (activeInput && ev.key.key == SDLK_BACKSPACE && !TextValue.empty()) {
				TextValue.pop_back();
				changed = true; // przebuduj!
			}
		}
	}

	TextInputField(GameWindow& win, float w, float h, float xpos, float ypos, SDL_Color FieldColor, SDL_Color borderColor, int borderWidth) : ObjectRender(win) {
			// TLO POLA WPISOWEGO
			LTexture* texture = new LTexture(window->renderer);
			xPos = xpos;
			yPos = ypos;
			sizeWidth = w;
			sizeHeight = h;
			texture->CreateTexture(sizeWidth, sizeHeight);
			texture->CreateFillRectangleToTexture(sizeWidth, sizeHeight, borderColor, 0, 0);
			texture->CreateFillRectangleToTexture(sizeWidth - (borderWidth * 2), sizeHeight - (borderWidth * 2), FieldColor, 0 + borderWidth, 0 + borderWidth);
			TextureList.push_back(texture);
			texture = nullptr;
			// TEKST ps. dużo łątwiej stworzyć taką samą teksturę niż ja probwac zrzucic z gpu a wygladac to bedzie lepiej czanim ja "wyczyszcze" nisczy to sesns ktory chcialem miec dla tego "zastosowania" ale dziala.
			texture = new LTexture(window->renderer);
			texture->CreateTexture(sizeWidth, sizeHeight);
			texture->ClearTexture();
			//texture->CreateFillRectangleToTexture(sizeWidth, sizeHeight, borderColor, 0, 0);
			//texture->CreateFillRectangleToTexture(sizeWidth - (borderWidth * 2), sizeHeight - (borderWidth * 2), FieldColor, 0 + borderWidth, 0 + borderWidth);
			//texture->SetTexttoTexture(text);
			TextureList.push_back(texture);
	}


	~TextInputField() {
		for (auto& obj : TextureList) {
			obj->destroy();
			delete obj;
		}
	}
};

class DiagramTemplate : public ObjectRender
{
protected:
	int scaleDiagram = 1;
	int PixelSize = 1;
	float renderposX = 0;
	float renderposY = 0;
public:
	DiagramTemplate(GameWindow& win):ObjectRender(win) {

	 }
	 virtual ~DiagramTemplate() {};
	// ustawia "kwadrat" rysowania czyli 1 [j] = kwadratowi 5x5 przykladowo.
	void SetPixelSize(int n) {
		PixelSize = n;
	}
	void SetscaleDiagram(int n) {
		scaleDiagram = n;
	}
	int GetPixelSize() {
		return PixelSize;
	}
	int GetscaleDiagram() {
		return scaleDiagram;
	}
	// przesuwanie calego wykresu przyda sie Bardzo. Do event Listener.
private:

};

class axis: public DiagramTemplate
{
public:
	void rysuj() override;
	void handleEvent(SDL_Event& ev) override {};
	axis(GameWindow& win);
	~axis();

private:
};
// to niemilosiernie rosnie + w zla strone
axis::axis(GameWindow& win) : DiagramTemplate(win)
{
	// sneaky niebiezpieczne >":) ale dziala wiec mi sie nie chce. Spoiler z przyszłosci: nie dziala poprawnie xD windows ma swoj garbage collector ktory zapewnie przechowuje te super wartosci 
	/*
	int *tab = window->GetLogicSize();
	sizeWidth = tab[0];
	sizeHeight = tab[1];
	*/
	// TO DO: przerzucic to do Rysuj() tu tylko dac tworzenie wielkosci tekstur skala bedzie sie zmieniac dynamicznie.
	sizeWidth = window->GetLogicWidth();
	sizeHeight = window->GetLogicHeight();
	PixelSize = 10;
	scaleDiagram = 4;
	xPos = 0;
	yPos = 0;
	float const centerY = sizeHeight / 2;
	float const centerX = sizeWidth / 2;
	//tworzenie osi Y z odpowiednia skala(zadzialaj pls od strzala)
	LTexture* texture = new LTexture(window->renderer);
	texture->CreateTexture(PixelSize * 3, sizeHeight);
	texture->ClearTexture();
	texture->CreateFillRectangleToTexture(PixelSize, sizeHeight, SDL_Color(0, 0, 0, 255), PixelSize, 0);
	// totalny benger petla.
	for (int i = 0; i < centerY + 5; i = i + PixelSize) { // dodane +5 NA PEWNO wyrenderowal cala oske
		if (((i / PixelSize) % scaleDiagram) == 0) {
			texture->CreateFillRectangleToTexture(PixelSize * 3, PixelSize, SDL_Color(0, 0, 0, 255), 0, centerY + i - (PixelSize / 2));
			texture->CreateFillRectangleToTexture(PixelSize * 3, PixelSize, SDL_Color(0, 0, 0, 255), 0, centerY - i - (PixelSize / 2));
			// ale bedzie rizz jak to zadziala taki tuff bede.
		}
	}
	texture->CreateFillRectangleToTexture(PixelSize * 3, PixelSize, SDL_Color(0, 128, 0, 255), 0, centerY - (PixelSize / 2));
	TextureList.push_back(texture); // GUWNO ORZYLO od strzala.



	texture = nullptr;
	//tworzenie osi X z odpowiednia skala(zadzialaj pls od strzala)
	texture = new LTexture(window->renderer);
	texture->CreateTexture(sizeWidth, PixelSize * 3);
	texture->ClearTexture();
	texture->CreateFillRectangleToTexture(sizeWidth, PixelSize, SDL_Color(0, 0, 0, 255), 0, PixelSize);
	// totalny benger petla.
	for (int i = 0; i < centerX + 5; i = i + PixelSize) { // dodane +5 NA PEWNO wyrenderowal cala oske
		if (((i / PixelSize) % scaleDiagram) == 0) {
			texture->CreateFillRectangleToTexture(PixelSize, PixelSize * 3, SDL_Color(0, 0, 0, 255), centerX + i - (PixelSize / 2), 0);
			texture->CreateFillRectangleToTexture(PixelSize, PixelSize * 3, SDL_Color(0, 0, 0, 255), centerX - i - (PixelSize / 2), 0);
			// ale bedzie rizz jak to zadziala taki tuff bede.
		}
	}
	texture->CreateFillRectangleToTexture(PixelSize, PixelSize * 3, SDL_Color(0, 128, 0, 255), centerX - (PixelSize / 2), 0);
	TextureList.push_back(texture); // GUWNO ORZYLO od strzala.

}


// wez Rozmiar w tym wypadku okna najwyzej zmienie to na reczne dodawnaie zobacz jak.
void axis::rysuj(){
	
	/*
	for (auto& obj : TextureList) {
		//wez sie wyrenderuj na srodku pls.
		float renderpos = (sizeWidth / 2.0f) - (PixelSize * 3.0f / 2.0f);
		obj->render(renderpos, 0);

	}
	*/
	float renderpos_x = (sizeWidth / 2.0f) - (PixelSize * 3.0f / 2.0f);
	TextureList.at(0)->render(renderpos_x, 0);

	float renderpos_y = (sizeHeight / 2.0f) - (PixelSize * 3.0f / 2.0f);
	TextureList.at(1)->render(0, renderpos_y);
}

axis::~axis()
{
	for (auto& obj : TextureList) {
		obj->destroy();   
		delete obj;
	}
}

class FunctionDraw: public DiagramTemplate
{
private:
	std::string FunctionString = "";
public:
	FunctionDraw(GameWindow& w);
	~FunctionDraw();
	void rysuj() override;
	void handleEvent(SDL_Event& ev) override {};
	void SetStringFunction(std::string st);
};

FunctionDraw::FunctionDraw(GameWindow& w): DiagramTemplate(w)
{
	sizeWidth = window->GetLogicWidth();
	sizeHeight = window->GetLogicHeight();
	PixelSize = 10;
	scaleDiagram = 4;
	xPos = 0;
	yPos = 0;
	renderposX = sizeWidth / 2 - PixelSize / 2;
	renderposY = sizeHeight / 2 - PixelSize / 2;
	LTexture* texture = new LTexture(window->renderer);
	texture->CreateTexture(sizeWidth,sizeHeight);
	texture->ClearTexture();
	TextureList.push_back(texture);
}
void FunctionDraw::SetStringFunction(std::string st){
	FunctionString = st;
}

void FunctionDraw::rysuj() {
    TextureList.at(0)->ClearTexture();
	FunctionString = "x^3"; // dodac przetwarzanie freaky niepoprawnych wartosci. prawie dziala ale wciaz niepoprawnie trzeba bedzie sprawdzac po porstu funkcje oblicz rpn
    FunCpption funkcja(FunctionString); // tu sie wywala.
    std::vector<float> pointsX;
    std::vector<float> pointsY;

	// Liczenie surowych wartosci i wrzucanie do tablic.
    for (int i = -((sizeWidth / PixelSize) / 2); i < ((sizeWidth / PixelSize) / 2); i++) {
        funkcja.paramentry["x"] = static_cast<double>(i) / static_cast<double>(scaleDiagram);
        float yValue = funkcja.obliczRPN();
        float drawX = renderposX + (i * PixelSize);
        float drawY = renderposY - (round(yValue * scaleDiagram) * PixelSize);
        
        if (drawY >= 0 && drawY < sizeHeight) {
            pointsX.push_back(drawX);
            pointsY.push_back(drawY);
        }
    }
    
    // Rysowanie pierw wypelnieni potem w osobnej petli "punkty" z rzeczywistymi (zaokraglonymi)wartosciami.
    for (int i = 0; i < pointsX.size(); i++) {
    if (i > 0) {
        float diff = abs(pointsY[i] - pointsY[i-1]);
        if (diff > PixelSize) {
    		float minY = min(pointsY[i], pointsY[i-1]);
    		float maxY = max(pointsY[i], pointsY[i-1]);
    		float fillX = (pointsY[i] < pointsY[i-1]) ? pointsX[i] : pointsX[i-1]; // warunek na wartosci od srodka osi.
    		for (float fillY = minY; fillY <= maxY; fillY += PixelSize) {
        		TextureList.at(0)->CreateFillRectangleToTexture(PixelSize, PixelSize, SDL_Color(255, 165, 0, 255),fillX, fillY);
    			}
			}
    	}
	}
	// petla pelnych puntktow.
    for (int i = 0; i < pointsX.size(); i++) {
		TextureList.at(0)->CreateFillRectangleToTexture(PixelSize, PixelSize, SDL_Color(255, 255, 0, 255),pointsX[i], pointsY[i]);
	}
	TextureList.at(0)->render(xPos, yPos);
}
FunctionDraw::~FunctionDraw()
{
	for (auto& obj : TextureList) {
		obj->destroy();   
		delete obj;
	}
}

class Grid : public DiagramTemplate {
public:
	Grid(GameWindow& w);
	~Grid();
	void rysuj() override;
	void handleEvent(SDL_Event& ev) override {};
private:
};
Grid::Grid(GameWindow& w) : DiagramTemplate(w) {
	sizeWidth = window->GetLogicWidth();
	sizeHeight = window->GetLogicHeight();
	PixelSize = 10;
	scaleDiagram = 4;
	xPos = 0;
	yPos = 0;
	renderposX = sizeWidth / 2 - PixelSize / 2;
	renderposY = sizeHeight / 2 - PixelSize / 2;
	LTexture* texture = new LTexture(window->renderer);
	texture->CreateTexture(sizeWidth, sizeHeight);
	texture->ClearTexture();
	TextureList.push_back(texture);
}
void Grid::rysuj() {
	TextureList.at(0)->ClearTexture();
	float centerY = sizeHeight / 2;
	float centerX = sizeWidth / 2;
	for (int i = 0; i < centerY + 5; i += PixelSize) {
		if (((i / PixelSize) % scaleDiagram) == 0) {
			for (int j = 0; j < centerX + 5; j += PixelSize) {
				if (((j / PixelSize) % scaleDiagram) == 0) {
					TextureList.at(0)->CreateFillRectangleToTexture(PixelSize, PixelSize, SDL_Color(150, 150, 255, 240), centerX + j - (PixelSize / 2), centerY + i - (PixelSize / 2));
					TextureList.at(0)->CreateFillRectangleToTexture(PixelSize, PixelSize, SDL_Color(150, 150, 255, 240), centerX - j - (PixelSize / 2), centerY + i - (PixelSize / 2));
					TextureList.at(0)->CreateFillRectangleToTexture(PixelSize, PixelSize, SDL_Color(150, 150, 255, 240), centerX + j - (PixelSize / 2), centerY - i - (PixelSize / 2));
					TextureList.at(0)->CreateFillRectangleToTexture(PixelSize, PixelSize, SDL_Color(150, 150, 255, 240), centerX - j - (PixelSize / 2), centerY - i - (PixelSize / 2));
				}
			}
		}
	}

	TextureList.at(0)->render(xPos, yPos);
}

Grid::~Grid() {
	for (auto& obj : TextureList) {
		obj->destroy();
		delete obj;
	}
}

// bloczek ktory bedzie dla napisow obrazow praktycznie surowy LTexture szczerze z niego moglem dziedziczyc wszystko
class ViewBlock : public ObjectRender
{
private:
	/* data */
	// dodac zmienna by blokowac np jesli uzytkowni uzyje CreateText nie moze juz uzyc CreateTexture() chociaż możę.
public:
	ViewBlock(GameWindow& win);
	~ViewBlock();
	void CreateTexture(int w,int h); 
	void addText(const char* text, int size, int textalign, const char* fontpath, SDL_Color c);
	//void addImage();
	void addFillRectangle(float w, float h, float xpos, float ypos, SDL_Color buttonColor);
	void CreateText(const char* text, int size, float xpos, float ypos, int textalign, const char* fontpath, SDL_Color c); // domyslnie przezroczyste tlo
	//void CreateImage(std::string path);
	void rysuj() override;
	//void handleEvent(SDL_Event& ev) override {};

};

ViewBlock::ViewBlock(GameWindow& win): ObjectRender(win)
{

}

void ViewBlock::CreateTexture(int w,int h){
	sizeWidth = w;
	sizeHeight = h;
	LTexture* texture = new LTexture(window->renderer);
	texture->CreateTexture(sizeWidth, sizeHeight);
	texture->ClearTexture();
	TextureList.push_back(texture);

}
void ViewBlock::addText(const char* text, int size, int textalign, const char* fontpath, SDL_Color c){
	TextureList.at(0)->SetTexttoTexture(text, size, textalign, fontpath, c);
}
void ViewBlock::CreateText(const char* text, int size, float xpos, float ypos, int textalign, const char* fontpath, SDL_Color c) {
	LTexture* texture = new LTexture(window->renderer);
	texture->CreateTextTexture(text, 20, fontpath, c);
	this->xPos = xpos;
	this->yPos = ypos;
	TextureList.push_back(texture);
}
void ViewBlock::addFillRectangle(float w, float h, float xpos, float ypos, SDL_Color buttonColor) {

}

void ViewBlock::rysuj(){
	TextureList.at(0)->render(this->xPos, yPos);
}

ViewBlock::~ViewBlock()
{
	for (auto& obj : TextureList) {
		obj->destroy();
		delete obj;
	}
}





void TestVoid() {
	SDL_Log("Wcisnieto przycisk i wywolano funkcje void !");
}

int main(int argc, char* argv[])
{
	GameWindow gw(1280,720,"Despix");
	gw.InitWindow();
	gw.SetLogicWindowSize(1280, 720);
	gw.InitLogicWindowSize();
	gw.SetBackgroundColor(SDL_Color(125, 125, 125));
	gw.SetLogicAspectRatio(16, 9, 16, 9);
	Grid grid(gw);
	axis os(gw);
	FunctionDraw funkcja(gw);
	Przycisk guzik(gw,300,100,100,100,SDL_Color(255,0,0,255),SDL_Color(0,0,0,255),8,"TEKST",TestVoid);
	Przycisk cwel(gw,100,50,1000,600,SDL_Color(255,0,0,255),SDL_Color(0,0,0,255),8,"test",TestVoid);
	//TextInputField TextInput(gw,300,80,500,250,SDL_Color(255,255,255,255),SDL_Color(0,0,0,255),5);

	gw.Run();
	return 0;
}
