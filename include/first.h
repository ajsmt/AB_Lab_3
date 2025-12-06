#pragma once

#include "include.h"
#include "matrix_io.h"
#include "mpi.h"
#include "gauss_seidel.h"

void Example(const std::string file)
{
    Matrix A;
    Vector b;

    switch (read_Matrix(A, "./examples/1/" + file + ".txt"))
    {
    case io_Code::FileNotFound:
        std::cout << "ERROR: File not found!";
        return;
    case io_Code::NoData:
        std::cout << "ERROR: No data!";
        return;
    case io_Code::NotEnoughData:
        std::cout << "ERROR: Not enough data!";
        return;
    default:
        break;
    };

    Vector x_sol = Vector(A.size(), 1);
    b = Matrix_dot_Vector(A, x_sol);
    Vector x0 = b;

    std::cout << file << ": \n";

    std::cout << "MPI: ";

    auto [y_mpi, solved_mpi, iterations_mpi] = MPI(A, b, x0, x_sol, "./examples/1/error_data_MPI_" + file + ".txt", 400);

    switch (solved_mpi)
    {
    case -2:
        std::cout << "not enought iterations\n";
        break;

    case -1:
        std::cout << "not correct input\n";
        break;

    case 1:
        std::cout << "solved in " << iterations_mpi << " iterations\n";
        break;

    default:
        break;
    }

    std::cout << "solution:\n";
    write_Vector(y_mpi, std::cout);

    write_Vector(y_mpi, "./examples/1/" + file + "_solution_MPI.txt");

    std::cout << "\n\n--------------------------\n\n";
    std::cout << "Gauss-Seidel: ";


    auto [y, solved, iterations] = GaussSeidel(A, b, x0, x_sol, "./examples/1/error_data_GS_" + file + ".txt", 400);

    switch (solved)
    {
    case -2:
        std::cout << "not enought iterations\n";
        break;

    case -1:
        std::cout << "not correct input\n";
        break;

    case 1:
        std::cout << "solved in " << iterations << " iterations\n";
        break;

    default:
        break;
    }

    std::cout << "solution:\n";
    write_Vector(y, std::cout);

    write_Vector(y, "./examples/1/" + file + "_solution_GS.txt");
}

void First_task()
{
    std::cout << "first task: \n";
    Example("A");
    std::cout << '\n';
}