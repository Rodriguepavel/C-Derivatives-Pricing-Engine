#include "AsianGeometricOption.h"
#include "NormalGenerator.h"
#include <cmath>

AsianGeometricOption::AsianGeometricOption(double _S, double _K, double _r,
    double _sigma, double _T, int _type) // 1-> call et 2-> Put
    : S(_S), K(_K), r(_r), sigma(_sigma), T(_T),  type(_type){}

double AsianGeometricOption::price() const {
    NormalGenerator gen(0.0, 1.0);
    double sigma_hat = sigma / std::sqrt(3.0);
    double mu_hat = 0.5 * (r - 0.5 * sigma * sigma + sigma_hat * sigma_hat);

    double d1 = (std::log(S / K) + (mu_hat + 0.5 * sigma_hat * sigma_hat) * T)
        / (sigma_hat * std::sqrt(T));
    double d2 = d1 - sigma_hat * std::sqrt(T);
    if (type == 1) {
        return std::exp(-r * T) *
            (S * std::exp(mu_hat * T) * gen.cdf(d1)
                - K * gen.cdf(d2));
    }
    else {
        return - std::exp(-r * T) *
            (S * std::exp(mu_hat * T) * gen.cdf(-d1)
                - K * gen.cdf(-d2));
    }
    
}
