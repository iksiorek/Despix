#pragma once	
#include <SDL3/SDL.h>
#include "../Objects/ObjectRender.h"
class DiagramTemplate : public ObjectRender
{
protected:
	int scaleDiagram = 1;
	int PixelSize = 1;
	float renderposX = 0;
	float renderposY = 0;
	bool changed = true;
	int oldPixelSize = 0;
	int oldScale = 0;
public:
	DiagramTemplate(GameWindow& win, int warstwa) :ObjectRender(win, warstwa) {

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