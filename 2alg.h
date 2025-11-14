#ifndef ALG2_H
#define ALG2_H

#include <vector>
#include <string>

// ќптимизированна€ структура: список смежности с весами
struct Edge {
    int to;
    int weight;

    Edge(int t, int w) : to(t), weight(w) {}
};

class Algorithm2 {
private:
    int n; // количество вершин
    std::vector<std::vector<Edge>> adjList; // список смежности

    int greedyTSP(int start, std::vector<int>& path);
    int findMinEdge(int& u, int& v);

public:
    Algorithm2();
    void readFromFile(const std::string& filename);
    void solve();
    void writeToFile(const std::string& filename);

    int minCost;
    std::vector<int> bestPath;
};

#endif