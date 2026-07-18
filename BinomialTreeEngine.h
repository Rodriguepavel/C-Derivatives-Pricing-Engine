#ifndef BINOMIAL_TREE_ENGINE_H
#define BINOMIAL_TREE_ENGINE_H

#include "PricingEngine.h"// Idéal pour les options américaine
#include "AmericanOption.h"


class BinomialTreeEngine : public PricingEngine {
private:
    int steps;

public:
    explicit BinomialTreeEngine(int steps_ = 1000);

    double price(Option* option,
        double S0,
        double r,
        double sigma) const override;
};

#endif

