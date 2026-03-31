#ifndef STRATEGY_H
#define STRATEGY_H

#include "data.h"
#include <vector>

class Strategy {
private:
    int ma_period;     // moving average period
    std::vector<double> closing_prices;
    
public:
    Strategy(int period = 5) : ma_period(period) {}
    
    double getMovingAverage(int period) {
        if ((int)closing_prices.size() < period) return -1;
        double sum = 0;
        for (int i = closing_prices.size() - period; i < (int)closing_prices.size(); i++) {
            sum += closing_prices[i];
        }
        return sum / period;
    }
    
    void addPrice(double price) {
        closing_prices.push_back(price);
    }
    
    // Returns: 1 for BUY signal, -1 for SELL signal, 0 for HOLD
    int getSignal() {
        // Need enough prices to calculate MA
        if ((int)closing_prices.size() < ma_period) return 0;
        
        double current_price = closing_prices.back();
        double ma = getMovingAverage(ma_period);
        
        if (ma == -1) return 0;
        
        // Simple rule: BUY if price > MA, SELL if price < MA
        if (current_price > ma) return 1;   // BUY signal
        if (current_price < ma) return -1;  // SELL signal
        
        return 0;  // HOLD
    }
};

#endif
