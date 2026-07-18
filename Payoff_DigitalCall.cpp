#include "Payoff_DigitalCall.h"

Payoff_DigitalCall::Payoff_DigitalCall(double Strike_) : Strike(Strike_)
{
}
double Payoff_DigitalCall::operator () (double Spot, double Strike_) const
{
	return (Spot > Strike_) ? 1.0 : 0.0;
	
}
