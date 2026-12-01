#include "graph.h"
#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <queue>

using namespace std;

Matrix generateGraph(int n, bool weighted, bool directed)
{
    Matrix graph(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++)
    {
        int first = directed ? 0 : i + 1;
        for (int j = first; j < n; j++)
        {
            if (i == j || rand() % 2 == 0)
                continue;

            graph[i][j] = weighted ? 1 + rand() % 9 : 1;
            if (!directed)
                graph[j][i] = graph[i][j];
        }
    }
    return graph;
}

void printMatrix(const Matrix& graph)
{
    int n = static_cast<int>(graph.size());
    cout << "    ";
    for (int j = 0; j < n; j++)
        cout << setw(4) << j + 1;
    cout << '\n';
    for (int i = 0; i < n; i++)
    {
        cout << setw(3) << i + 1 << ":";
        for (int weight : graph[i])
            cout << setw(4) << weight;
        cout << '\n';
    }
}

Distances BFSD(const Matrix& graph, int start, bool findShortest)
{
    int n = static_cast<int>(graph.size());
    Distances dist(n, -1);
    queue<int> q;
    q.push(start);
    dist[start] = 0;

    while (!q.empty())
    {
        int v = q.front();
        q.pop();
        if (!findShortest)
            cout << ' ' << v + 1;
        for (int i = 0; i < n; i++)
        {
            if (graph[v][i] == 0)
                continue;

            long long candidate = dist[v] + graph[v][i];
            // По методичке вершина попадает в очередь только при первом посещении.
            // Для кратчайших путей повторяем обработку при уменьшении расстояния.
            if (dist[i] == -1 || (findShortest && candidate < dist[i]))
            {
                dist[i] = candidate;
                q.push(i);
            }
        }
    }
    return dist;
}

void printMetrics(const Matrix& graph)
{
    int n = static_cast<int>(graph.size());
    Distances eccentricity(n);
    for (int v = 0; v < n; v++)
    {
        Distances dist = BFSD(graph, v, true);
        if (find(dist.begin(), dist.end(), -1) != dist.end())
        {
            cout << "Есть недостижимая пара вершин. Радиус, диаметр, центр и периферия "
                    "для всего графа по условию не определяются.\n";
            return;
        }
        eccentricity[v] = *max_element(dist.begin(), dist.end());
    }

    long long radius = *min_element(eccentricity.begin(), eccentricity.end());
    long long diameter = *max_element(eccentricity.begin(), eccentricity.end());
    cout << "Радиус: " << radius << "\nДиаметр: " << diameter;
    cout << "\nЦентральные вершины:";
    for (int v = 0; v < n; v++)
        if (eccentricity[v] == radius)
            cout << ' ' << v + 1;
    cout << "\nПериферийные вершины:";
    for (int v = 0; v < n; v++)
        if (eccentricity[v] == diameter)
            cout << ' ' << v + 1;
    cout << '\n';
}
