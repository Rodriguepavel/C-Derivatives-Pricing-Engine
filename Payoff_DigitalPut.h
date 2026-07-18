#ifndef DIGITALPUT_H
#define DIGITALPUT_H
#include "Payoff.h"


class Payoff_DigitalPut : public Payoff {
public:
	Payoff_DigitalPut() = default;
	Payoff_DigitalPut(double Strike_);
	double operator()(double Spot, double Strike_) const override;
	~Payoff_DigitalPut() {}
private:
	double Strike;



};

#endif