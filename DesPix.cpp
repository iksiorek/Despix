// DesPix.cpp: definiuje punkt wejścia dla aplikacji.
//

#include "DesPix.h"
using namespace std;

class FunCpption {       
private:
	enum class TypTokenu {
		BRAK,
		LICZBA,
		OPERATOR,    // + - * / ) (
		FUNKCJA,     // sin cos log
		ZMIENNA      // x a c cokolwiek
	};
	enum class OperatorDzialania {
		BRAK, DODAWANIE, ODEJMOWANIE, MNOZENIE, DZIELENIE, NAWIAS_P, NAWIAS_L, POTEGOWANIE, PIERWIASTKOWANIE, FUNKCJA

	};
	struct Token {
		TypTokenu typ;
		double wartosc;
		string nazwa;
		OperatorDzialania rodzaj;
	};
	std::vector<Token> PTokenList;
	std::string StringFunction = "";
	std::vector<Token> tokenizer(std::string function) { // zrobic funkcje do lower_case rozwiaze to problem z wieloma rzeczami
		std::vector<Token> TokenList;
		// od najdluzszego do najkrotszego
		std::string listafunkcji[] = { "max","min","sin","cos","ctg","pi","tg" };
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
				i = inumber - 1; // Jest to po to by nie przeskakiwać nad kolejnymi znakami 
			}
			//sprawdzanie zmiennych i funkcji matematycznych i symboli. tu prosty warunek negujący 1 
			else if (c >= 'a' && c <= 'z' || c >= 'A' && c <= 'Z') { // else poniewaz jesli 1 kod sie wykona ten pominie i przeskoczy do nastepnej interacji petly
				bool znalazlFunkcje = false;
				//jak ta petla DOKLADNIE dziala TO DO:
				for (std::string nazwa : listafunkcji) {
					// czy od pozycji i zaczyna się ta funkcja?
					if (function.substr(i, nazwa.length()) == nazwa) {
						TokenList.push_back({ TypTokenu::FUNKCJA, 0, nazwa, OperatorDzialania::FUNKCJA });
						i += nazwa.length() - 1;
						znalazlFunkcje = true;
						break;
					}
				}
				// jeśli nie funkcja – to zmienna (x, a, b itd.) przeskakuje i sprawdza znak po znaku w takim wypadku
				if (!znalazlFunkcje) {
					std::string zm(1, c);  // pojedynczy znak jako string
					TokenList.push_back({ TypTokenu::ZMIENNA, 0, zm, OperatorDzialania::BRAK });
					paramentry[zm] = 1;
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

		//Szpont GPT nie chce mi sie tego pisac
		for (int i = 0; i < TokenList.size() - 1; i++) {
			bool lewaCyfraLubZmienna =
				TokenList[i].typ == TypTokenu::LICZBA ||
				TokenList[i].typ == TypTokenu::ZMIENNA;
			bool praweFunkcjaLubNawias =
				TokenList[i + 1].typ == TypTokenu::FUNKCJA ||
				TokenList[i + 1].typ == TypTokenu::ZMIENNA ||
				TokenList[i + 1].rodzaj == OperatorDzialania::NAWIAS_L;

			if (lewaCyfraLubZmienna && praweFunkcjaLubNawias) {
				// wstaw * między nimi
				TokenList.insert(TokenList.begin() + i + 1,
					{ TypTokenu::OPERATOR, 0, "", OperatorDzialania::MNOZENIE });
				i++;
			}
		}


		return TokenList;
	}

	std::vector<Token> TokenListToRPN(std::vector<Token> list) {
		std::vector<Token> RPNlist;
		std::vector<Token> stos;

		//przypisanie priorytetow operatorom dzialania i jest to lambda(nielegalne zdefiniowanie funkcji wewnatrz funkcji)
		auto priorytet = [](OperatorDzialania op) {
			switch (op) {
			case OperatorDzialania::DODAWANIE:
			case OperatorDzialania::ODEJMOWANIE: return 1;
			case OperatorDzialania::MNOZENIE:
			case OperatorDzialania::DZIELENIE:   return 2;
			case OperatorDzialania::POTEGOWANIE:       return 3;
			default: return 0;
			}
			};
		//lambda 2
		auto czyPrawy = [](OperatorDzialania op) {
			return op == OperatorDzialania::POTEGOWANIE;
			};

		for (int i = 0; i < list.size(); i++) {
			Token t = list.at(i);

			// liczba lub zmienna – od razu na wyjście
			if (t.typ == TypTokenu::LICZBA || t.typ == TypTokenu::ZMIENNA) {
				RPNlist.push_back(t);
			}

			// funkcja – na stos
			else if (t.typ == TypTokenu::FUNKCJA) {
				stos.push_back(t);
			}

			// operator
			else if (t.typ == TypTokenu::OPERATOR) {

				// nawias lewy – na stos
				if (t.rodzaj == OperatorDzialania::NAWIAS_L) {
					stos.push_back(t);
				}

				// nawias prawy petla az do lewego
				else if (t.rodzaj == OperatorDzialania::NAWIAS_P) {
					while (!stos.empty() &&
						stos.back().rodzaj != OperatorDzialania::NAWIAS_L) {
						RPNlist.push_back(stos.back());
						stos.pop_back();
					}
					stos.pop_back();

					// jeśli na wierzchu stosu funkcja
					if (!stos.empty() && stos.back().typ == TypTokenu::FUNKCJA) {
						RPNlist.push_back(stos.back());
						stos.pop_back();
					}
				}

				// zwykły operator
				else {
					while (!stos.empty() &&
						stos.back().rodzaj != OperatorDzialania::NAWIAS_L &&
						(priorytet(stos.back().rodzaj) > priorytet(t.rodzaj) ||
							(priorytet(stos.back().rodzaj) == priorytet(t.rodzaj)
								&& !czyPrawy(t.rodzaj)))) {
						RPNlist.push_back(stos.back());
						stos.pop_back();
					}
					stos.push_back(t);
				}
			}
		}

		// wyrzuć co zostało na stosie
		while (!stos.empty()) {
			RPNlist.push_back(stos.back());
			stos.pop_back();
		}

		return RPNlist;
	}
	public:
	double obliczRPN() {
		std::vector<Token> rpn = PTokenList;
		std::vector<double> stos;

		for (auto& t : rpn) { // to je po prostu for each bobicki GAZPROM
			if (t.typ == TypTokenu::LICZBA) {
				stos.push_back(t.wartosc);
			}
			else if (t.typ == TypTokenu::ZMIENNA) {
				auto it = paramentry.find(t.nazwa);
				stos.push_back(it->second);
			}

			else if (t.typ == TypTokenu::OPERATOR) {
				double b = stos.back();
				stos.pop_back();  // druga myszula
				double a = stos.back();
				stos.pop_back();  // pierwsza liczunia

				switch (t.rodzaj) {
				case OperatorDzialania::DODAWANIE:    stos.push_back(a + b); break;
				case OperatorDzialania::ODEJMOWANIE:  stos.push_back(a - b); break;
				case OperatorDzialania::MNOZENIE:     stos.push_back(a * b); break;
				case OperatorDzialania::DZIELENIE:    stos.push_back(a / b); break;
				case OperatorDzialania::POTEGOWANIE:  stos.push_back(pow(a, b)); break;
				}
			}
			//TO DO: napisac dla funckji obliczanie wartosci
			else if (t.typ == TypTokenu::FUNKCJA) {
				double b = stos.back();
				stos.pop_back();  // druga myszula
				double a = stos.back();
				stos.pop_back();  // pierwsza liczunia

				switch (t.rodzaj) {
				case OperatorDzialania::DODAWANIE:    stos.push_back(a + b); break;
				case OperatorDzialania::ODEJMOWANIE:  stos.push_back(a - b); break;
				case OperatorDzialania::MNOZENIE:     stos.push_back(a * b); break;
				case OperatorDzialania::DZIELENIE:    stos.push_back(a / b); break;
				case OperatorDzialania::POTEGOWANIE:  stos.push_back(pow(a, b)); break;
				}
			}

		}

		return stos.back();  // wynik(co tu kurwa sie dzieje pomalu trace rozumnosc w tym kodzie
	}
	void TokenPrintList() {
		std::vector<Token> listaTokenow = PTokenList;
		cout << "Rozmiar TokenList: " << listaTokenow.size() << '\n';
		for (auto& t : listaTokenow) {
			switch (t.typ) {
			case TypTokenu::LICZBA:   cout << "LICZBA:" << t.wartosc << "\n"; break;
			case TypTokenu::ZMIENNA:  cout << "ZMIENNA:" << t.nazwa << "\n"; break;
			case TypTokenu::OPERATOR:
				switch (t.rodzaj) {
				case OperatorDzialania::DODAWANIE:   cout << "OP:+\n"; break;
				case OperatorDzialania::ODEJMOWANIE: cout << "OP:-\n"; break;
				case OperatorDzialania::MNOZENIE:    cout << "OP:*\n"; break;
				case OperatorDzialania::DZIELENIE:   cout << "OP:/\n"; break;
				case OperatorDzialania::POTEGOWANIE:      cout << "OP:^\n"; break;
				case OperatorDzialania::NAWIAS_L:    cout << "OP:(\n"; break;
				case OperatorDzialania::NAWIAS_P:    cout << "OP:)\n"; break;
				default: cout << "OP:?\n"; break;
				}
				break;
			case TypTokenu::FUNKCJA:  cout << "FUNC:" << t.nazwa << "\n"; break;
			}
		}
	}
	FunCpption(std::string InputFunction){
		StringFunction = InputFunction;
		PTokenList = FunCpption::tokenizer(InputFunction);
		PTokenList = FunCpption::TokenListToRPN(PTokenList);
	}
	std::unordered_map<std::string, double> paramentry;
	//~FunCpption();
};

int main()
{
	FunCpption funkcja("6x+2");
	//funkcja.TokenPrintList();
	funkcja.paramentry["x"] = 2;
	double wynik = funkcja.obliczRPN();
	cout << wynik << endl;
	return 0;
}
