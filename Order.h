#pragma once
#include <string>
#include <chrono>

enum class OrderType {
	Buy,
	Sell
};


class Order {
private: 
	int ID;			//ID of the Order
	OrderType type;	//type of order
	int qty;		//qty of shares to sell/buy
	float price;	//price at which to sell / buy
	std::chrono::time_point<std::chrono::system_clock> timeStamp; //time stamp of the order placed

public: 
	//===Constructor====
	Order(int ID, OrderType type, int qty, float price);
	//=====Methods=====
	void reduceQty(int completed);
	
	//====Getters=====
	int getID() { return ID; }
	OrderType getType() { return type; }
	int getQty() { return qty; }
	float getPrice() { return price; }
	std::chrono::time_point<std::chrono::system_clock> getTimeStamp() { return timeStamp;  }

};

