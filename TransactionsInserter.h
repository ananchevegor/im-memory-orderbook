#pragma once
#include <iostream>
#include "OrderBook.h"
#include <fstream>
class TransactionsInserter
{
private:
	std::string filePath;
public:
	TransactionsInserter(const std::string& path) : filePath(path) {}
	void insertTransaction(const std::string& transactionData, OrderBook& ob) {
		std::ofstream outFile(filePath, std::ios::app);
		if (outFile.is_open()) {
			outFile << transactionData << ","
				<< ob.getOrderId() << ","
				<< ob.getPrice() << ","
				<< ob.getQuantity() << ","
				<< ob.getCurrency().getCode()
				<< std::endl;
			outFile.close();
		}
		else {
			std::cerr << "Unable to open file: " << filePath << std::endl;
		}
	}
};

