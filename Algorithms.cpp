#include "Algorithms.h"
#include <iostream>

//implementacja struktury pomocniczej Kruskala

DisjointSet::DisjointSet(int n) {
    parent = new int[n];
    rank = new int[n];
    for (int i = 0; i < n; ++i) {
        parent[i] = i;
        rank[i] = 0;
    }
}

DisjointSet::~DisjointSet() {
    delete[] parent;
    delete[] rank;
}

int DisjointSet::find(int i) {
    if (parent[i] == i) return i;
    return parent[i] = find(parent[i]);
}

void DisjointSet::unionSets(int i, int j) {
    int root_i = find(i);
    int root_j = find(j);
    if (root_i != root_j) {
        if (rank[root_i] < rank[root_j]) parent[root_i] = root_j;
        else if (rank[root_i] > rank[root_j]) parent[root_j] = root_i;
        else {
            parent[root_j] = root_i;
            rank[root_i]++;
        }
    }
}

void sortEdges(Edge* edges, int E) {
    for (int i = 0; i < E - 1; i++) {
        for (int j = 0; j < E - i - 1; j++) {
            if (edges[j].weight > edges[j + 1].weight) {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }
}

// --- KLASA KRUSKAL ---

void Kruskal::executeMatrix(GraphMatrix* gm) {
    if(!gm) return;
    int V = gm->V;
    int maxEdges = (V * (V - 1)) / 2;
    Edge* edges = new Edge[maxEdges];
    int edgeCount = 0;

    // Zbieranie krawędzi z górnego trójkąta macierzy (unikanie duplikatów)
    for (int i = 0; i < V; i++) {
        for (int j = i + 1; j < V; j++) {
            if (gm->matrix[i][j] != 0) {
                edges[edgeCount].src = i;
                edges[edgeCount].dest = j;
                edges[edgeCount].weight = gm->matrix[i][j];
                edgeCount++;
            }
        }
    }

    sortEdges(edges, edgeCount);
    DisjointSet ds(V);

    int mstWeight = 0;
    std::cout << "--- Krawedzie MST (Kruskal - Macierz) ---\n";
    for (int i = 0; i < edgeCount; i++) {
        int u = edges[i].src;
        int v = edges[i].dest;
        if (ds.find(u) != ds.find(v)) {
            mstWeight += edges[i].weight;
            ds.unionSets(u, v);
            std::cout << u << " - " << v << " [" << edges[i].weight << "]\n";
        }
    }
    std::cout << "-> Kruskal (Macierz) Calkowity koszt: " << mstWeight << "\n\n";
    delete[] edges;
}

void Kruskal::executeList(GraphList* gl) {
    if(!gl) return;
    int V = gl->V;
    // W optymalnym wariancie tworzymy tablicę wielkości ilości krawędzi
    Edge* edges = new Edge[gl->E];
    int edgeCount = 0;

    // Przeszukiwanie listy sąsiedztwa
    for (int i = 0; i < V; ++i) {
        ListNode* current = gl->adjList[i];
        while (current != nullptr) {
            // zapisujemy tylko te krawedzie, gdzie src < dest, żeby uniknąć duplikatów
            if (i < current->dest) {
                edges[edgeCount].src = i;
                edges[edgeCount].dest = current->dest;
                edges[edgeCount].weight = current->weight;
                edgeCount++;
            }
            current = current->next;
        }
    }

    sortEdges(edges, edgeCount);
    DisjointSet ds(V);

    int mstWeight = 0;
    std::cout << "--- Krawedzie MST (Kruskal - Lista) ---\n";
    for (int i = 0; i < edgeCount; i++) {
        int u = edges[i].src;
        int v = edges[i].dest;
        if (ds.find(u) != ds.find(v)) {
            mstWeight += edges[i].weight;
            ds.unionSets(u, v);
            std::cout << u << " - " << v << " [" << edges[i].weight << "]\n";
        }
    }
    std::cout << "-> Kruskal (Lista) Calkowity koszt: " << mstWeight << "\n\n";
    delete[] edges;
}

// --- KLASA PRIM ---

void Prim::executeMatrix(GraphMatrix* gm) {
    if(!gm) return;
    int V = gm->V;
    int* key = new int[V];
    bool* inMST = new bool[V];
    int* parent = new int[V];
    const int INF = 2147483647;

    for (int i = 0; i < V; i++) {
        key[i] = INF;
        inMST[i] = false;
        parent[i] = -1;
    }

    key[0] = 0;

    for (int count = 0; count < V - 1; count++) {
        int minKey = INF, u = -1;
        for (int v = 0; v < V; v++) {
            if (!inMST[v] && key[v] < minKey) {
                minKey = key[v];
                u = v;
            }
        }

        if (u == -1) break;
        inMST[u] = true;

        // Aktualizacja wag korzystając z macierzy sąsiedztwa
        for (int v = 0; v < V; v++) {
            int weight = gm->matrix[u][v];
            if (weight != 0 && !inMST[v] && weight < key[v]) {
                parent[v] = u;
                key[v] = weight;
            }
        }
    }

    int mstWeight = 0;
    std::cout << "--- Krawedzie MST (Prim - Macierz) ---\n";
    for (int i = 1; i < V; i++) {
        if (parent[i] != -1) {
            mstWeight += key[i];
            std::cout << parent[i] << " - " << i << " [" << key[i] << "]\n";
        }
    }
    std::cout << "-> Prim (Macierz) Calkowity koszt: " << mstWeight << "\n\n";

    delete[] key;
    delete[] inMST;
    delete[] parent;
}

void Prim::executeList(GraphList* gl) {
    if(!gl) return;
    int V = gl->V;
    int* key = new int[V];
    bool* inMST = new bool[V];
    int* parent = new int[V];
    const int INF = 2147483647;

    for (int i = 0; i < V; i++) {
        key[i] = INF;
        inMST[i] = false;
        parent[i] = -1;
    }

    key[0] = 0;

    for (int count = 0; count < V - 1; count++) {
        int minKey = INF, u = -1;
        for (int v = 0; v < V; v++) {
            if (!inMST[v] && key[v] < minKey) {
                minKey = key[v];
                u = v;
            }
        }

        if (u == -1) break;
        inMST[u] = true;

        // Aktualizacja wag korzystając z listy sąsiedztwa
        ListNode* current = gl->adjList[u];
        while (current != nullptr) {
            int v = current->dest;
            int weight = current->weight;
            if (!inMST[v] && weight < key[v]) {
                parent[v] = u;
                key[v] = weight;
            }
            current = current->next;
        }
    }

    int mstWeight = 0;
    std::cout << "--- Krawedzie MST (Prim - Lista) ---\n";
    for (int i = 1; i < V; i++) {
        if (parent[i] != -1) {
            mstWeight += key[i];
            std::cout << parent[i] << " - " << i << " [" << key[i] << "]\n";
        }
    }
    std::cout << "-> Prim (Lista) Calkowity koszt: " << mstWeight << "\n\n";

    delete[] key;
    delete[] inMST;
    delete[] parent;
}