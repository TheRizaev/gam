#ifndef ALG1_H
#define ALG1_H

#include <vector>
#include <string>

class Algorithm1 {
private:
    int n; // количество вершин
    std::vector<std::vector<int>> adjMatrix; // матрица смежности
    int minCost;
    std::vector<int> bestPath;

    void permute(std::vector<int>& path, std::vector<bool>& visited, int pos, int currentCost);

public:
    Algorithm1();
    void readFromFile(const std::string& filename);
    void solve();
    void writeToFile(const std::string& filename);
};

#endif