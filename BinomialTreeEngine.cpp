#include "BinomialTreeEngine.h"
#include <vector>
#include <cmath>
#include <algorithm>

BinomialTreeEngine::BinomialTreeEngine(int steps_)
    : steps(steps_)
{
}

double BinomialTreeEngine::price(Option* option,
    double S0,
    double r,
    double sigma) const
{
    // Ensure the option is American
    AmericanOption* amOpt = dynamic_cast<AmericanOption*>(option);
    if (!amOpt) return 0.0;

    double T = amOpt->getT();
    double dt = T / steps;

    double u = std::exp(sigma * std::sqrt(dt));
    double d = 1.0 / u;
    double p = (std::exp(r * dt) - d) / (u - d);

    // Asset prices at maturity
    std::vector<double> assetPrices(steps + 1);
    for (int i = 0; i <= steps; ++i) {
        assetPrices[i] = S0 * std::pow(u, steps - i) * std::pow(d, i);
    }

    // Option values at maturity
    std::vector<double> optionValues(steps + 1);
    for (int i = 0; i <= steps; ++i) {
        optionValues[i] = amOpt->calculateSpotPayoff(assetPrices[i]);
    }

    // Backward induction
    for (int j = steps - 1; j >= 0; --j) {
        for (int i = 0; i <= j; ++i) {

            // Continuation value
            double continuation =
                std::exp(-r * dt) *
                (p * optionValues[i] + (1.0 - p) * optionValues[i + 1]);

            // Spot price at node
            double currentSpot =
                S0 * std::pow(u, j - i) * std::pow(d, i);

            // Intrinsic value
            double intrinsic =
                amOpt->calculateSpotPayoff(currentSpot);

            // American early exercise condition
            optionValues[i] = std::max(intrinsic, continuation);
        }
    }

    return optionValues[0];
}
