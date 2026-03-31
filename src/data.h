#ifndef DATA_H
#define DATA_H

#include <string>
#include <vector>

struct Price {
    std::string date;
    double close;
    double volume;
};

struct Order {
    std::string date;
    std::string type;  // "BUY" or "SELL"
    double price;
    int shares;
    double cost;  // total cost of order
};

struct Trade {
    std::string entry_date;
    std::string exit_date;
    double entry_price;
    double exit_price;
    int shares;
    double profit;
    double return_pct;
};

#endif
