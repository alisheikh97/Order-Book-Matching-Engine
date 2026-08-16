#pragma once

struct Trade {
	float price;
	int qty;
	int buyID;
	int sellID;

	Trade(float price, int qty, int buyID, int sellID);	//Constructor
	void printTrades();
};

