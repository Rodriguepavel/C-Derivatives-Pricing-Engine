#include "Payoff_DigitalPut.h"

Payoff_DigitalPut::Payoff_DigitalPut(double Strike_) : Strike(Strike_)
{
}
double Payoff_DigitalPut::operator () (double Spot, double Strike_) const
{
	return (Spot < Strike_) ? 1.0 : 0.0;
}
