#ifndef ASIAN_GEOMETRIC_OPTION_H
#define ASIAN_GEOMETRIC_OPTION_H

#include "Option.h"

class AsianGeometricOption : public Option {
public:
    AsianGeometricOption(double S, double K, double r,
        double sigma, double T, int type);
    double price() const;
   // double price() const override;
    ~AsianGeometricOption() {}
private:
    double S, K, r, sigma, T;
    int type; // 1-> call et 2-> Put
};

#endif

