#include <iostream>
#include <vector>
#include <cmath>
#include "gbmpathgenerator.h"

void run_constant_test() {
    const double R = 0.05;
    const double SIGMA = 0.20;
    const double T = 1.0;
    const int N = 10;
    const double TOLERANCE = 1e-6; 

    GBMPathGenerator generator(R, SIGMA, T, N);

    double expected_delta_t = T / N;
    double expected_drift = (R - 0.5 * SIGMA * SIGMA) * expected_delta_t;


    if (std::abs(generator.get_delta_t() - expected_delta_t) < TOLERANCE &&
        std::abs(generator.get_drift_term() - expected_drift) < TOLERANCE) {
        
        std::cout << "CONSTANTS TEST PASSED: Calculations are correct." << std::endl;
    } else {
        std::cout << "CONSTANTS TEST FAILED!" << std::endl;
        
    }
}


void run_reproducibility_test() {
    const double S0 = 100.0;
    GBMPathGenerator generator(0.05, 0.20, 1.0, 10); 

    
    std::vector<double> path1 = generator.generatePath(S0);
    generator.reset_seed();

    std::vector<double> path2 = generator.generatePath(S0);

    
    if (path1.back() == path2.back()) {
        std::cout << "REPRODUCIBILITY TEST PASSED: Fixed seed works." << std::endl;
    } else {
        std::cout << "REPRODUCIBILITY TEST FAILED: Paths should be identical with fixed seed." << std::endl;
        std::cout << "Path 1 Final: " << path1.back() << ", Path 2 Final: " << path2.back() << std::endl;
    }
}

int main() {
    std::cout << "--- Starting GBM Path Generator Tests ---" << std::endl;
    run_constant_test();
    run_reproducibility_test();
    std::cout << "--- Tests Complete ---" << std::endl;

    return 0;
}