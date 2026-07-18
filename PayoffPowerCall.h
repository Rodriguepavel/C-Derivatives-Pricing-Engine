#ifndef  PAYOFFPOWERCALL_H
#define  PAYOFFPOWERCALL_H
#include "Payoff.h"

class PayoffPowerCall : public Payoff {
public:
    PayoffPowerCall() = default;
    PayoffPowerCall(double p);

    double operator()(double spot, double Strike_) const override;
    ~PayoffPowerCall() {}
private:
    double power;
   
};

#endif
