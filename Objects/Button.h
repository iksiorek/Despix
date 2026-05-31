#include <SDL3/SDL.h>
#include "ObjectRender.h" //musi byc.
#include <functional>

class Button : public ObjectRender {
private:
	std::function<void()> callback = nullptr;
	int used = 0;
public:
	void rysuj() override;
	void handleEvent(SDL_Event& ev) override;
	Button() = delete;
	// zdefiniowanie listy tektur rozmariu i przycisku
	// "spakowac" tekstury do jednej na kazdy stan przycisku
	Button(GameWindow& win, float w, float h, float xpos, float ypos, SDL_Color buttonColor, SDL_Color borderColor, int borderWidth, const char* text, std::function<void()> cfun);
	~Button();
};