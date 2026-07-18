#ifndef PAYOFFCALL_H
#define PAYOFFCALL_H

#include "Payoff.h"

class PayoffCall : public Payoff
{
public:
	PayoffCall() : Strike(0.0) {}
	PayoffCall(double Strike_);
	double operator()(double Spot, double Strike_) const override;
	~PayoffCall() {}
private:
	double Strike;
};
#endif
