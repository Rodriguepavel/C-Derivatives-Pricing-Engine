#ifndef PAYOFFPUT_H
#define PAYOFFPUT_H

#include "Payoff.h"

class PayoffPut : public Payoff
{
public:
	PayoffPut() : Strike(0.0) {}
	PayoffPut(double Strike_);
	double operator()(double Spot, double Strike_) const override;
	~PayoffPut() {}
private:
	double Strike;
};
#endif
