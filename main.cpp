#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include "Graph.h"
#include "Utils.h"
#include "Algorithms.h"

// Struktura przechowująca ustawienia konfiguracyjne
struct Config {
    std::string mode = "test"; // "benchmark" lub "test"
    int vertices = 10;
    int density = 50;

    std::string source = "generator"; // "generator" lub "file"
    std::string input_file = "dane.txt";
    std::string output_file = "wyniki.csv";
    bool show_graph = false;

    bool run_prim_matrix = false;
    bool run_prim_list = false;
    bool run_kruskal_matrix = false;
    bool run_kruskal_list = false;
};

// Funkcja usuwająca białe znaki z początku i końca stringa (przydatne przy parsowaniu)
std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \r\n\t");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \r\n\t");
    return str.substr(first, (last - first + 1));
}

// Funkcja pomocnicza do zamiany stringa na bool
bool parseBool(const std::string& val) {
    return (val == "true" || val == "1" || val == "yes");
}

// menu dla trybu 'test'
void runMenu(GraphMatrix*& gm, GraphList*& gl, Kruskal& kruskalAlgo, Prim& primAlgo, const std::string& outputFile) {
    int choice = -1;
    int currentV = 0;
    double currentD = 0.0;

    while (choice != 0) {
        std::cout << "\nMenu Testowe:\n";
        std::cout << "1. Wczytaj graf z pliku\n";
        std::cout << "2. Wygeneruj graf losowy\n";
        std::cout << "3. Wyswietl graf (Macierz i Lista)\n";
        std::cout << "4. Algorytm Prima (na liscie)\n";
        std::cout << "5. Algorytm Prima (na macierzy)\n";
        std::cout << "6. Algorytm Kruskala (na liscie)\n";
        std::cout << "7. Algorytm Kruskala (na macierzy)\n";
        std::cout << "0. Wyjdz\n";
        std::cout << "Wybierz opcje: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                std::string filename;
                std::cout << "Podaj nazwe pliku: ";
                std::cin >> filename;
                loadFromFile(filename.c_str(), gm, gl);
                if (gm) {
                    currentV = gm->V;
                    currentD = calculateDensityFromMatrix(gm);
                }
                break;
            }
            case 2: {
                int v, density;
                std::cout << "Podaj liczbe wierzcholkow: ";
                std::cin >> v;
                std::cout << "Podaj gestosc (0-100%): ";
                std::cin >> density;
                generateRandomGraph(v, density, gm, gl);
                currentV = v;
                currentD = density;
                break;
            }
            case 3: {
                if (gm && gl) {
                    gm->print();
                    std::cout << "\n";
                    gl->print();
                } else {
                    std::cout << "Brak grafu w pamieci\n";
                }
                break;
            }
            case 4: {
                if (gl) measureAndRecord("Prim_Lista", currentV, currentD, outputFile, primAlgo, &Prim::executeList, gl);
                else std::cout << "Brak grafu w pamieci\n";
                break;
            }
            case 5: {
                if (gm) measureAndRecord("Prim_Macierz", currentV, currentD, outputFile, primAlgo, &Prim::executeMatrix, gm);
                else std::cout << "Brak grafu w pamieci\n";
                break;
            }
            case 6: {
                if (gl) measureAndRecord("Kruskal_Lista", currentV, currentD, outputFile, kruskalAlgo, &Kruskal::executeList, gl);
                else std::cout << "Brak grafu w pamieci\n";
                break;
            }
            case 7: {
                if (gm)
                    measureAndRecord("Kruskal_Macierz", currentV, currentD, outputFile, kruskalAlgo,
                                     &Kruskal::executeMatrix, gm);
                else std::cout << "Brak grafu w pamieci\n";
                break;
            }
            case 0:
                break;
            default:
                std::cout << "Nieznana opcja\n";
        }
    }
}

int main() {
    srand(time(NULL));

    GraphMatrix* gm = nullptr;
    GraphList* gl = nullptr;
    Kruskal kruskalAlgo;
    Prim primAlgo;
    Config config;

    std::string configFilename = "config.txt";
    std::ifstream configFile(configFilename);

    if (!configFile.is_open()) {
        std::cout << "Blad: Nie mozna otworzyc pliku konfiguracyjnego\n";
        return 1;
    }

    std::string line;

    //odczyt configu
    while (std::getline(configFile, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        size_t delimiterPos = line.find('=');
        if (delimiterPos != std::string::npos) {
            std::string key = trim(line.substr(0, delimiterPos));
            std::string value = trim(line.substr(delimiterPos + 1));

            if (key == "mode") config.mode = value;
            else if (key == "vertices") config.vertices = std::stoi(value);
            else if (key == "density") config.density = std::stoi(value);
            else if (key == "source") config.source = value;
            else if (key == "input_file") config.input_file = value;
            else if (key == "output_file") config.output_file = value;
            else if (key == "show_graph") config.show_graph = parseBool(value);
            else if (key == "run_prim_matrix") config.run_prim_matrix = parseBool(value);
            else if (key == "run_prim_list") config.run_prim_list = parseBool(value);
            else if (key == "run_kruskal_matrix") config.run_kruskal_matrix = parseBool(value);
            else if (key == "run_kruskal_list") config.run_kruskal_list = parseBool(value);
        }
    }
    configFile.close();

    //tryb testowy z menu
    if (config.mode == "test") {
        runMenu(gm, gl, kruskalAlgo, primAlgo, config.output_file);
    }
    //tryb benchmarkowy
    else {
        std::cout << "\nTryb benchmarkowy\n\n";
        double finalDensity = config.density;
        //wcczytanie/generacja danych
        if (config.source == "file") {
            loadFromFile(config.input_file.c_str(), gm, gl);
            if (gm) {
                finalDensity = calculateDensityFromMatrix(gm);
            }
        }
        else if (config.source == "generator") {
            generateRandomGraph(config.vertices, config.density, gm, gl);
        }
        else {
            std::cout << "Blad: Nieprawidłowy parametr 'source' ('generator' lub 'file')" << config.source << ")\n";
            return 1;
        }

        //Wyswietlenie grafu
        if (config.show_graph) {
            if (gm && gl) {
                gm->print();
                gl->print();
            } else {
                std::cout << "Blad: Brak Grafu!\n";
            }
        }

        // 3. Uruchamianie wybranych algorytmow
        if (config.run_prim_matrix) {
            if (gm) measureAndRecord("Prim_Macierz", gm->V, finalDensity, config.output_file, primAlgo, &Prim::executeMatrix, gm);
            else std::cout << "Brak macierzy dla Prim!\n";
        }
        if (config.run_prim_list) {
            if (gl) measureAndRecord("Prim_Lista", gl->V, finalDensity, config.output_file, primAlgo, &Prim::executeList, gl);
            else std::cout << "Brak listy dla Prim!\n";
        }
        if (config.run_kruskal_matrix) {
            if (gm) measureAndRecord("Kruskal_Macierz", gm->V, finalDensity, config.output_file, kruskalAlgo, &Kruskal::executeMatrix, gm);
            else std::cout << "Brak macierzy dla Kruskala\n";
        }
        if (config.run_kruskal_list) {
            if (gl) measureAndRecord("Kruskal_Lista", gl->V, finalDensity, config.output_file, kruskalAlgo, &Kruskal::executeList, gl);
            else std::cout << "Brak listy dla Kruskala\n";
        }
    }

    // cleanup
    if (gm) delete gm;
    if (gl) delete gl;

    std::cout << "Zakonczono dzialanie programu.\n";
    system("pause");
    return 0;
}