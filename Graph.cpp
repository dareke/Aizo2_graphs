#include "Graph.h"
#include <iostream>

ListNode::ListNode(int d, int w) : dest(d), weight(w), next(nullptr) {}

GraphMatrix::GraphMatrix(int vertices) {
    V = vertices;
    E = 0;
    matrix = new int*[V];
    for (int i = 0; i < V; ++i) {
        matrix[i] = new int[V];
        for (int j = 0; j < V; ++j) {
            matrix[i][j] = 0;
        }
    }
}

GraphMatrix::~GraphMatrix() {
    for (int i = 0; i < V; ++i) delete[] matrix[i];
    delete[] matrix;
}

void GraphMatrix::addEdge(int src, int dest, int weight) {
    matrix[src][dest] = weight;
    matrix[dest][src] = weight; // Graf nieskierowany dla MST
    E++;
}

void GraphMatrix::print() {
    std::cout << "--- Macierz Sasiedztwa ---\n";
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) std::cout << matrix[i][j] << "\t";
        std::cout << "\n";
    }
}

GraphList::GraphList(int vertices) {
    V = vertices;
    E = 0;
    adjList = new ListNode*[V];
    for (int i = 0; i < V; ++i) adjList[i] = nullptr;
}

GraphList::~GraphList() {
    for (int i = 0; i < V; ++i) {
        ListNode* current = adjList[i];
        while (current != nullptr) {
            ListNode* next = current->next;
            delete current;
            current = next;
        }
    }
    delete[] adjList;
}

void GraphList::addEdge(int src, int dest, int weight) {
    ListNode* newNode1 = new ListNode(dest, weight);
    newNode1->next = adjList[src];
    adjList[src] = newNode1;

    ListNode* newNode2 = new ListNode(src, weight);
    newNode2->next = adjList[dest];
    adjList[dest] = newNode2; // Graf nieskierowany
    E++;
}

void GraphList::print() {
    std::cout << "--- Lista Sasiedztwa ---\n";
    for (int i = 0; i < V; i++) {
        std::cout << "Wierzcholek " << i << ": ";
        ListNode* current = adjList[i];
        while (current != nullptr) {
            std::cout << "->" << current->dest << "(" << current->weight << ") ";
            current = current->next;
        }
        std::cout << "\n";
    }
}
