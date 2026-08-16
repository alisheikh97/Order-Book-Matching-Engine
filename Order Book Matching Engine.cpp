#include "OrderBook.h"
#include "Order.h"
#include <iostream>
#include <limits>



void mainMenu() {
    std::cout << "===========Welcome===========\n"
        << "1. Buy \n"
        << "2. Sell \n"
        << "3. Cancel Order \n"
        << "4. View Book \n"
        << "5. View Trade \n"
        << "6. Exit \n"
        << "==============================\n";
}

int validInput() {
    int choice;
    while (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits < std::streamsize > ::max(), '\n');
        std::cout << "Invalid Input, Please enter a number: ";
    }
    return choice;
    
}

void placeBuy(int& count, OrderBook& book) {
    std::cout << "Input QTY of shares you would like to buy: \n";
    int qty = validInput();
    float price;
    std::cout << "Input price at which you would like to buy: \n";
    std::cin.clear();
    std::cin >> price;
    book.addOrder(Order(count, OrderType::Buy, qty, price));
    count++;
    std::cout << "Your Order has been placed.\n";
}

void placeSell(int& count, OrderBook& book) {
    int qty = 0;
    std::cout << "Input QTY of shares you would like to sell: \n";
    std::cin >> qty;
    float price = 0.0;
    std::cout << "Input price at which you would like to sell: \n";
    std::cin >> price;
    Order order(count, OrderType::Sell, qty, price);
    book.addOrder(order);
    count++;
    std::cout << "Your Order has been placed.\n";
}

void cancelOrder(OrderBook& book) {
    std::cout << "Input the ID of Order you would like to cancel: \n";
    int id = 0;
    std::cin >> id;
    std::cout << "Input the price of your Order: \n";
    float price = 0;
    std::cin >> price;
    std::cout << "Type of Order: \n"
        << "1. Buy \n"
        << "2. Sell \n";

    int type = validInput();

    if (type == 1) {
        book.deleteOrder(id, OrderType::Buy, price);
    }
    else if (type == 2) {
        book.deleteOrder(id, OrderType::Sell, price);
    }
    else {
        std::cout << "Please input valid choice \n";
    }
    
}

void viewTrades(OrderBook& book) {
    if (book.getTrades().empty()) { std::cout << "No Trades"; }
    else {
        auto trades = book.getTrades();
        for (auto trade : trades) {
            std::cout << "========TRADES=========\n";
            trade.printTrades();
        }
    }
}

int main() {
    
    bool running = true;
    int orderCount = 1;
    OrderBook book;

    //book.addOrder(Order(4, OrderType::Sell, 30, 30));
    //book.printBook();
    //book.benchmark(10000);

    while (running) {
        mainMenu();
        int choices = validInput();
       
        if (choices > 6 || choices < 1) { std::cout << "Please input a valid choice \n"; }

        switch (choices) {
        case 1: {
            placeBuy(orderCount, book);
            break;
        }
        case 2: {
            placeSell(orderCount, book);
            break;
        }
        case 3: {
            cancelOrder(book);
            break;
        }
        case 4: {
            book.printBook();
            break;
        }
        case 5: {
            viewTrades(book);
            break;
        }
        case 6: {
            std::cout << "Goodbye! \n";
            running = false;
            break;
        }
     
        }

    }
    

    return 0;
}