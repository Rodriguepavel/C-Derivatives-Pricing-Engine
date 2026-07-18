#include "PayoffCall.h"
#include <algorithm>


PayoffCall::PayoffCall(double Strike_) : Strike(Strike_)
{
}
double PayoffCall::operator () (double Spot, double Strike_) const
{
	return std::max(Spot - Strike_, 0.0);
}

