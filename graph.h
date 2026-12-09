#pragma once
#include <vector>

using Distances = std::vector<long long>;
using Matrix = std::vector<Distances>;

Matrix generateGraph(int n, bool weighted, bool directed);
void printMatrix(const Matrix& matrix);
Distances BFSD(const Matrix& graph, int start, bool findShortest);
void printMetrics(const Matrix& graph);
