// --- File: Option.h ---
#ifndef OPTION_H
#define OPTION_H

#include "Payoff.h"
//#include "OptionType.h"

enum OptionType { ASIAN, AMERICAN, EUROPEAN };

class Option {
protected:
    double T;          // Maturity
    double K;          // Strike
    Payoff* payoff;    // Payoff strategy
    OptionType type;   // Option type (Asian, American, etc.)

public:
    Option() = default;
    Option(double T_,
        double K_,
        Payoff* payoff_,
        OptionType type_);
    //virtual  double price(double St, double t) const =0;
    //virtual double delta(double St, double t) const = 0;
    virtual ~Option();
   
    // Getters
   virtual double getT() const;
    virtual double getK() const;
    virtual OptionType getOptionType() const;
    virtual Payoff* getPayoff() const;

    // Setters
    void setK(double k);
   
};

#endif

