#include "../include/MPI.h"

#include <cmath>

std::tuple<Vector, int, int>
MPI(const Matrix &A, const Vector &b, const Vector &x0, const Vector &x_sol,
                const std::string &filename, int iterations, double eps)
{
    int n = A.size();

    if (b.size() != n)
        return std::make_tuple(Vector{}, -1, 0);

    std::ofstream fout(filename);

    Vector xk_ = x0;
    Vector xk = xk_;

    double tau = 1.0 / matrix_Norm_Infinity(A);

    Matrix B(n, Vector(n, 0));
    for (int i = 0; i < n; i++)
        B[i][i] = 1;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            B[i][j] -= tau * A[i][j];
        }
    }

    Vector g = b;
    for (int i = 0; i < n; i++)
        g[i] *= tau;

    for (int iteration = 1; iteration <= iterations; iteration++)
    {

        fout << iteration << ' ';

        xk = Matrix_dot_Vector(B, xk_);
        for (int i = 0; i < n; i++)
        {
            xk[i] += g[i];
        }

        double error = vector_euclid_Norm(Vector_sub_Vector(xk, x_sol));
        double residual = vector_euclid_Norm(Vector_sub_Vector(Matrix_dot_Vector(A, xk), b));

        fout << error << ' ';
        fout << residual << '\n';

        if (error > 1e15 || std::isnan(error))
            return std::make_tuple(xk, -2, iteration);

        if (vector_euclid_Norm(Vector_sub_Vector(xk, xk_)) < eps)
            return std::make_tuple(xk, 1, iteration);

        for (int i = 0; i < n; i++)
            xk_[i] = xk[i];
    }

    return std::make_tuple(xk, -2, iterations);
}