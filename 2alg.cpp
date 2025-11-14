#include "2alg.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <limits>
#include <set>

Algorithm2::Algorithm2() : n(0), minCost(std::numeric_limits<int>::max()) {}

void Algorithm2::readFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла: " << filename << std::endl;
        return;
    }

    file >> n;

    // Инициализация списка смежности
    adjList.resize(n);

    int u, v, weight;
    while (file >> u >> v >> weight) {
        adjList[u].push_back(Edge(v, weight));
        adjList[v].push_back(Edge(u, weight)); // граф неориентированный
    }

    file.close();
}

int Algorithm2::greedyTSP(int start, std::vector<int>& path) {
    std::set<int> visited;
    path.clear();
    path.push_back(start);
    visited.insert(start);

    int current = start;
    int totalCost = 0;

    while (visited.size() < n) {
        int nextVertex = -1;
        int minWeight = std::numeric_limits<int>::max();

        // Ищем ближайшую непосещенную вершину
        for (const Edge& edge : adjList[current]) {
            if (visited.find(edge.to) == visited.end() && edge.weight < minWeight) {
                minWeight = edge.weight;
                nextVertex = edge.to;
            }
        }

        if (nextVertex != -1) {
            path.push_back(nextVertex);
            visited.insert(nextVertex);
            totalCost += minWeight;
            current = nextVertex;
        }
    }

    // Добавляем стоимость возврата к начальной вершине
    for (const Edge& edge : adjList[current]) {
        if (edge.to == start) {
            totalCost += edge.weight;
            break;
        }
    }

    return totalCost;
}

int Algorithm2::findMinEdge(int& u, int& v) {
    int minWeight = std::numeric_limits<int>::max();

    for (int i = 0; i < n; i++) {
        for (const Edge& edge : adjList[i]) {
            if (edge.to > i && edge.weight < minWeight) { // edge.to > i чтобы не считать дважды
                minWeight = edge.weight;
                u = i;
                v = edge.to;
            }
        }
    }

    return minWeight;
}

void Algorithm2::solve() {
    // Находим ребро с минимальным весом
    int u, v;
    findMinEdge(u, v);

    // Пробуем начать с обеих вершин минимального ребра
    std::vector<int> path1, path2;
    int cost1 = greedyTSP(u, path1);
    int cost2 = greedyTSP(v, path2);

    // Выбираем лучший вариант
    if (cost1 < cost2) {
        minCost = cost1;
        bestPath = path1;
    }
    else {
        minCost = cost2;
        bestPath = path2;
    }
}

void Algorithm2::writeToFile(const std::string& filename) {
    std::ofstream file(filename, std::ios::app); // добавляем к существующему файлу
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла: " << filename << std::endl;
        return;
    }

    file << "\nАлгоритм 2: Жадный алгоритм\n";
    file << "Минимальная стоимость: " << minCost << "\n";
    file << "Путь: ";
    for (int i = 0; i < bestPath.size(); i++) {
        file << bestPath[i];
        if (i < bestPath.size() - 1) file << " -> ";
    }
    file << " -> " << bestPath[0] << "\n";

    file.close();
}