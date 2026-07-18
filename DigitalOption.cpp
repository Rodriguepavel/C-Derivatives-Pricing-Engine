#include "DigitalOption.h"
#include "NormalGenerator.h"
#include <cmath>

DigitalOption::DigitalOption(double S, double K, double r,
    double sigma, double T, int type)
    : S(S), K(K), r(r), sigma(sigma), T(T), type(type) {}

double DigitalOption::price() const {
    NormalGenerator gen(0.0, 1.0);
    double d2 = (std::log(S / K) + (r - 0.5 * sigma * sigma) * T)
        / (sigma * std::sqrt(T));
    if (type == 1) {
        return std::exp(-r * T) * gen.cdf(d2);
    }
    else {
        return std::exp(-r * T) *(1 -  gen.cdf(d2));
    }
}
