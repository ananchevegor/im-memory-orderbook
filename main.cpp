#include <iostream>
#include <unordered_map>
#include <memory>
#include <chrono>
#include <iomanip>
#include "OrderBook.h"
#include "Seller.h"
#include "Buyer.h"
using namespace std;

int main() {

	auto seller = make_shared<Seller>(1, "Alice", unordered_map<string, double>{{"USD", 2000000}, { "EUR", 500000 }, { "RUB", 10000000 }});
	auto buyer = make_shared<Buyer>(2, "Bob", unordered_map<string, double>{{"USD", 1000000}, { "EUR", 1000000 }, { "RUB", 20000000 }});

	cout << "\n========== PERFORMANCE MEASUREMENT =========\n" << endl;

	// 1. Test order creation
	cout << "1. ORDER CREATION LATENCY" << endl;
	auto start = chrono::high_resolution_clock::now();
	for (int i = 0; i < 1000; ++i) {
		auto order = seller->createOrder(50, 5, Currency("USD", 1.0));
	}
	auto end = chrono::high_resolution_clock::now();
	auto duration_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
	cout << "   1000 orders: " << duration_us << " us, AVG: " << (duration_us / 1000.0) << " us/order" << endl << endl;

	// 2. Test order execution
	cout << "2. ORDER EXECUTION LATENCY" << endl;
	start = chrono::high_resolution_clock::now();
	for (int i = 0; i < 100; ++i) {
		auto order = seller->createOrder(100, 10, Currency("USD", 1.0));
		buyer->orderExecute(order, *buyer);
	}
	end = chrono::high_resolution_clock::now();
	duration_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
	cout << "   100 executions: " << duration_us << " us, AVG: " << (duration_us / 100.0) << " us/exec" << endl << endl;

	// 3. Test map access
	cout << "3. UNORDERED_MAP LOOKUP (Currency balance)" << endl;
	start = chrono::high_resolution_clock::now();
	for (int i = 0; i < 100000; ++i) {
		double balance = buyer->getBalance().at("USD");
	}
	end = chrono::high_resolution_clock::now();
	duration_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
	cout << "   100K lookups: " << duration_us << " us, AVG: " << fixed << setprecision(6) << (duration_us / 100000.0) << " us/lookup" << endl << endl;

	cout << "========== LATENCY ANALYSIS =========\n" << endl;
	cout << "TIER 1 (< 10 us):       Map lookups              [VERY FAST - IN-MEMORY]" << endl;
	cout << "TIER 2 (10-100 us):     Order creation           [FAST - IN-MEMORY]" << endl;
	cout << "TIER 3 (100-1000 us):   Order execution          [MODERATE]" << endl;
	cout << "TIER 4 (1000+ us):      File I/O / Trans write   [SLOW - BLOCKING I/O]\n" << endl;

	cout << "LOW-LATENCY REQUIREMENT: All ops < 1000 us (1ms)" << endl;
	cout << "CURRENT STATUS:          NOT LOW-LATENCY (File I/O is 1-10ms+)\n" << endl;

	cout << "User1 is buyer with name: " << buyer->getName() << ", USD Balance: " << buyer->getBalance().at("USD") << endl;
	cout << "User2 is seller with name: " << seller->getName() << ", USD Balance: " << seller->getBalance().at("USD") << endl;
	auto order = seller->createOrder(50, 5, Currency("USD", 1.0));
	cout << "Order created with price: " << order.getPrice() << ", quantity: " << order.getQuantity() << " Currency " << order.getCurrency().getCode() << endl;
	buyer->orderExecute(order, *buyer);
	cout << "After order execution:" << endl;
	cout << "User1 (Buyer) USD Balance: " << buyer->getBalance().at("USD") << ", RUB Balance: " << buyer->getBalance().at("RUB") << endl;
	cout << "User2 (Seller) USD Balance: " << seller->getBalance().at("USD") << ", RUB Balance: " << seller->getBalance().at("RUB") << endl;
	return 0;
}
