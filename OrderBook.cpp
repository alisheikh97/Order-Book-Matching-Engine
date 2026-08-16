#include "OrderBook.h"
#include "Order.h"
#include "Trade.h"
#include <algorithm>
#include <iostream>
#include <chrono>
#include <random>

//=============Method================
void OrderBook::addOrder(Order order) {
	//Need to check which Order type it is
	//If order type is "Buy" then i want to check the sell multimap
	//And buy from the price that is lower or equal to the price of my buy
	//And reduce the number of qty
	//If the order is completed then we erase confirm order fulfilled and we put it down in our trade book
	//If order still remain but we don't have the price needed then we keep it in our orderbook
	//Likewise for type "Sell" we try to do the same 

	OrderType type = order.getType();
	float price = order.getPrice();
	int qty = order.getQty();

	//============BUY==============
	if (type == OrderType::Buy) {	
		while (qty > 0 && sell.size() != 0) {
			//get the top  most sell order because it will bet he lowest price
			auto it = sell.begin();
			//sell order price
			float sellPrice = it->first;
			//sell order
			Order& sellOrder = it->second;
			//If price is less then the loweest selling price then we break out
			if (price < sellPrice) {
				break;
			} 
			else {
				int matched = std::min(qty, sellOrder.getQty());
				trades.emplace_back(sellPrice, matched, order.getID(), sellOrder.getID());
				sellOrder.reduceQty(matched);
				order.reduceQty(matched);
				qty -= matched;				
			}
			//If sell qty is 0 we remove it from the sell books
			if (sellOrder.getQty() == 0) {
				sell.erase(sell.begin());
			}
		}

		//If qty still remains but the price is not what we need then we 
		//add it to our buy books
		if (qty > 0) {
			buy.insert({price, order});
		}

	}



	//========SELL===============

	else {
		while (qty > 0 && buy.size() != 0) {
			//we get the last value in our map since that is the highest priced
			auto it = buy.rbegin();
			float buyPrice = it->first;
			Order& buyOrder = it->second;
			if (price > buyPrice) {
				break;
			}
			else {
				int matched = std::min(qty, buyOrder.getQty());
				trades.emplace_back(buyPrice, matched, buyOrder.getID(), order.getID());
				buyOrder.reduceQty(matched);
				order.reduceQty(matched);
				qty -= matched;
			}
			if (buyOrder.getQty() == 0) {
				buy.erase(--buy.end());
			}

		}
		if (qty > 0) {
			sell.insert({ price, order });
		}

	}

}

void OrderBook::printBook() {
	
	std::cout << "=== Order Book === \n"; 
	std::cout << "ASKS (Sell Orders): \n";
	if (sell.empty()) { std::cout << "None \n"; }

	auto itSell = sell.begin();

	while (itSell != sell.end()) {

		float sellPrice = itSell->first;
		
		auto sellRange = sell.equal_range(sellPrice);

		auto sellCount = std::distance(sellRange.first, sellRange.second);
		
		std::cout << "Price: $" << sellPrice << " | Total Orders: " << sellCount << " \n";

		for (auto orderIt = sellRange.first; orderIt != sellRange.second; ++orderIt) {
			std::cout << "$" << sellPrice << " | " << orderIt->second.getQty() << " shares | ID: " << orderIt->second.getID() << " \n";
		}

		itSell = sellRange.second;

	}


	std::cout << "BIDS (Buy Orders): \n";
	if (buy.empty()) { std::cout << "None \n"; }

	auto itBuy = buy.begin();

	while (itBuy != buy.end()) {

		float buyPrice = itBuy->first;

		auto buyRange = buy.equal_range(buyPrice);

		auto buyCount = std::distance(buyRange.first, buyRange.second);

		std::cout << "Price: $" << buyPrice << " | Total Orders: " << buyCount << " \n";

		for (auto itOrder = buyRange.first; itOrder != buyRange.second; ++itOrder) {
			std::cout << "$" << itOrder->first << " | " << itOrder->second.getQty() << " shares | ID: " << itOrder->second.getID() << " \n";

		}

		itBuy = buyRange.second;

	}

	std::cout << "=== Trades === \n";
	for (auto& trade : trades) {
		std::cout << "Price: $" << trade.price << " | " << "Qty: " << trade.qty << " | "
			<< "Buy ID: " << trade.buyID << " | " << "Sell ID: " << trade.sellID << "\n";
	}
}

void OrderBook::deleteOrder(int ID, OrderType type, float price) {
	//Check what type of Order it is
	//Finds the order in the map using the ID
	//then deletes it from the map

	if (type == OrderType::Buy) {
		
		auto [lower, upper] = buy.equal_range(price);

		if (lower == upper) {
			std::cout << "Not Found!\n";
		}
		else {
			for (auto it = lower; it != upper;) {
				int orderID = it->second.getID();
				if (ID == orderID) {
					it = buy.erase(it);
					std::cout << "Order has been deleted\n";
				}
				else {
					++it;
				}
			}
		}

	}
	else {
		auto [lower, upper] = sell.equal_range(price);

		if (lower == upper) {
			std::cout << "Not Found!\n";
		}
		else {
			for (auto it = lower; it != upper;) {
				int orderID = it->second.getID();
				if (ID == orderID) {
					it = sell.erase(it);
					std::cout << "Order has been deleted\n";
				}
				else {
					++it;
				}
			}
		}
	}

}

void OrderBook::benchmark(int numOrders) {
	std::mt19937 rng(42);
	std::uniform_real_distribution<float> price(95.0f, 105.0f);
	std::uniform_int_distribution<int> qty(1, 100);
	std::uniform_int_distribution<int> side(0, 1);

	auto start = std::chrono::high_resolution_clock::now();
	for (int i = 0; i < numOrders; i++) {
		OrderType type = side(rng) ? OrderType::Buy : OrderType::Sell;
		addOrder(Order(i, type, qty(rng), price(rng)));
	}
	auto end = std::chrono::high_resolution_clock::now();
	auto ms = std::chrono::duration_cast
		<std::chrono::milliseconds>(end - start).count();
	std::cout << numOrders << "orders in" << ms
		<< "ms = " << (numOrders * 1000 / (ms + 1))
		<< " orders/second\n";
}