#include "AsianOption.h"
#include <numeric>  

AsianOption::AsianOption(double T_,
    double K_,
    Payoff* payoff_)
    : Option(T_, K_, payoff_, ASIAN)
{
}

double AsianOption::calculatePathPayoff(const std::vector<double>& prices)
{
    double sum = std::accumulate(prices.begin(), prices.end(), 0.0);
    double mean = sum / prices.size();

    // Call the payoff function on the average price
    return (*payoff)(mean, K);
}
