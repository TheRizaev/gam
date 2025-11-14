#ifndef ALG3_H
#define ALG3_H

#include <vector>
#include <string>

// Используем ту же структуру Edge, что и во втором алгоритме
struct Edge3 {
    int to;
    int weight;

    Edge3(int t, int w) : to(t), weight(w) {}
};

class Algorithm3 {
private:
    int n; // количество вершин
    std::vector<std::vector<Edge3>> adjList; // список смежности (оптимизированная структура)
    int minCost;
    std::vector<int> bestPath;

    void permute(std::vector<int>& path, std::vector<bool>& visited, int pos, int currentCost);
    int getEdgeWeight(int from, int to);

public:
    Algorithm3();
    void readFromFile(const std::string& filename);
    void solve();
    void writeToFile(const std::string& filename);
};

#endif