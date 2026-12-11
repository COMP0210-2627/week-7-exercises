#include "SIMDFuncionality.h"
#include <iostream>
#include <vector> 
#include <chrono>
#include <numeric>

using std::vector;

typedef std::chrono::high_resolution_clock timingClock;

double t_seconds(std::chrono::time_point<timingClock> t1, std::chrono::time_point<timingClock> t2)
{
    return (t2 - t1).count() / 1e9;
}

float trivial_sum(const std::vector<float> &vals)
{
    float sum = 0;
    for(auto &x : vals)
    {
        sum = sum + x;
    }
    return sum;
}

float Kahan_sum(const std::vector<float> &vals)
{
    float sum = 0;
    float c = 0;
    float y, t;
    for (auto &x : vals)
    {
        y = x - c;
        t = sum + y;
        c = (t - sum) - y;
        sum = t;
    }

    return sum;
}

int main()
{
    long N = 160'000'000l;
    float val = 1e-6;
    float *xs = new (std::align_val_t(32)) float[N];
    vector<float> v(N);
    
    // initialise data
    for(size_t i = 0; i < N; i++)
    {
        v[i] = val;
        xs[i] = val;
    }

    std::cout << "Addresses = " << v.data() << " " << xs << std::endl;

    float triv = trivial_sum(v);

    auto tt1 = timingClock::now();
    float t = Kahan_sum(v);
    auto tt2 = timingClock::now();

    auto tk1 = timingClock::now();
    float k = Kahan_sum(v);
    auto tk2 = timingClock::now();

    printf("trivial sum = %f, Kahan sum = %f; expected 160.0\n", t, k);

    return 0;
}