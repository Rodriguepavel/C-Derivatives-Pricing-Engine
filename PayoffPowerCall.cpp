#include "PayoffPowerCall.h"
#include<algorithm>
#include<cmath>


PayoffPowerCall::PayoffPowerCall(double p) : power(p) {}

double PayoffPowerCall::operator()(double spot, double Strike_) const {
    return std::pow(std::max(spot - Strike_, 0.0), power);
}