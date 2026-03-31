#pragma once
#include <string>
#include "Currency.h"
#include <unordered_map>
class User
{
private:
	int userId;
	std::string name;
	std::unordered_map<std::string, double> balances;
public:
	User(int id_, const std::string& name_, std::unordered_map<std::string, double> balances_) : userId(id_), name(name_), balances(balances_) {}
	int getUserId() const { return userId; }
	std::string getName() const { return name; }
	std::unordered_map<std::string, double>& getBalance() { return balances; }
	const std::unordered_map<std::string, double>& getBalance() const { return balances; }
	void updateBalance(const std::string& currencyCode, double amount) {
		balances[currencyCode] = amount;
	}
	void receiveCurrency(const std::string& currencyCode, double amount) {
		balances[currencyCode] += amount;
	}
	void deductCurrency(const std::string& currencyCode, double amount) {
		balances[currencyCode] -= amount;
	}
	virtual ~User() {};
};

