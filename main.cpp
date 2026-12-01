#include "graph.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

int enter(int low, int high)
{
    int value;
    while (true)
    {
        if (cin >> value && value >= low && value <= high)
            return value;
        if (cin.eof())
            exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Введите целое число от " << low << " до " << high << ": ";
    }
}

void showGraph(int n, int start, bool weighted, bool directed)
{
    Matrix graph = generateGraph(n, weighted, directed);
    cout << '\n' << (directed ? "Ориентированный" : "Неориентированный")
         << (weighted ? " взвешенный граф\n" : " невзвешенный граф\n");
    cout << "Матрица смежности:\n";
    printMatrix(graph);

    cout << "Порядок обхода из вершины " << start + 1 << ":";
    Distances first = BFSD(graph, start, false);
    cout << "\nДлины первых найденных путей:";
    for (long long d : first)
        cout << ' ' << d;
    cout << "\nКратчайшие расстояния (-1 означает, что пути нет):";
    for (long long d : BFSD(graph, start, true))
        cout << ' ' << d;
    cout << '\n';
    printMetrics(graph);
}

int main(int argc, char* argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    bool weighted = true;
    bool directed = false;
    if (argc != 1)
    {
        if (argc != 3 || (string(argv[1]) != "weighted" && string(argv[1]) != "unweighted")
            || (string(argv[2]) != "directed" && string(argv[2]) != "undirected"))
        {
            cerr << "Запуск: lab10 [weighted|unweighted directed|undirected]\n";
            return 1;
        }
        weighted = string(argv[1]) == "weighted";
        directed = string(argv[2]) == "directed";
    }

    srand(static_cast<unsigned>(time(nullptr)));
    cout << "Введите количество вершин: ";
    int n = enter(1, numeric_limits<int>::max());
    cout << "Введите начальную вершину (от 1 до " << n << "): ";
    int start = enter(1, n) - 1;
    showGraph(n, start, weighted, directed);
    if (argc == 1)
        showGraph(n, start, true, true);
    return 0;
}
