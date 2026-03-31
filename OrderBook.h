#pragma once
#include <memory>
#include "Currency.h"

class Seller;
class Buyer;

class OrderBook
{
	private:
		int orderId;
		double price;
		int quantity;
		std::shared_ptr<Seller> seller;
		std::shared_ptr<Buyer> buyer;
		Currency currency;

	public:
		OrderBook(int id_, double p_, int q_, std::shared_ptr<Seller> s_, std::shared_ptr<Buyer> b_, Currency c_) : orderId(id_), price(p_), quantity(q_), seller(s_), buyer(b_), currency(c_) {}
		int getOrderId() const { return orderId; }
		double getPrice() const { return price; }
		int getQuantity() const { return quantity; }
		void setPrice(double p) { price = p; }
		void setQuantity(int q) { quantity = q; }
		void setSeller(std::shared_ptr<Seller> s) { seller = s; }
		void setBuyer(std::shared_ptr<Buyer> b) { buyer = b; }
		bool hasSeller() const { return seller != nullptr; }
		bool hasBuyer() const { return buyer != nullptr; }
		std::shared_ptr<Seller> getSeller() const { return seller; }
		std::shared_ptr<Buyer> getBuyer() const { return buyer; }
		const Currency& getCurrency() const { return currency; }
};

