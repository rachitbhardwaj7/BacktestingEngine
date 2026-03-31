#ifndef BACKTEST_ENGINE_H
#define BACKTEST_ENGINE_H

#include "data.h"
#include "portfolio.h"
#include "strategy.h"
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>

class BacktestEngine {
private:
    std::vector<Price> prices;
    Portfolio portfolio;
    Strategy strategy;
    double initial_cash;
    
public:
    BacktestEngine(double initial_capital) 
        : portfolio(initial_capital), strategy(5), initial_cash(initial_capital) {}
    
    // Load prices from CSV file
    bool loadPrices(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: Cannot open file " << filename << std::endl;
            return false;
        }
        
        std::string line;
        bool first_line = true;
        
        while (std::getline(file, line)) {
            if (first_line) {
                first_line = false;
                continue;  // Skip header
            }
            
            std::stringstream ss(line);
            std::string date;
            double close, volume;
            
            std::getline(ss, date, ',');
            ss >> close;
            ss.ignore();
            ss >> volume;
            
            prices.push_back({date, close, volume});
        }
        
        file.close();
        return true;
    }
    
    // Run the backtest
    void run() {
        for (const auto& price : prices) {
            strategy.addPrice(price.close);
            int signal = strategy.getSignal();
            
            // Execute trades based on signals
            if (signal == 1 && portfolio.getShares() == 0) {
                // BUY signal and we don't own stock
                int shares_to_buy = (int)(portfolio.getCash() * 0.95 / price.close);  // Use 95% of cash
                if (shares_to_buy > 0) {
                    portfolio.buy(price.date, price.close, shares_to_buy);
                }
            } 
            else if (signal == -1 && portfolio.getShares() > 0) {
                // SELL signal and we own stock
                portfolio.sell(price.date, price.close);
            }
            
            portfolio.setCurrentPrice(price.close);
        }
        
        // Close any open position at the end
        if (!prices.empty() && portfolio.getShares() > 0) {
            portfolio.sell(prices.back().date, prices.back().close);
        }
    }
    
    // Save results to file
    void saveResults(const std::string& output_file) {
        std::ofstream file(output_file);
        
        file << "===== BACKTEST RESULTS =====" << std::endl;
        file << "Initial Capital: $" << std::fixed << std::setprecision(2) << initial_cash << std::endl;
        
        double final_value = portfolio.getPortfolioValue(prices.empty() ? 0 : prices.back().close);
        double profit = final_value - initial_cash;
        double return_pct = (profit / initial_cash) * 100;
        
        file << "Final Portfolio Value: $" << final_value << std::endl;
        file << "Total Profit/Loss: $" << profit << std::endl;
        file << "Return (%): " << std::fixed << std::setprecision(2) << return_pct << "%" << std::endl;
        
        file << "\n===== TRADES =====" << std::endl;
        file << "Total Trades: " << portfolio.orders.size() << std::endl;
        file << "Total Completed Trades: " << portfolio.trades.size() << std::endl;
        
        if (!portfolio.trades.empty()) {
            file << "\n--- Trade Details ---" << std::endl;
            file << std::left << std::setw(12) << "Entry Date" << std::setw(12) << "Exit Date" 
                 << std::setw(12) << "Entry Price" << std::setw(12) << "Exit Price" 
                 << std::setw(10) << "Shares" << std::setw(12) << "Profit/Loss" 
                 << std::setw(10) << "Return %" << std::endl;
            file << std::string(80, '-') << std::endl;
            
            for (const auto& trade : portfolio.trades) {
                file << std::left << std::setw(12) << trade.entry_date 
                     << std::setw(12) << trade.exit_date 
                     << std::fixed << std::setprecision(2)
                     << std::setw(12) << trade.entry_price 
                     << std::setw(12) << trade.exit_price 
                     << std::setw(10) << trade.shares 
                     << std::setw(12) << trade.profit 
                     << std::setw(10) << trade.return_pct << "%" << std::endl;
            }
        }
        
        file.close();
    }
    
    void printResults() {
        std::cout << "\n===== BACKTEST RESULTS =====" << std::endl;
        std::cout << "Initial Capital: $" << std::fixed << std::setprecision(2) << initial_cash << std::endl;
        
        double final_value = portfolio.getPortfolioValue(prices.empty() ? 0 : prices.back().close);
        double profit = final_value - initial_cash;
        double return_pct = (profit / initial_cash) * 100;
        
        std::cout << "Final Portfolio Value: $" << final_value << std::endl;
        std::cout << "Total Profit/Loss: $" << profit << std::endl;
        std::cout << "Return (%): " << return_pct << "%" << std::endl;
        
        std::cout << "\n===== TRADES =====" << std::endl;
        std::cout << "Total Trades: " << portfolio.orders.size() << std::endl;
        std::cout << "Completed Trades: " << portfolio.trades.size() << std::endl;
        
        if (!portfolio.trades.empty()) {
            std::cout << "\n--- Trade Details ---" << std::endl;
            for (size_t i = 0; i < portfolio.trades.size(); i++) {
                const auto& trade = portfolio.trades[i];
                std::cout << "Trade " << (i + 1) << ": Entry=" << trade.entry_date 
                          << " @ $" << std::fixed << std::setprecision(2) << trade.entry_price 
                          << " | Exit=" << trade.exit_date << " @ $" << trade.exit_price 
                          << " | Profit=$" << trade.profit << " (" << trade.return_pct << "%)" << std::endl;
            }
        }
    }
};

#endif
