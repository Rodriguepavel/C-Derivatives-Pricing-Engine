#include "PayoffPowerPut.h"
#include<algorithm>
#include<cmath>


PayoffPowerPut::PayoffPowerPut(double p) : power(p) {}

double PayoffPowerPut::operator()(double spot, double Strike_) const {
    return std::pow(std::max(Strike_ - spot, 0.0), power);
}