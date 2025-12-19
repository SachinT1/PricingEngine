#ifndef GBM_PATH_GENERATOR_H
#define GBM_PATH_GENERATOR_H

#include <vector>
#include <random>



class GBMPathGenerator {
private:
    
    const double r_;
    const double sigma_;
    const double T_;
    const int N_;

    
    const double delta_t_;
    const double drift_term_;
    const double vol_term_multiplier_;

    std::mt19937 generator_;
    std::normal_distribution<> distribution_;

public:
    GBMPathGenerator(double r, double sigma, double T, int N);

    std::vector<double> generatePath(double S0);
    double get_drift_term() const { return drift_term_; }
    double get_delta_t() const { return delta_t_; }
    double get_r() const { return r_; }
    double get_T() const {return T_;}
    void reset_seed();
    std::mt19937& get_generator() { return generator_; } 
    
};

#endif 