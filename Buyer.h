#pragma once
#include "User.h"
#include "Currency.h"
#include <iostream>
using namespace std;

class OrderBook;

class Buyer : public User
{

public:
	Buyer(int id_, const std::string& name_, std::unordered_map<std::string, double> balances_) : User(id_, name_, balances_) {}
	bool canBuy(const std::string& currencyCode, double amount) const {
		auto& balances = getBalance();
		auto it = balances.find(currencyCode);
		if (it != balances.end() && it->second >= amount) {
			return true;
		}
		return false;
	}
	void buyCurrency(const std::string& currencyCode, double amount) {
		auto& balances = getBalance();
		auto it = balances.find(currencyCode);
		if (it != balances.end()) {
			it->second += amount;
		}
	}
	OrderBook createOrder(double price, int quantity, const Currency& currency);
	void orderExecute(OrderBook& order, const Buyer& buyer);
};

