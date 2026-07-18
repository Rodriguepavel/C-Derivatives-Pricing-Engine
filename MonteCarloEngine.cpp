#include "MonteCarloEngine.h"


#include <vector>
#include <cmath>
#include <random>

MonteCarloEngine::MonteCarloEngine(int sims, int steps)
    : numSims(sims), numSteps(steps)
{
}

double MonteCarloEngine::price(Option* option,
    double S0,
    double r,
    double sigma) const
{
    AsianOption* asianOpt = dynamic_cast<AsianOption*>(option);
    if (!asianOpt) return 0.0;

    double T = asianOpt->getT();
    double dt = T / numSteps;

    double drift = (r - 0.5 * sigma * sigma) * dt;
    double vol = sigma * std::sqrt(dt);

    NormalGenerator gen(0.0, 1.0);
    
    double totalPayoff = 0.0;

    for (int i = 0; i < numSims; ++i) {
        std::vector<double> path;
        path.reserve(numSteps);

        double currentPrice = S0;

        for (int j = 0; j < numSteps; ++j) {
            double Z = gen.sample();
            currentPrice *= std::exp(drift + vol * Z);
            path.push_back(currentPrice);
        }

        totalPayoff += asianOpt->calculatePathPayoff(path);
    }

    return (totalPayoff / numSims) * std::exp(-r * T);
}
