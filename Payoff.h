#ifndef PAYOFF_H
#define PAYOFF_H


class Payoff
{
public:
	Payoff() = default;
	virtual double operator()(double Spot, double Strike) const = 0 ;
	virtual ~Payoff() {}
private: 

};
#endif