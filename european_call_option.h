#ifndef EUROPEAN_CALL_OPTION_H
#define EUROPEAN_CALL_OPTION_H

#include <cmath>
#include <algorithm>

class EuropeanCallOption{

private:
    const double strike_;

public:
    EuropeanCallOption(double k): strike_(k){}

    double calculatePayoff(double final_price) const{
        return std::max(final_price-strike_,0.0);
    }
    

};



#endif