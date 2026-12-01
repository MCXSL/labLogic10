#pragma once

#include <vector>

using Matrix = std::vector<std::vector<int>>;
using Distances = std::vector<long long>;

Matrix generateGraph(int n, bool weighted, bool directed);
void printMatrix(const Matrix& graph);
Distances BFSD(const Matrix& graph, int start, bool findShortest);
void printMetrics(const Matrix& graph);
