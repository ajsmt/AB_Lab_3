#include "../include/gauss_seidel.h"

#include <cmath>

std::tuple<Vector, int, int>
GaussSeidel(const Matrix &A, const Vector &b, const Vector &x0, const Vector &x_sol, const std::string &filename, int iterations, double eps)
{
    int n = A.size();

    if (b.size() != n)
        return std::make_tuple(Vector{}, -1, 0);

    std::ofstream fout(filename);

    Vector xk = x0;
    Vector xk_ = xk;
    for (int iteration = 1; iteration <= iterations; iteration++)
    {

        fout << iteration << ' ';

        for (int i = 0; i < n; i++)
        {
            double sum = 0;
            for (int j = 0; j < n; j++)
                if (i != j)
                    sum += A[i][j] * xk[j];
            xk[i] = (b[i] - sum) / A[i][i];
        }

        fout << vector_euclid_Norm(Vector_sub_Vector(xk, x_sol)) << ' ';
        fout << vector_euclid_Norm(Vector_sub_Vector(Matrix_dot_Vector(A, xk), b)) << '\n';

        if (vector_euclid_Norm(Vector_sub_Vector(xk, xk_)) < eps)
            return std::make_tuple(xk, 1, iteration);

        for (int i = 0; i < n; i++)
            xk_[i] = xk[i];
    }

    return std::make_tuple(xk, -2, iterations);
}