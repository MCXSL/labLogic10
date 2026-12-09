#include "graph.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

bool positiveNumber(const string& text, int& value)
{
    istringstream input(text);
    int number;
    char extra;
    if (!(input >> number) || number < 1 || input >> extra)
        return false;
    value = number;
    return true;
}

int enter(const string& prompt, int maximum = 0)
{
    string line;
    int value;
    while (true) {
        cout << prompt;
        if (!getline(cin, line))
            exit(0);
        if (positiveNumber(line, value) && (maximum == 0 || value <= maximum))
            return value;
        cout << "Недопустимое значение. Повторите ввод.\n";
    }
}

struct Options {
    bool weighted = true;
    bool directed = false;
    int vertices = 5;
    int start = 1;
};

bool readOptions(int argc, char* argv[], Options& options)
{
    bool gotVertices = false, gotStart = false;
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "weighted" || arg == "unweighted")
            options.weighted = arg == "weighted";
        else if (arg == "directed" || arg == "undirected")
            options.directed = arg == "directed";
        else if (arg == "--vertices" || arg == "--start") {
            bool isSize = arg == "--vertices";
            bool& supplied = isSize ? gotVertices : gotStart;
            if (supplied || ++i == argc ||
                !positiveNumber(argv[i], isSize ? options.vertices : options.start))
                return false;
            supplied = true;
        } else if (!gotVertices && positiveNumber(arg, options.vertices))
            gotVertices = true;
        else if (!gotStart && positiveNumber(arg, options.start))
            gotStart = true;
        else
            return false;
    }
    return options.start <= options.vertices;
}

int main(int argc, char* argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    Options options;
    bool interactive = argc == 1;
    if (interactive) {
        options.weighted = enter("Вес графа (1 - взвешенный, 2 - невзвешенный): ", 2) == 1;
        options.directed = enter("Ориентация (1 - неориентированный, 2 - ориентированный): ", 2) == 2;
        options.vertices = enter("Количество вершин: ");
    } else if (!readOptions(argc, argv, options)) {
        cerr << "Запуск: lab10 [weighted|unweighted] [directed|undirected] [N] [S]\n"
                "Числа можно указать отдельно: --vertices N и --start S.\n"
                "По умолчанию: weighted undirected 5 1. Требуется 1 <= S <= N.\n";
        return 1;
    }

    srand(static_cast<unsigned>(time(nullptr)));
    Matrix graph = generateGraph(options.vertices, options.weighted, options.directed);
    cout << (options.directed ? "Ориентированный" : "Неориентированный")
         << (options.weighted ? " взвешенный граф\n" : " невзвешенный граф\n");
    cout << "Матрица смежности:\n";
    printMatrix(graph);
    if (interactive)
        options.start = enter("Начальная вершина (1.." + to_string(options.vertices) + "): ", options.vertices);

    int start = options.start - 1;
    cout << "Порядок обхода из вершины " << options.start << ":";
    Distances first = BFSD(graph, start, false);
    cout << "\nДлины первых найденных путей:";
    for (long long d : first) cout << ' ' << d;
    cout << "\nКратчайшие расстояния из вершины " << options.start << ":";
    for (long long d : BFSD(graph, start, true)) cout << ' ' << d;
    cout << '\n';
    printMetrics(graph);
    return 0;
}
