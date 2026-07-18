#ifndef  PAYOFFPOWERPUT_H
#define  PAYOFFPOWERPUT_H
#include "Payoff.h"

class PayoffPowerPut : public Payoff {
public:
    PayoffPowerPut() = default;
    PayoffPowerPut(double p);

    double operator()(double spot, double Strike_) const override;
    ~PayoffPowerPut() {}
private:
    double power;

};




#endif
