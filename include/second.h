#pragma once

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <tuple>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <iomanip>

struct DiagMatrix
{
    int n;
    std::vector<double> diag;
    std::vector<double> anti_diag;
    DiagMatrix(int size) : n(size), diag(size, 0.0), anti_diag(size, 0.0) {}
};

void WriteWolfram(const DiagMatrix &M, std::ofstream &fout, bool flag = 1)
{
    fout << "{";
    fout << std::fixed << std::setprecision(6);

    for (int i = 0; i < M.n; ++i)
    {
        fout << "{";
        for (int j = 0; j < M.n; ++j)
        {
            double ij = 0;
            int l = M.n - 1 - i;

            if (flag)
            {
                if (i == j)
                    ij = 4;
                else if (j == l)
                    ij = -3;
                if (i == l && i == j)
                    ij = 4;
            }
            else
            {
                if (j == i)
                    ij = M.diag[i];
                else if (j == l)
                    ij = M.anti_diag[i];
            }

            fout << ij;
            if (j < M.n - 1)
                fout << ", ";
        }
        fout << "}";
        if (i < M.n - 1)
            fout << ",";
        fout << "\n";
    }
    fout << "}";
}

double ResidualNorm(const DiagMatrix &X)
{
    double sum = 0;
    int n = X.n;
    for (int i = 0; i < n; ++i)
    {
        int j = n - 1 - i;
        double ii;
        if (i == j)
            ii = X.diag[i] * 4;
        else
            ii = X.diag[i] * 4 + X.anti_diag[i] * (-3);
        sum += (ii - 1) * (ii - 1);
        if (i != j)
        {
            double temp = X.diag[i] * (-3) + X.anti_diag[i] * 4;
            sum += temp * temp;
        }
    }
    return std::sqrt(sum);
}

void Solve_Jacobi(int n)
{
    std::string path_A = "./examples/2/n_" + std::to_string(n) + "_A.txt";
    std::string path_Inv = "./examples/2/n_" + std::to_string(n) + "_invA.txt";
    std::string path_Data = "./examples/2/n_" + std::to_string(n) + "_data.txt";

    std::ofstream foutA(path_A);
    std::ofstream foutData(path_Data);

    if (foutA.is_open())
    {
        WriteWolfram(DiagMatrix(n), foutA);
        foutA.close();
    }

    DiagMatrix X(n);

    DiagMatrix X_new(n);

    double eps = 1e-12;
    double resid = 1;
    int iter = 0;

    while (iter < 2000)
    {
        iter++;
        for (int i = 0; i < n; ++i)
        {
            int l = n - 1 - i;
            if (i == l)
            {
                X_new.diag[i] = 0.25;
                X_new.anti_diag[i] = 0;
            }
            else
            {
                X_new.diag[i] = (1.0 + 3.0 * X.anti_diag[l]) / 4.0;
                X_new.anti_diag[i] = (3.0 * X.diag[l]) / 4.0;
            }
        }
        X = X_new;
        resid = ResidualNorm(X);

        foutData << iter << " " << std::setprecision(12) << resid << "\n";

        if (resid < eps)
            break;
    }

    std::ofstream foutInv(path_Inv);
    if (foutInv.is_open())
    {
        foutInv << "Итераций: " << iter << '\n';
        foutInv << "Норма невязки: " << std::setprecision(12) << resid << "\n\n";
        WriteWolfram(X, foutInv, false);
        foutInv.close();
    }
}

void Second_task()
{
    std::cout << "second task: \n";
    Solve_Jacobi(5);
    Solve_Jacobi(10);
    Solve_Jacobi(50);
}