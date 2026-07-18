// --- File: AsianOption.h ---
#ifndef ASIAN_OPTION_H
#define ASIAN_OPTION_H

#include "Option.h"

#include <vector>

class AsianOption : public Option {
public:
    AsianOption() = default;
    AsianOption(double T_,
        double K_,
        Payoff* payoff_);

    // Payoff depends on the entire price path
    double calculatePathPayoff(const std::vector<double>& prices);
     ~AsianOption() {}
};

#endif
