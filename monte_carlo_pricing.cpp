#include "monte_carlo_pricing.h"
#include <cmath>

MonteCarloPricing::MonteCarloPricing(GBMPathGenerator& gen, const EuropeanCallOption& opt)
    : generator_(gen), option_(opt) {}


double MonteCarloPricing::price(double S0, long M) {
    double total_payoff = 0.0;
    for (long i = 0; i < M; ++i) {
        
        std::vector<double> path = generator_.generatePath(S0);
        double final_price = path.back(); 
        double payoff = option_.calculatePayoff(final_price);
        total_payoff += payoff;
        //generator_.reset_seed();
    }
    double average_payoff = total_payoff / M;
    double T_ = generator_.get_T();
    const double r = generator_.get_r(); 
    double discount_factor = std::exp(-r * T_);

    return average_payoff * discount_factor;
}

void MonteCarloPricing::run_simulations(double S0,long M_local,double& total_payoff,GBMPathGenerator local_generator){

    for(int i=0;i<M_local;++i){
        std::vector<double>path = local_generator.generatePath(S0);
        total_payoff+=option_.calculatePayoff(path.back());
    }
    return;
}

double MonteCarloPricing::parallel_price(double S0,long M){
    unsigned int num_threads = std::thread::hardware_concurrency();
    if(num_threads==0){
        num_threads=1;
    }
    if(M<num_threads){
        num_threads=M;
    }
    long M_local = M/num_threads;
    long M_remainder = M%num_threads;
    std::vector<std::thread> workers;
    std::vector<double>local_results(num_threads,0.0);
    std::mt19937::result_type seed_value;
    try{
        std::random_device rd;
        seed_value = rd();
    }
    catch(const std::exception& e){
        seed_value=12345;

    }
    for(unsigned int i=0;i<num_threads;++i){
        GBMPathGenerator local_gen = generator_;
        local_gen.get_generator().seed(seed_value+i);
        long sim_to_run = M_local;
        if(i==num_threads-1){
            sim_to_run+=M_remainder;
        }
        workers.emplace_back(&MonteCarloPricing::run_simulations,this,S0,sim_to_run,std::ref(local_results[i]),std::move(local_gen));
    }
    for(auto& worker: workers){
        if(worker.joinable()){
            worker.join();
        }
    }
    double total_payoff = 0.0;
    for (double local_sum : local_results) {
        total_payoff += local_sum;
    }

    double average_payoff = total_payoff / M;
    double r = generator_.get_r();
    double T = generator_.get_T();
    
    double discount_factor = std::exp(-r * T);

    return average_payoff * discount_factor;
}