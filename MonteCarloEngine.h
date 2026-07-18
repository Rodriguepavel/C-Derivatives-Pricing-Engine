#ifndef MONTE_CARLO_ENGINE_H
#define MONTE_CARLO_ENGINE_H
#include "NormalGenerator.h"
#include "PricingEngine.h"
#include "AsianOption.h"


class MonteCarloEngine : public PricingEngine {
private:
    int numSims;
    int numSteps;

public:
    MonteCarloEngine(int sims = 10000, int steps = 252);

 double price(Option* option,
        double S0,
        double r,
        double sigma) const override;
};

#endif

