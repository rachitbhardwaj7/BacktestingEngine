#ifndef PORTFOLIO_H
#define PORTFOLIO_H

#include "data.h"
#include <vector>

class Portfolio {
private:
    double cash;
    int shares;
    double entry_price;
    double current_price;
    
public:
    std::vector<Order> orders;
    std::vector<Trade> trades;
    
    Portfolio(double initial_cash) : cash(initial_cash), shares(0), entry_price(0), current_price(0) {}
    
    bool buy(const std::string& date, double price, int num_shares) {
        double cost = price * num_shares;
        if (cash >= cost) {
            cash -= cost;
            shares += num_shares;
            entry_price = price;
            Order order{date, "BUY", price, num_shares, cost};
            orders.push_back(order);
            return true;
        }
        return false;
    }
    
    bool sell(const std::string& date, double price) {
        if (shares > 0) {
            double revenue = price * shares;
            cash += revenue;
            double profit = revenue - (entry_price * shares);
            double return_pct = (profit / (entry_price * shares)) * 100;
            
            // Find entry date from the most recent buy order
            std::string entry_date = date;
            for (int i = orders.size() - 1; i >= 0; i--) {
                if (orders[i].type == "BUY") {
                    entry_date = orders[i].date;
                    break;
                }
            }
            
            Trade trade{entry_date, date, entry_price, price, shares, profit, return_pct};
            trades.push_back(trade);
            
            Order order{date, "SELL", price, shares, revenue};
            orders.push_back(order);
            
            shares = 0;
            entry_price = 0;
            return true;
        }
        return false;
    }
    
    double getPortfolioValue(double current_price) {
        return cash + (shares * current_price);
    }
    
    int getShares() const { return shares; }
    double getCash() const { return cash; }
    double getEntryPrice() const { return entry_price; }
    void setCurrentPrice(double price) { current_price = price; }
};

#endif
