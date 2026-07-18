#ifndef EUROPEAN_OPTION_H
#define EUROPEAN_OPTION_H

#include "Option.h"

class EuropeanOption : public Option {
public:
    EuropeanOption() = default;
    EuropeanOption(double S, double K, double r,
        double sigma, double T, int type, double delta_t, double cash);
    double price() const;
    //double price() const override;
    double delta(double St, double t) const;


    // ===== RÉPLICATION =====
    void initializeReplication(double St, double t);
   

    // Getters
    double getspot() const { return S; }
    double getStrike() const  { return K; }
    double getMaturity() const  { return T; }
    double getVolatility() const  { return sigma; }    
    double getRiskFreeRate() const  { return r; }        
       
private:
    // Paramètres option
    double S, K, r, sigma, T;
    int type; // 1 Call, 2 Put

    // ===== Portefeuille de réplication =====
    double delta_t;   // position en actions
    double cash;      // position en actif sans risque
};

#endif

