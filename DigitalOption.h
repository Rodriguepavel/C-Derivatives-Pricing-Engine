#ifndef DIGITAL_OPTION_H
#define DIGITAL_OPTION_H

#include "Option.h"

class DigitalOption : public Option {
public:
    DigitalOption() = default;
    DigitalOption(double S, double K, double r,
        double sigma, double T, int type);
    double price() const;
   // double price() const override;
    ~DigitalOption() {}
private:
    double S, K, r, sigma, T;
    int type; //variable qui prend 1 pour le Call et -1 pour le Put
};

#endif

