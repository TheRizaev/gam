#include "1alg.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <limits>

Algorithm1::Algorithm1() : n(0), minCost(std::numeric_limits<int>::max()) {}

void Algorithm1::readFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла: " << filename << std::endl;
        return;
    }

    file >> n;

    // Инициализация матрицы смежности
    adjMatrix.assign(n, std::vector<int>(n, 0));

    int u, v, weight;
    while (file >> u >> v >> weight) {
        adjMatrix[u][v] = weight;
        adjMatrix[v][u] = weight; // граф неориентированный
    }

    file.close();
}

void Algorithm1::permute(std::vector<int>& path, std::vector<bool>& visited, int pos, int currentCost) {
    if (pos == n) {
        // Добавляем стоимость возврата в начальную вершину
        int totalCost = currentCost + adjMatrix[path[n - 1]][path[0]];

        if (totalCost < minCost) {
            minCost = totalCost;
            bestPath = path;
        }
        return;
    }

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            visited[i] = true;
            path[pos] = i;

            int edgeCost = (pos == 0) ? 0 : adjMatrix[path[pos - 1]][i];
            permute(path, visited, pos + 1, currentCost + edgeCost);

            visited[i] = false;
        }
    }
}

void Algorithm1::solve() {
    std::vector<int> path(n);
    std::vector<bool> visited(n, false);

    // Начинаем с вершины 0
    path[0] = 0;
    visited[0] = true;

    permute(path, visited, 1, 0);
}

void Algorithm1::writeToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла: " << filename << std::endl;
        return;
    }

    file << "Алгоритм 1: Полный перебор\n";
    file << "Минимальная стоимость: " << minCost << "\n";
    file << "Путь: ";
    for (int i = 0; i < bestPath.size(); i++) {
        file << bestPath[i];
        if (i < bestPath.size() - 1) file << " -> ";
    }
    file << " -> " << bestPath[0] << "\n";

    file.close();
}