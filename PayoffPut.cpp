#include "PayoffPut.h"
#include <algorithm>

PayoffPut::PayoffPut(double Strike_) : Strike(Strike_)
{
}
double PayoffPut::operator () (double Spot, double Strike_) const
{
	return std::max(Strike_ - Spot, 0.0);
}

