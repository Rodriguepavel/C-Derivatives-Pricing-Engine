#ifndef AMERICAN_OPTION_H
#define AMERICAN_OPTION_H

#include "Option.h"

class AmericanOption : public Option {
public:
    AmericanOption() = default;
    AmericanOption(double T_,
        double K_,
        Payoff* payoff_);

    // Payoff evaluated at a given spot (used in trees/grids)
    double calculateSpotPayoff(double currentSpot);
    ~AmericanOption() {}
};

#endif
