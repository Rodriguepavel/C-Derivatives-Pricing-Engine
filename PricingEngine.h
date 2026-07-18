#ifndef     PricingEngine_h
#define     PricingEngine_h
#include "Option.h"

class PricingEngine {
public:
    virtual double price(Option* option, double S0, double r, double sigma) const = 0;
    virtual ~PricingEngine() {}
};

#endif 

