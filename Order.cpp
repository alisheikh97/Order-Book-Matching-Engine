#include "Order.h"
#include <iostream>

Order::Order(int ID, OrderType type, int qty, float price) : ID(ID), type(type), qty(qty), price(price){
	timeStamp = std::chrono::system_clock::now();
}

void Order::reduceQty(int completed) {
	if (qty < completed) {
		std::cerr << "Trying to reduce by MORE than what exists\n";
		return;
	}
	
	qty -= completed;
	std::cout << "qty reduced\n";
}

