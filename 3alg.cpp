#include "3alg.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <limits>

Algorithm3::Algorithm3() : n(0), minCost(std::numeric_limits<int>::max()) {}

void Algorithm3::readFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла: " << filename << std::endl;
        return;
    }

    file >> n;

    // Инициализация списка смежности (оптимизация памяти!)
    adjList.resize(n);

    int u, v, weight;
    while (file >> u >> v >> weight) {
        adjList[u].push_back(Edge3(v, weight));
        adjList[v].push_back(Edge3(u, weight)); // граф неориентированный
    }

    file.close();
}

// Вспомогательная функция для получения веса ребра между двумя вершинами
int Algorithm3::getEdgeWeight(int from, int to) {
    // Ищем ребро в списке смежности
    for (const Edge3& edge : adjList[from]) {
        if (edge.to == to) {
            return edge.weight;
        }
    }
    // Если ребро не найдено (не должно происходить в полном графе)
    return std::numeric_limits<int>::max();
}

void Algorithm3::permute(std::vector<int>& path, std::vector<bool>& visited, int pos, int currentCost) {
    if (pos == n) {
        // Добавляем стоимость возврата в начальную вершину
        int returnCost = getEdgeWeight(path[n - 1], path[0]);
        int totalCost = currentCost + returnCost;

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

            int edgeCost = (pos == 0) ? 0 : getEdgeWeight(path[pos - 1], i);
            permute(path, visited, pos + 1, currentCost + edgeCost);

            visited[i] = false;
        }
    }
}

void Algorithm3::solve() {
    std::vector<int> path(n);
    std::vector<bool> visited(n, false);

    // Начинаем с вершины 0
    path[0] = 0;
    visited[0] = true;

    permute(path, visited, 1, 0);
}

void Algorithm3::writeToFile(const std::string& filename) {
    std::ofstream file(filename, std::ios::app); // добавляем к существующему файлу
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла: " << filename << std::endl;
        return;
    }

    file << "\nАлгоритм 3: Полный перебор (список смежности)\n";
    file << "Минимальная стоимость: " << minCost << "\n";
    file << "Путь: ";
    for (size_t i = 0; i < bestPath.size(); i++) {
        file << bestPath[i];
        if (i < bestPath.size() - 1) file << " -> ";
    }
    file << " -> " << bestPath[0] << "\n";

    file.close();
}