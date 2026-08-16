#include "Trade.h"
#include <iostream>

Trade::Trade(float price, int qty, int buyID, int sellID) : price(price), qty(qty), buyID(buyID), sellID(sellID) {}

void Trade::printTrades() {
	std::cout << "Price: " << price << " Qty: " << qty << " BuyID: " << buyID << " SellID: " << sellID << " \n";
}