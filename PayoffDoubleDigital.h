#ifndef PAYOFFDOUBLEDIGITAL_H
#define PAYOFFDOUBLEDIGITAL_H
#include "Payoff.h"


class PayoffDoubleDigital : public Payoff {
public:

    PayoffDoubleDigital() = default;

    PayoffDoubleDigital(double upperK);

    double operator()(double Spot, double lowerK) const override;
    ~PayoffDoubleDigital() {}

private:
    double upperStrike;

};

#endif