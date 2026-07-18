#ifndef DIGITALCALL_H
#define DIGITALCALL_H
#include "Payoff.h"


class Payoff_DigitalCall : public Payoff {
public:
	Payoff_DigitalCall() = default;
	Payoff_DigitalCall(double Strike_);
	double operator()(double Spot, double Strike_) const override;
	 ~Payoff_DigitalCall() {}
private:
	double Strike;

};




#endif