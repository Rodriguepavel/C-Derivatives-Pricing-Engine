#include "AmericanOption.h"

AmericanOption::AmericanOption(double T_,
    double K_,
    Payoff* payoff_)
    : Option(T_, K_, payoff_, AMERICAN)
{
}

double AmericanOption::calculateSpotPayoff(double currentSpot)
{
    return (*payoff)(currentSpot, K);
}
