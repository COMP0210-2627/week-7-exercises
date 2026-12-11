#include "matrix_maths.h"
#include "matrix_utils.h"
#include <random>
#include <vector>
#include <iostream>
#include <chrono>
#include <functional>

using std::vector;
typedef std::chrono::high_resolution_clock myClock;

double t_seconds(std::chrono::time_point<myClock> t1, std::chrono::time_point<myClock> t2)
{
    return (t2 - t1).count() / 1e9;
}

int main(int argc, char** argv)
{
    // Setting up random numbers; calling genRand() will generate a random double.
    std::mt19937_64 rng;
    std::uniform_real_distribution<double> dist(0,1);
    auto genRand = std::bind(dist, rng);

    int N = std::stoi(argv[1]); 
    // flat structure
    //std::vector<double> matrixA = generate_random_square_matrix_flat<double>(N, genRand);   
    //std::vector<double> matrixB = generate_random_square_matrix_flat<double>(N, genRand);
    //std::vector<double> matrixC = generate_zeroed_square_matrix_flat<double>(N);
    
    // 2d structure
    std::vector<vector<double>> matrixA = generate_random_square_matrix<double>(N, genRand);   
    std::vector<vector<double>> matrixB = generate_random_square_matrix<double>(N, genRand);
    std::vector<vector<double>> matrixC = generate_zeroed_square_matrix<double>(N);


    auto rowRow_start = myClock::now();
    //rowMajor_by_rowMajor_flat(matrixA, matrixB, matrixC, N);
    rowMajor_by_rowMajor(matrixA, matrixB, matrixC, N);
    auto rowRow_end = myClock::now();

    auto rowCol_start = myClock::now();
    //rowMajor_by_colMajor_flat(matrixA, matrixB, matrixC, N);
    rowMajor_by_colMajor(matrixA, matrixB, matrixC, N);
    auto rowCol_end = myClock::now();

    printf("N = %d, Row major by Row major time = %fs, Row major by Column Major time = %fs\n", 
            N, 
            t_seconds(rowRow_start, rowRow_end), 
            t_seconds(rowCol_start, rowCol_end));

    return 0;
}