#include "EuropeanOption.h"
#include "NormalGenerator.h"
#include "ControleVar.h"
#include <cmath>

EuropeanOption::EuropeanOption(double S, double K, double r,
    double sigma, double T, int type, double delta_t, double cash)
    : S(S), K(K), r(r), sigma(sigma), T(T), type(type), delta_t(0.0), cash(0.0) {}

double EuropeanOption::price() const {
    double d1 = (std::log(S / K) + (r + 0.5 * sigma * sigma) * T) / (sigma * std::sqrt(T));
    double d2 = d1 - sigma * std::sqrt(T);
    NormalGenerator gen(0.0, 1.0);
    if (type == 1) {
        return roundN(S * gen.cdf(d1) - K * std::exp(-r * T) * gen.cdf(d2), 4);
    }
    else {
        return roundN(K * std::exp(-r * T) * gen.cdf(-d2) - S * gen.cdf(-d1), 4);
    }
}

// Delta using Black-Scholes formula
double EuropeanOption::delta(double St, double t) const {
    NormalGenerator gen(0.0, 1.0);
    if (type == 1) {
        if (t >= T) return (St > K) ? 1.0 : 0.0;

        double tau = T - t;

        double d1 = (log(St / K) + (r - + 0.5 * sigma * sigma) * tau)
            / (sigma * sqrt(tau));

        return roundN(gen.cdf(d1), 4);
    }
    else {
        if (t >= T) return (St < K) ? -1.0 : 0.0;

        double tau = T - t;

        double d1 = (log(S / K) + (r + 0.5 * sigma * sigma) * tau)
            / (sigma * sqrt(tau));

        return roundN( gen.cdf(d1) - 1, 4);
    }
}

// ===== Initialisation de la réplication =====

void EuropeanOption::initializeReplication(double St, double t)
{
    double optionPrice = price();
    delta_t = delta(St, t);

    // Cash investi dans l'actif sans risque
    cash = optionPrice - delta_t * St;
}


// ===== Rééquilibrage =====

