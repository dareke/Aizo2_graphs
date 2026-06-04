
#include "Utils.h"
#include <fstream>
#include <iostream>
#include <cstdlib>

void loadFromFile(const char* filename, GraphMatrix*& gm, GraphList*& gl) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Blad otwarcia pliku w Utils::loadFromFile!\n";
        return;
    }

    int edges, vertices;
    file >> edges >> vertices;

    if (gm != nullptr) delete gm;
    if (gl != nullptr) delete gl;
    gm = new GraphMatrix(vertices);
    gl = new GraphList(vertices);

    for (int i = 0; i < edges; ++i) {
        int src, dest, weight;
        file >> src >> dest >> weight;
        gm->addEdge(src, dest, weight);
        gl->addEdge(src, dest, weight);
    }
    file.close();
    std::cout << "Graf wczytany z pliku pomyslnie.\n";
}

void generateRandomGraph(int vertices, int density, GraphMatrix*& graphMatrix, GraphList*& graphList) {
    if (graphMatrix != nullptr) delete graphMatrix;
    if (graphList != nullptr) delete graphList;
    graphMatrix = new GraphMatrix(vertices);
    graphList = new GraphList(vertices);

    int maxEdges = (vertices * (vertices - 1)) / 2;
    int targetEdges = (maxEdges * density) / 100;

    for (int i = 1; i < vertices; ++i) {
        int src = rand() % i;
        int dest = i;
        int weight = rand() % 100 + 1;
        graphMatrix->addEdge(src, dest, weight);
        graphList->addEdge(src, dest, weight);
    }

    int currentEdges = vertices - 1;

    while (currentEdges < targetEdges) {
        int src = rand() % vertices;
        int dest = rand() % vertices;

        if (src != dest && graphMatrix->matrix[src][dest] == 0) {
            int weight = rand() % 100 + 1;
            graphMatrix->addEdge(src, dest, weight);
            graphList->addEdge(src, dest, weight);
            currentEdges++;
        }
    }
    std::cout << "Graf losowy (V=" << vertices << ", G=" << density << "%) wygenerowany.\n";
}
// Zapis pomiarów do pliku
void saveResultToFile(const std::string& filename, const std::string& algoName, int vertices, double density, long long timeUs) {
    std::ofstream file(filename, std::ios::app); // ios::app wymusza dopisywanie na końcu pliku
    if (file.is_open()) {
        file << algoName << ";" << vertices << ";" << density << ";" << timeUs << "\n";
        file.close();
    } else {
        std::cout << "[Blad] Nie mozna otworzyc pliku '" << filename << "' do zapisu! Sprawdz sciezke.\n";
    }
}

// Funkcja obliczająca gęstość na podstawie macierzy sąsiedztwa
double calculateDensityFromMatrix(GraphMatrix* gm) {
    if (!gm || gm->V <= 1) return 0.0;
    int edgeCount = 0;
    for (int i = 0; i < gm->V; i++) {
        for (int j = i + 1; j < gm->V; j++) {
            if (gm->matrix[i][j] != 0) edgeCount++;
        }
    }
    double maxEdges = (gm->V * (gm->V - 1)) / 2.0;
    return (edgeCount / maxEdges) * 100.0;
}