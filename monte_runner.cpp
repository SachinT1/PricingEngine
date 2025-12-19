#include <iostream>
#include <iomanip>
#include <chrono>
#include <functional>

#include "monte_carlo_pricing.h"
#include "european_call_option.h"
#include "gbmpathgenerator.h"

struct TimeResult{
    double price;
    long long duration_ms;
};

TimeResult benchmark(std::function<double(double, long)> pricing_func, double S0, long M) {
    auto start = std::chrono::high_resolution_clock::now();
    double price = pricing_func(S0, M);
    auto end = std::chrono::high_resolution_clock::now();
    
    // Calculate duration in milliseconds
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    return {price, duration.count()};
}

int main(){
    const double S0 = 100.0;       // Initial Stock Price
    const double K = 105.0;        // Option Strike Price
    const double R = 0.05;         // Risk-Free Rate
    const double SIGMA = 0.20;     // Volatility
    const double T = 1.0;          // Time to Expiry (in years)
    const int N_STEPS = 252;       // Steps per Path (Trading Days)
    const long N_SIMULATIONS = 100000; // Number of Monte Carlo Paths
    
    GBMPathGenerator generator(R,SIGMA,T,N_STEPS);
    EuropeanCallOption option(K);
    MonteCarloPricing pricer(generator,option);

    std::cout << std::fixed << std::setprecision(5);
    std::cout << "--- Monte Carlo Pricing Benchmark ---" << std::endl;
    std::cout << "Target Price (Analytic BS): $8.0064" << std::endl; // The verified true price
    std::cout << "Simulations (M): " << N_SIMULATIONS << std::endl;
    std::cout << "Threads Available: " << std::thread::hardware_concurrency() << std::endl;
    std::cout << "-------------------------------------" << std::endl;
    std::cout << "Running Sequential Price..." << std::endl;
    generator.reset_seed(); 

    TimeResult sequential_result = benchmark(
        [&pricer, S0, N_SIMULATIONS](double, long) { 
            return pricer.price(S0, N_SIMULATIONS); 
        }, 
        S0, N_SIMULATIONS);
    
    
    std::cout << "Sequential Price: $" << sequential_result.price<< " | Time: " << sequential_result.duration_ms << " ms" << std::endl;
    std::cout << "Running Parallel Price..." << std::endl;
    generator.reset_seed(); 

    TimeResult parallel_result = benchmark(
        [&pricer, S0, N_SIMULATIONS](double, long) { 
            return pricer.parallel_price(S0, N_SIMULATIONS); 
        }, 
        S0, N_SIMULATIONS);
    
    std::cout << "Parallel Price:   $" << parallel_result.price<< " | Time: " << parallel_result.duration_ms << " ms" << std::endl;

    if (sequential_result.duration_ms > 0 && parallel_result.duration_ms > 0) {
        double speedup = (double)sequential_result.duration_ms / parallel_result.duration_ms;
        std::cout << "-------------------------------------" << std::endl;
        std::cout << "Speedup Factor:   " << std::setprecision(2) << speedup << "x" << std::endl;
    }

    return 0;
    
}