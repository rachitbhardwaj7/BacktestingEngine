#include "backtest_engine.h"
#include <iostream>

int main() {
    std::cout << "Backtesting Engine - Simple Moving Average Crossover Strategy" << std::endl;
    std::cout << "=============================================================" << std::endl;
    
    // Initialize backtest engine with $10,000 initial capital
    BacktestEngine engine(10000.0);
    
    // Load price data
    std::cout << "\nLoading price data..." << std::endl;
    if (!engine.loadPrices("data/prices.csv")) {
        std::cerr << "Failed to load prices" << std::endl;
        return 1;
    }
    std::cout << "Price data loaded successfully!" << std::endl;
    
    // Run the backtest
    std::cout << "\nRunning backtest..." << std::endl;
    engine.run();
    std::cout << "Backtest completed!" << std::endl;
    
    // Print results to console
    engine.printResults();
    
    // Save results to file
    std::cout << "\nSaving results to output/backtest_results.txt..." << std::endl;
    engine.saveResults("output/backtest_results.txt");
    std::cout << "Results saved!" << std::endl;
    
    return 0;
}
