#include "MonteCarlo.h"
#include "cmath"
#include <algorithm>

MonteCarloPricer::MonteCarloPricer(double expiry,
    double spot,
    double strike,
    double vol,
    double rate,
    unsigned long numberOfPaths)
    : Expiry(expiry),
    Spot(spot),
    Strike(strike),
    Vol(vol),
    r(rate),
    NumberOfPaths(numberOfPaths)
{
}

double MonteCarloPricer::price(Payoff& payoff) const
{
    double variance = Vol * Vol * Expiry;
    double rootVariance = std::sqrt(variance);
    double itoCorrection = -0.5 * variance;
    double movedSpot = Spot * std::exp(r * Expiry + itoCorrection);

    double runningSum = 0.0;
    NormalGenerator gen(0.0, 1.0);

    for (unsigned long i = 0; i < NumberOfPaths; ++i)
    {
        //double gaussian = gen.sample();
        double thisSpot = movedSpot * std::exp(rootVariance * gen.sample());
        runningSum += payoff(thisSpot, Strike);
    }

    double mean = runningSum / NumberOfPaths;
    return mean * std::exp(-r * Expiry);
}
