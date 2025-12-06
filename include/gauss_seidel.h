#pragma once

#include "include.h"
#include "matrix_utils.h"

std::tuple<Vector, int, int>
GaussSeidel(const Matrix &A, const Vector &b,
            const Vector &x0, const Vector &x_sol, const std::string &filename,
            int iterations = 10000,
            double eps = 1e-12);