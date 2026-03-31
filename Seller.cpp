#include <iostream>
#include "Seller.h"
#include "Buyer.h"
#include "OrderBook.h"
using namespace std;

OrderBook Seller::createOrder(double price, int quantity, const Currency& currency) {
	if (!canSell(currency.getCode(), price * quantity)) {
		cout << "Seller does not have enough balance to create this order." << endl;
	}
	holdCurrency(currency.getCode(), price * quantity);
	auto shared_this = std::make_shared<Seller>(*this);
	return OrderBook(0, price, quantity, shared_this, nullptr, currency);
}

void Seller::orderExecute(OrderBook& order, const Seller& seller) {
	double totalCost = order.getPrice() * order.getQuantity();
	if (!canSell(order.getCurrency().getCode(), totalCost)) {
		cout << "Seller does not have enough balance to execute this order." << endl;
		return;
	}
	order.setSeller(std::make_shared<Seller>(seller));
	if (order.hasBuyer())
	{
		order.getBuyer()->deductCurrency(order.getCurrency().getCode(), totalCost);
		receiveCurrency(order.getCurrency().getCode(), totalCost);
		receiveCurrency(order.getCurrency().getCode(), totalCost);
	}
	cout << "Order executed successfully. Remaining balance: " << getBalance().at(order.getCurrency().getCode()) << endl;
}
