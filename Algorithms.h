//
// Created by Kuba on 25.05.2026.
//

#ifndef AIZO2_ALGORITHMS_H
#define AIZO2_ALGORITHMS_H


#include "Graph.h"

#include "Graph.h"

//struktura dla Kruskala
class DisjointSet {
    int* parent;
    int* rank;
public:
    DisjointSet(int n);
    ~DisjointSet();
    int find(int i);
    void unionSets(int i, int j);
};

void sortEdges(Edge* edges, int E);



class Kruskal {
public:
    void executeMatrix(GraphMatrix* gm);
    void executeList(GraphList* gl);
};

class Prim {
public:
    void executeMatrix(GraphMatrix* gm);
    void executeList(GraphList* gl);
};

void sortEdges(Edge* edges, int E);


#endif //AIZO2_ALGORITHMS_H
