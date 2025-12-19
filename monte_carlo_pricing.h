#ifndef MONTE_CARLO_PRICING_H
#define MONTE_CARLO_PRICING_H

#include <vector>
#include <numeric>
#include "gbmpathgenerator.h"
#include "european_call_option.h"
#include <thread>



class MonteCarloPricing{
private:
    GBMPathGenerator& generator_;
    const EuropeanCallOption& option_;
    //const double T_;
    void run_simulations(double S0,long M_local,double& total_payoff,GBMPathGenerator local_generator);

public:
    MonteCarloPricing(GBMPathGenerator& gen,const EuropeanCallOption& opt);

    double price(double S0,long M);
    double parallel_price(double S0,long M);


};

#endif