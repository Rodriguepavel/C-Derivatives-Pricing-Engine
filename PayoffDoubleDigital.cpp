#include "PayoffDoubleDigital.h"


PayoffDoubleDigital::PayoffDoubleDigital(double upperK) {
    upperStrike = upperK; 

}

double PayoffDoubleDigital::operator()(double spot, double lowerK) const {
    return (spot > lowerK && spot < upperStrike) ? 1.0 : 0.0;
}