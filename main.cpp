#include <iostream>
#include <chrono>
#include "1alg.h"
#include "2alg.h"
#include "3alg.h"
#include <clocale>

int main() {
    setlocale(LC_ALL, "Russian");
    // Алгоритм 1: Полный перебор (матрица смежности)
    std::cout << "Запуск алгоритма 1 (полный перебор - матрица)...\n";
    auto start1 = std::chrono::high_resolution_clock::now();

    Algorithm1 alg1;
    alg1.readFromFile("input.txt");
    alg1.solve();
    alg1.writeToFile("output.txt");

    auto end1 = std::chrono::high_resolution_clock::now();
    auto duration1 = std::chrono::duration_cast<std::chrono::milliseconds>(end1 - start1);
    std::cout << "Алгоритм 1 завершен за " << duration1.count() << " мс\n";

    // Алгоритм 2: Жадный алгоритм (список смежности)
    //std::cout << "Запуск алгоритма 2 (жадный - список)...\n";
    //auto start2 = std::chrono::high_resolution_clock::now();

    //Algorithm2 alg2;
    //alg2.readFromFile("input.txt");
    //alg2.solve();
    //alg2.writeToFile("output.txt");

    //auto end2 = std::chrono::high_resolution_clock::now();
    //auto duration2 = std::chrono::duration_cast<std::chrono::milliseconds>(end2 - start2);
    //std::cout << "Алгоритм 2 завершен за " << duration2.count() << " мс\n";

    // Алгоритм 3: Полный перебор (список смежности)
    std::cout << "Запуск алгоритма 3 (полный перебор - список)...\n";
    auto start3 = std::chrono::high_resolution_clock::now();

    Algorithm3 alg3;
    alg3.readFromFile("input.txt");
    alg3.solve();
    alg3.writeToFile("output.txt");

    auto end3 = std::chrono::high_resolution_clock::now();
    auto duration3 = std::chrono::duration_cast<std::chrono::milliseconds>(end3 - start3);
    std::cout << "Алгоритм 3 завершен за " << duration3.count() << " мс\n";

    std::cout << "\nРезультаты записаны в output.txt\n";

    return 0;
}