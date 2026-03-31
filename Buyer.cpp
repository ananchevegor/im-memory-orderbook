#include <iostream>
#include "Buyer.h"
#include "Seller.h"
#include "OrderBook.h"
using namespace std;

OrderBook Buyer::createOrder(double price, int quantity, const Currency& currency) {
	if (!canBuy(currency.getCode(), quantity)) {
		cout << "Buyer does not have enough balance to create this order." << endl;
	}
	auto shared_this = std::make_shared<Buyer>(*this);
	return OrderBook(0, price, quantity, nullptr, shared_this, currency);
}

void Buyer::orderExecute(OrderBook& order, const Buyer& buyer) {
	double totalCost = order.getPrice() * order.getQuantity();
	if (!canBuy(order.getCurrency().getCode(), totalCost)) {
		cout << "Buyer does not have enough balance to execute this order." << endl;
		return;
	}
	buyCurrency(order.getCurrency().getCode(), totalCost);
	order.setBuyer(std::make_shared<Buyer>(buyer));

	if (order.hasSeller())
	{
		order.getSeller()->receiveCurrency(order.getCurrency().getCode(), totalCost);
	}
	cout << "Order executed successfully. Remaining balance: " << getBalance().at(order.getCurrency().getCode()) << endl;
}