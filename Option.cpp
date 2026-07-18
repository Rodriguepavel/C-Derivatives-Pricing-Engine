#include "Option.h"
#include <vector>


Option::Option(double T_,
    double K_,
    Payoff* payoff_,
    OptionType type_)
    : T(T_), K(K_), payoff(payoff_), type(type_)
{
}

Option::~Option()
{
}

double Option::getT() const
{
    return T;
}

double Option::getK() const
{
    return K;
}

OptionType Option::getOptionType() const
{
    return type;
}

Payoff* Option::getPayoff() const
{
    return payoff;
}

void Option::setK(double k)
{
    K = k;
}
