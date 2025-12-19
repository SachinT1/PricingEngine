#include "gbmpathgenerator.h"

const int FIXED_SEED = 12345;

GBMPathGenerator::GBMPathGenerator(double r, double sigma, double T, int N)
    : r_(r), sigma_(sigma), T_(T), N_(N),
      delta_t_(T / N),
      drift_term_((r - 0.5 * sigma * sigma) * delta_t_),
      vol_term_multiplier_(sigma * std::sqrt(delta_t_)),
      distribution_(0.0,1.0)
{
    generator_.seed(FIXED_SEED); 
}

std::vector<double> GBMPathGenerator::generatePath(double S0) {
    std::vector<double> price_path;
    price_path.reserve(N_ + 1); 
    price_path.push_back(S0); 
    double current_price = S0;
    //std::normal_distribution<> distribution_(0.0,1.0);
    

    for (int i = 0; i < N_; ++i) {
        double Z = distribution_(generator_);
        
        current_price *= std::exp(drift_term_ + vol_term_multiplier_ * Z);
        price_path.push_back(current_price); 
    }
    
    return price_path;
}
void GBMPathGenerator::reset_seed() {
    generator_.seed(FIXED_SEED);
}