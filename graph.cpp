#include "graph.h"
#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <queue>

using namespace std;

Matrix generateGraph(int n, bool weighted, bool directed)
{
    Matrix graph(n, Distances(n, 0));
    for (int i = 0; i < n; ++i) {
        for (int j = directed ? 0 : i + 1; j < n; ++j) {
            if (i == j || rand() % 2 == 0)
                continue;
            graph[i][j] = weighted ? 1 + rand() % 9 : 1;
            if (!directed)
                graph[j][i] = graph[i][j];
        }
    }
    return graph;
}

void printMatrix(const Matrix& matrix)
{
    cout << "    ";
    for (size_t j = 0; j < matrix.size(); ++j)
        cout << ' ' << setw(4) << j + 1;
    cout << '\n';
    for (size_t i = 0; i < matrix.size(); ++i) {
        cout << setw(3) << i + 1 << ':';
        for (long long value : matrix[i])
            cout << ' ' << setw(4) << value;
        cout << '\n';
    }
}

Distances BFSD(const Matrix& graph, int start, bool findShortest)
{
    Distances dist(graph.size(), -1);
    queue<int> q;
    q.push(start);
    dist[start] = 0;
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        if (!findShortest)
            cout << ' ' << v + 1;
        for (int i = 0; i < static_cast<int>(graph.size()); ++i) {
            if (graph[v][i] == 0)
                continue;
            long long candidate = dist[v] + graph[v][i];
            if (dist[i] == -1 || (findShortest && candidate < dist[i])) {
                dist[i] = candidate;
                q.push(i);
            }
        }
    }
    return dist;
}

void printMetrics(const Matrix& graph)
{
    Matrix dist;
    Distances eccentricity;
    for (int v = 0; v < static_cast<int>(graph.size()); ++v) {
        dist.push_back(BFSD(graph, v, true));
        const auto& row = dist.back();
        bool unreachable = find(row.begin(), row.end(), -1) != row.end();
        eccentricity.push_back(unreachable ? -1 : *max_element(row.begin(), row.end()));
    }
    cout << "Матрица расстояний (-1 = нет пути):\n";
    printMatrix(dist);
    cout << "Эксцентриситеты по номерам вершин (-1 = бесконечность):";
    for (long long e : eccentricity)
        cout << ' ' << e;
    cout << '\n';

    // Если один эксцентриситет бесконечен, минимум равен второму.
    // Два бесконечных значения сохраняют обозначение -1.
    Matrix ecc = dist;
    for (size_t i = 0; i < dist.size(); ++i) {
        for (size_t j = 0; j < dist.size(); ++j) {
            long long a = eccentricity[i], b = eccentricity[j];
            long long limit = (a == -1 || b == -1) ? max(a, b) : min(a, b);
            if (dist[i][j] != limit)
                ecc[i][j] = 0;
        }
    }
    cout << "Матрица эксцентриситета (-1 = бесконечность):\n";
    printMatrix(ecc);
    if (find(eccentricity.begin(), eccentricity.end(), -1) != eccentricity.end()) {
        cout << "Есть недостижимая пара. Радиус, диаметр, центр и периферия "
                "для всего графа по условию не определяются.\n";
        return;
    }
    long long radius = *min_element(eccentricity.begin(), eccentricity.end());
    long long diameter = *max_element(eccentricity.begin(), eccentricity.end());
    cout << "Радиус: " << radius << "\nДиаметр: " << diameter;
    cout << "\nЦентральные вершины:";
    for (size_t i = 0; i < eccentricity.size(); ++i)
        if (eccentricity[i] == radius) cout << ' ' << i + 1;
    cout << "\nПериферийные вершины:";
    for (size_t i = 0; i < eccentricity.size(); ++i)
        if (eccentricity[i] == diameter) cout << ' ' << i + 1;
    cout << '\n';
}
