#pragma once
#include <string>
class Currency
{
private:
	std::string code;
	double exchangeRateToUSD;

public:
	Currency(const std::string& code_, double exchangeRateToUSD_) : code(code_), exchangeRateToUSD(exchangeRateToUSD_) {}
	std::string getCode() const { return code; }
	double getExchangeRateToUSD() const { return exchangeRateToUSD; }
};

