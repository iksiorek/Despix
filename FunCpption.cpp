#include "FunCpption.h"
#include <cmath>
//TO DO: Brak obslugi x po prawie strony przyklad:
// 5x => dziala poprawnie; x5 => zamienia w "x" nie dziala poprawnie >:(
//2.Problem problem z ujemnymi wartosciami typu -0.5 (PRIORYTETOWE)
using namespace std;

std::vector<FunCpption::Token> FunCpption::tokenizer(std::string function) {
    std::vector<Token> TokenList;
    std::string listafunkcji[] = { "max","min","sin","cos","ctg","pi","tg" };

    // zabezpieczenie przed pustym stringiem.
    if (function.empty() || function.find_first_not_of(" ") == std::string::npos) {
        return TokenList;
    }

    for (int i = 0, inumber = 0; i < function.length(); i++) {
        char c = function.at(i);
        if ((c >= '0') && (c <= '9')) {
            int inumber = i;
            while (inumber < (function.length()) && ((function.at(inumber) >= '0') && (function.at(inumber) <= '9') || (function.at(inumber) == '.'))) {
                inumber++;
            }
            std::string CutNumber = function.substr(i, inumber - i);
            Token liczba = { TypTokenu::LICZBA,stod(CutNumber),"",OperatorDzialania::BRAK };
            TokenList.push_back(liczba);
            i = inumber - 1;
        }
        // TO DO: tu jest "problem" a zarazem rozwiazanie jego
        else if (c >= 'a' && c <= 'z' || c >= 'A' && c <= 'Z') {
            bool znalazlFunkcje = false;
            for (std::string nazwa : listafunkcji) {
                // ZABEZPIECZENIE: Sprawd� czy nie wyjdziemy poza stringa
                if (i + nazwa.length() <= function.length()) {
                    if (function.substr(i, nazwa.length()) == nazwa) {
                        TokenList.push_back({ TypTokenu::FUNKCJA, 0, nazwa, OperatorDzialania::FUNKCJA });
                        i += nazwa.length() - 1;
                        znalazlFunkcje = true;
                        break;
                    }
                }
            }

            if (!znalazlFunkcje) {
                // ... reszta Twojego kodu dla zmiennej
                std::string zm(1, c);
                TokenList.push_back({ TypTokenu::ZMIENNA, 0, zm, OperatorDzialania::BRAK });
                if (paramentry.find(zm) == paramentry.end()) {
                    paramentry[zm] = 1.0;
                }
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
        else if (c == '(') {
            TokenList.push_back({ TypTokenu::OPERATOR, 0, "", OperatorDzialania::NAWIAS_L });
        }
        else if (c == ')') {
            TokenList.push_back({ TypTokenu::OPERATOR, 0, "", OperatorDzialania::NAWIAS_P });
        }
        // nieznany znak � ignoruj (zabezpieczenie przed @!$ itp). ps. Dzial faktycznie
    }
    // zabezpieczneie przed pusta lista
    if (TokenList.empty()) {
        return TokenList;
    }

    for (int i = 0; i < TokenList.size() - 1; i++) {
        bool lewaCyfraLubZmienna =
            TokenList[i].typ == TypTokenu::LICZBA ||
            TokenList[i].typ == TypTokenu::ZMIENNA;
        bool praweFunkcjaLubNawias =
            TokenList[i + 1].typ == TypTokenu::FUNKCJA ||
            TokenList[i + 1].typ == TypTokenu::ZMIENNA ||
            TokenList[i + 1].rodzaj == OperatorDzialania::NAWIAS_L;

        if (lewaCyfraLubZmienna && praweFunkcjaLubNawias) {
            TokenList.insert(TokenList.begin() + i + 1,
                { TypTokenu::OPERATOR, 0, "", OperatorDzialania::MNOZENIE });
            i++;
        }
    }

    return TokenList;
}

std::vector<FunCpption::Token> FunCpption::TokenListToRPN(std::vector<Token> list) {
    std::vector<Token> RPNlist;
    std::vector<Token> stos;
    // zabezpieczneie przed pusta lista nie musi dalej sprawdzac "przyspieszenie" dzialania
    if (list.empty()) {
        RPNlist = list;
        return RPNlist;
    }
    auto priorytet = [](OperatorDzialania op) {
        switch (op) {
        case OperatorDzialania::DODAWANIE:
        case OperatorDzialania::ODEJMOWANIE: return 1;
        case OperatorDzialania::MNOZENIE:
        case OperatorDzialania::DZIELENIE:   return 2;
        case OperatorDzialania::POTEGOWANIE: return 3;
        default: return 0;
        }
        };
    auto czyPrawy = [](OperatorDzialania op) {
        return op == OperatorDzialania::POTEGOWANIE;
        };

    for (int i = 0; i < list.size(); i++) {
        Token t = list.at(i);
        if (t.typ == TypTokenu::LICZBA || t.typ == TypTokenu::ZMIENNA) {
            RPNlist.push_back(t);
        }
        else if (t.typ == TypTokenu::FUNKCJA) {
            stos.push_back(t);
        }
        else if (t.typ == TypTokenu::OPERATOR) {
            if (t.rodzaj == OperatorDzialania::NAWIAS_L) {
                stos.push_back(t);
            }
            else if (t.rodzaj == OperatorDzialania::NAWIAS_P) {
                while (!stos.empty() && stos.back().rodzaj != OperatorDzialania::NAWIAS_L) {
                    RPNlist.push_back(stos.back());
                    stos.pop_back();
                }
                if (!stos.empty()) stos.pop_back();
                if (!stos.empty() && stos.back().typ == TypTokenu::FUNKCJA) {
                    RPNlist.push_back(stos.back());
                    stos.pop_back();
                }
            }
            else {
                while (!stos.empty() &&
                    stos.back().rodzaj != OperatorDzialania::NAWIAS_L &&
                    (priorytet(stos.back().rodzaj) > priorytet(t.rodzaj) ||
                        (priorytet(stos.back().rodzaj) == priorytet(t.rodzaj) && !czyPrawy(t.rodzaj)))) {
                    RPNlist.push_back(stos.back());
                    stos.pop_back();
                }
                stos.push_back(t);
            }
        }
    }
    while (!stos.empty()) {
        RPNlist.push_back(stos.back());
        stos.pop_back();
    }
    return RPNlist;
}

double FunCpption::obliczRPN() {
    if (PTokenList.empty()) return 0.0;

    std::vector<Token> rpn = PTokenList;
    std::vector<double> stos;

    for (auto& t : rpn) {
        if (t.typ == TypTokenu::LICZBA) {
            stos.push_back(t.wartosc);
        }
        else if (t.typ == TypTokenu::ZMIENNA) {
            auto it = paramentry.find(t.nazwa);
            if (it != paramentry.end()) {
                stos.push_back(it->second);
            }
            else {
                stos.push_back(0.0);  // zabezpiecznienie gdyby jakims cudem nie znaleziono jakies  zmiennej.
            }
        }
        else if (t.typ == TypTokenu::OPERATOR) {
            if (stos.size() < 2) return 0.0;  // zabezpieczenie, czemu ? Musze sobie przypomniec.
            double b = stos.back(); stos.pop_back();
            double a = stos.back(); stos.pop_back();
            switch (t.rodzaj) {
            case OperatorDzialania::DODAWANIE:   stos.push_back(a + b); break;
            case OperatorDzialania::ODEJMOWANIE: stos.push_back(a - b); break;
            case OperatorDzialania::MNOZENIE:    stos.push_back(a * b); break;
            case OperatorDzialania::DZIELENIE:
                // zabezpieczenie przed dzieleniem przez 0.
                stos.push_back(b != 0 ? a / b : 0.0); break;
            case OperatorDzialania::POTEGOWANIE: stos.push_back(pow(a, b)); break;
            }
        }
        else if (t.typ == TypTokenu::FUNKCJA) {
            if (stos.empty()) return 0.0;  // zabezpieczenie.

            // funkcje dwuargumentowe
            if (t.nazwa == "max" || t.nazwa == "min") {
                if (stos.size() < 2) return 0.0;
                double b = stos.back(); stos.pop_back();
                double a = stos.back(); stos.pop_back();
                if (t.nazwa == "max") stos.push_back(std::max(a, b));
                else                  stos.push_back(std::min(a, b));
            }
            // funkcje jednoargumentowe
            else {
                double a = stos.back(); stos.pop_back();
                if (t.nazwa == "sin") stos.push_back(sin(a));
                else if (t.nazwa == "cos") stos.push_back(cos(a));
                else if (t.nazwa == "tg")  stos.push_back(tan(a));
                else if (t.nazwa == "ctg") stos.push_back(1.0 / tan(a));
                else if (t.nazwa == "pi")  stos.push_back(3.14159265358979);
                else stos.push_back(a);  // nieznana funkcja � zwr�� argument
            }
        }
    }

    if (stos.empty()) return 0.0;  // zabezpieczenie!.
    return stos.back();
}

void FunCpption::TokenPrintList() {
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
            case OperatorDzialania::POTEGOWANIE: cout << "OP:^\n"; break;
            case OperatorDzialania::NAWIAS_L:    cout << "OP:(\n"; break;
            case OperatorDzialania::NAWIAS_P:    cout << "OP:)\n"; break;
            default: cout << "OP:?\n"; break;
            }
            break;
        case TypTokenu::FUNKCJA: cout << "FUNC:" << t.nazwa << "\n"; break;
        }
    }
}

FunCpption::FunCpption(std::string InputFunction, std::unordered_map<std::string, double>& zewnetrzneParametry): paramentry(zewnetrzneParametry) {
    // zabezpieczenie przed pustym lub niepoprawnym inputem zabezpieczenie zabezpieczen doslownie
    if (InputFunction.empty() ||
        InputFunction.find_first_not_of(" ") == std::string::npos) {
        StringFunction = "0";
        PTokenList = FunCpption::tokenizer("0");
        PTokenList = FunCpption::TokenListToRPN(PTokenList);
        return;
    }
    StringFunction = InputFunction;
    PTokenList = FunCpption::tokenizer(InputFunction);
    PTokenList = FunCpption::TokenListToRPN(PTokenList);
}


//zwraca nowa tablice z aktualnymi zmiennymi ?
std::vector<std::string> FunCpption::GetFoundVariables() {
    std::vector<std::string> found;
    for (auto& t : PTokenList) {
        if (t.typ == TypTokenu::ZMIENNA) {
            // Sprawdzamy, czy ju� nie dodali�my tej zmiennej do listy (�eby nie by�o duplikat�w)
            bool juzJest = false;
            for(auto& v : found) if(v == t.nazwa) juzJest = true;
            
            if (!juzJest) found.push_back(t.nazwa);
        }
    }
    return found; //zwraca aktualna tablice zmiennych
}
