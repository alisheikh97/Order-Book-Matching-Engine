#pragma once
#include "Order.h"
#include <map>
#include "Trade.h"


class OrderBook {
	private:
		std::multimap<float, Order> buy;
		std::multimap<float, Order> sell;
		std::vector<Trade> trades;

	public:
		void addOrder(Order order);		//buy or sell order 
		void printBook();				//print current book
		std::vector<Trade> getTrades() { return trades; } //get all trades done 
		void deleteOrder(int ID, OrderType type, float price );		//Delete order
		void benchmark(int numOrder);	//benchmark

};