

#ifndef AIZO2_GRAPH_H
#define AIZO2_GRAPH_H
// Struktura krawędzi
struct Edge {
    int src;
    int dest;
    int weight;
};

// Element listy sąsiedztwa
struct ListNode {
    int dest;
    int weight;
    ListNode* next;
    ListNode(int d, int w);
};

// Reprezentacja macierzowa
class GraphMatrix {
public:
    int V;
    int E;
    int** matrix;

    GraphMatrix(int vertices);
    ~GraphMatrix();

    void addEdge(int src, int dest, int weight);
    void print();
};

// Reprezentacja listowa
class GraphList {
public:
    int V;
    int E;
    ListNode** adjList;

    GraphList(int vertices);
    ~GraphList();

    void addEdge(int src, int dest, int weight);
    void print();
};

#endif //AIZO2_GRAPH_H
