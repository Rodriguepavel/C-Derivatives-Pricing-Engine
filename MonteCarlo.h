#ifndef MONTECARLOPRICER_H
#define MONTECARLOPRICER_H
#include "NormalGenerator.h"
#include "Payoff.h"
/*
Contrairement à la classe MonteCarloEngine qui ne traite que les options américaines,
la classe MonteCarlo permet d'évaluer les 
des options Path independant


*/
class MonteCarloPricer
{
public:
    MonteCarloPricer(double expiry,
        double spot,
        double strike,
        double vol,
        double rate,
        unsigned long numberOfPaths);

    double price(Payoff& payoff) const;

private:
    double Expiry;
    double Spot;
    double Strike;
    double Vol;
    double r;
    unsigned long NumberOfPaths;
};

#endif // MONTECARLOPRICER_H
