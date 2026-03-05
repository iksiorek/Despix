// DesPix.cpp: definiuje punkt wejścia dla aplikacji.
//

#include "DesPix.h"

using namespace std;

enum class TypTokenu {
	BRAK,
	LICZBA,
	OPERATOR,    // + - * / ) (
	FUNKCJA,     // sin cos log
	ZMIENNA      // x a c cokolwiek
};
enum class OperatorDzialania {
	BRAK,DODAWANIE,ODEJMOWANIE,MNOZENIE,DZIELENIE,NAWIAS_P,NAWIAS_L,POTEGOWANIE,PIERWIASTKOWANIE

};

struct Token {
	TypTokenu typ;
	double wartosc;      
	string nazwa;   
	OperatorDzialania rodzaj;
};

void tokenizer(std::string function){ // zrobic funkcje do lower_case rozwiaze to problem z wieloma rzeczami
	std::vector<Token> TokenList; 
	// od najdluzszego do najkrotszego
	std::string listafunkcji[] = {"max","min","sin","cos","ctg","pi","tg"};
	for (int i = 0, inumber = 0; i < function.length(); i++) {
		char c = function.at(i);
		//czy to liczba japierdole zadzialalo od strzala jestem PROGRAMISTOM(MuzykaTv playboicarti i te sprawy)
		if ((c >= '0') && (c <= '9')) {
			int inumber = i;
			while (inumber < (function.length()) && ((function.at(inumber) >= '0') && (function.at(inumber) <= '9') || (function.at(inumber) == '.'))) { //uzywanie at jest lepsze ale musze sobie przypomniec czemu
				inumber++;
			}
			std::string CutNumber = function.substr(i, inumber - i);
			Token liczba = { TypTokenu::LICZBA,stod(CutNumber),"",OperatorDzialania::BRAK };
			TokenList.push_back(liczba);
			i = inumber -1; // Jest to po to by nie przeskakiwać nad kolejnymi znakami 
		}
		//sprawdzanie zmiennych i funkcji matematycznych i symboli. tu prosty warunek negujący 1 
		else if (c >= 'a' && c <= 'z' || c >= 'A' && c <= 'Z') { // else poniewaz jesli 1 kod sie wykona ten pominie i przeskoczy do nastepnej interacji petly
			bool znalazlFunkcje = false;
			for (std::string nazwa : listafunkcji) {
				// czy od pozycji i zaczyna się ta funkcja?
				if (function.substr(i, nazwa.length()) == nazwa) {
					TokenList.push_back({ TypTokenu::FUNKCJA, 0, nazwa, OperatorDzialania::BRAK });
					i += nazwa.length() - 1;
					znalazlFunkcje = true;
					break;
				}
			}
			// jeśli nie funkcja – to zmienna (x, a, b itd.) przeskakuje i sprawdza znak po znaku w takim wypadku
			if (!znalazlFunkcje) {
				std::string zm(1, c);  // pojedynczy znak jako string
				TokenList.push_back({ TypTokenu::ZMIENNA, 0, zm, OperatorDzialania::BRAK });
			}
		}
		else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
			OperatorDzialania op;
			switch (c) {
			case '+': op = OperatorDzialania::DODAWANIE; break;
			case '-': op = OperatorDzialania::ODEJMOWANIE; break;
			case '*': op = OperatorDzialania::MNOZENIE; break;
			case '/': op = OperatorDzialania::DZIELENIE; break;
			case '^': op = OperatorDzialania::POTEGOWANIE; break;
			}
			TokenList.push_back({ TypTokenu::OPERATOR, 0, "", op });
		}

		// 4. NAWIASY
		else if (c == '(') {
			TokenList.push_back({ TypTokenu::OPERATOR, 0, "", OperatorDzialania::NAWIAS_L });
		}
		else if (c == ')') {
			TokenList.push_back({ TypTokenu::OPERATOR, 0, "", OperatorDzialania::NAWIAS_P });
		}
	}


	// IMPOSTOR while ((function.at(inumber) >= '0') && (function.at(inumber) <= '9') && (inumber < (function.length())) || (function.at(inumber) == '.'))

	std::cout << TokenList[0].wartosc << " " << static_cast<int>(TokenList[2].rodzaj) << "\n";
}

int main()
{
	std::string funkcja = "6x+2.5";
	tokenizer(funkcja);
	//RPN notacja 6x*2+
	cout << "Hello CMake." << endl;
	return 0;
}
