#ifndef AIZO2_UTILS_H
#define AIZO2_UTILS_H

#include <string>
#include <chrono>
#include <iostream>
#include "Graph.h"

void loadFromFile(const char* filename, GraphMatrix*& gm, GraphList*& gl);
void generateRandomGraph(int vertices, int density, GraphMatrix*& graphMatrix, GraphList*& graphList);
void saveResultToFile(const std::string& filename, const std::string& algoName, int vertices, double density, long long timeUs);
double calculateDensityFromMatrix(GraphMatrix* gm);

//mierzenie czasu algorytmu
template <typename AlgoType, typename GraphType>
void measureAndRecord(const std::string& algoName, int vertices, double density, const std::string& outputFile,
                      AlgoType& algoObject, void (AlgoType::*methodPtr)(GraphType*), GraphType* graphPtr) {

    auto start = std::chrono::high_resolution_clock::now();
    // Wywołanie metody algorytmu na przekazanym obiekcie grafu za pomocą wskaźnika na metodę
    (algoObject.*methodPtr)(graphPtr);

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    std::cout << " czas: " << duration << " us\n";
    saveResultToFile(outputFile, algoName, vertices, density, duration);
}

#endif //AIZO2_UTILS_H