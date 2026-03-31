# Interview Explanation Guide

Use this to walk through your backtesting engine in an interview.

## 30-Second Overview

"I built a simple backtesting engine that tests a moving average trading strategy on historical stock prices. It loads CSV data, processes each price bar, executes trades based on signals, and reports profit/loss. The whole thing is under 300 lines of C++."

## 2-Minute Walkthrough

### Architecture (1 min)
"The engine has 4 main components:
1. **Strategy** (strategy.h) - Calculates a 5-day moving average and generates BUY/SELL signals
2. **Portfolio** (portfolio.h) - Tracks cash, shares, and calculates P&L on trades
3. **BacktestEngine** (backtest_engine.h) - Loads data and orchestrates the backtest loop
4. **Data structures** (data.h) - Simple structs for Price, Order, Trade, etc."

### How It Works (1 min)
"The backtest loop is simple:
1. For each price bar in historical data
2. Calculate a 5-day moving average
3. If price crosses above MA → BUY signal (buy 95% of available cash)
4. If price crosses below MA → SELL signal (sell all shares)
5. Track profit/loss for each trade
6. Report final portfolio value and returns"

## Code Walkthrough (5 minutes)

### Quick Tour vs Deep Dive

**Quick Tour (showing files):**
```
Strategy: Lines 25-45 (getSignal function - core logic)
Portfolio: Lines 32-62 (buy/sell methods)
Engine: Lines 38-95 (backtest loop)
Main: Lines 8-27 (initialization)
```

**Key Code Section - The Backtest Loop:**
```cpp
for (const auto& price : prices) {
    strategy.addPrice(price.close);
    int signal = strategy.getSignal();
    
    if (signal == 1 && portfolio.getShares() == 0) {
        int shares_to_buy = portfolio.getCash() * 0.95 / price.close;
        portfolio.buy(price.date, price.close, shares_to_buy);
    } 
    else if (signal == -1 && portfolio.getShares() > 0) {
        portfolio.sell(price.date, price.close);
    }
}
```

## Important Questions & Answers

### Q: How do you decide when to buy/sell?

A: "I use a simple moving average crossover strategy:
- Calculate the 5-day average price
- When current price goes ABOVE the average → BUY (uptrend forming)
- When current price goes BELOW the average → SELL (downtrend forming)

In real trading, this identifies trend changes."

### Q: How do you calculate profit/loss?

A: "When selling, I calculate:
```cpp
profit = (sale_price × shares) - (entry_price × shares)
return_pct = (profit / (entry_price × shares)) × 100
```

This gives absolute P&L in dollars and percentage return."

### Q: How would you handle commissions/fees?

A: "I'd subtract fees from the revenue in the sell() function:
```cpp
double revenue = (price * shares) - (commission_per_share * shares);
cash += revenue;
```
This would reduce profits by transaction costs."

### Q: What if you wanted to backtest multiple strategies?

A: "I'd create a base Strategy class and inherit from it:
```cpp
class MovingAverageStrategy : public Strategy { ... }
class RSIStrategy : public Strategy { ... }

Then pass the strategy to the engine:
BacktestEngine engine(10000, new MovingAverageStrategy());
```"

### Q: How would you optimize the strategy parameters?

A: "I'd loop through different MA periods:
```cpp
for (int period = 3; period <= 20; period++) {
    BacktestEngine engine(10000);
    engine.strategy.setPeriod(period);
    engine.run();
    cout << "Period " << period << ": Return " << engine.getReturn() << "%\n";
}
```
This finds the best parameter for historical data (though watch out for overfitting)."

### Q: What could go wrong in backtesting?

A: "Several things to watch:
1. **Look-ahead bias** - Using future data in signal
2. **Overfitting** - Optimizing too much on past data
3. **Slippage** - Real executions worse than ideal prices
4. **Survivorship bias** - Only testing non-delisted stocks
5. **Transaction costs** - Not including commissions/slippage

My simple engine assumes perfect execution, no costs."

### Q: How would you measure strategy quality?

A: "Beyond just return %, I'd track:
- **Win rate**: % of profitable trades
- **Profit factor**: Total wins / Total losses
- **Sharpe ratio**: Risk-adjusted returns
- **Max drawdown**: Largest peak-to-trough decline
- **Sortino ratio**: Return per unit of downside risk"

### Q: What data would you need?

A: "Minimum: Date, Open, High, Low, Close, Volume (OHLCV)
Optional but useful:
- Indicators: RSI, MACD, Bollinger Bands
- Multiple timeframes (1min, 5min, hourly, daily)
- Sector/market data for correlation analysis
- Economic calendar for major announcements"

### Q: How do you test for realistic results?

A: "Good practices:
1. **In-sample**: Train on 70% of data
2. **Out-of-sample**: Test on remaining 30%
3. **Walk-forward**: Use rolling windows
4. **Multiple markets**: Test on different stocks
5. **Paper trading**: Test live on small capital before real money"

### Q: Can this handle high-frequency trading?

A: "Not in this form. For HFT you'd need:
- Sub-millisecond execution
- Order book depth instead of just close prices
- Latency optimization (probably C++, not Python)
- More complex signal processing
- Direct exchange connections

This is designed for daily/hourly data and simple strategies."

## Follow-up Questions You Might Get

1. "How would you handle gaps in data?" 
   → Skip missing dates, or interpolate

2. "What about different asset classes?"
   → Same engine, different data sources (crypto, futures, etc.)

3. "How would you distribute this across servers?"
   → Shard by asset, parallel backtest, aggregate results

4. "Can you add machine learning?"
   → Yes, for signal generation or parameter optimization

5. "What's the most important metric?"
   → Depends on goal: Risk-adjusted return (Sharpe), drawdown, win rate

## Bonus: Company-Specific Angles

### For Amazon
- "This demonstrates object-oriented design (separation of concerns)"
- "Scalable architecture (easy to add components)"
- "Data processing fundamentals (CSV parsing, streams)"
- "Practical problem-solving (no frameworks, pure C++)"

### For Trading Firms
- "Understanding market microstructure"
- "Performance-critical code (C++, not Python)"
- "Risk management thinking"
- "Realistic about limitations (slippage, fees)"

## Practice Talking Points

**1-minute pitch:**
"I built a backtesting engine to test trading strategies on historical data. It loads CSV prices, calculates moving average signals, executes buy/sell trades, and reports P&L. Wrote it in C++ with 4 clean components under 300 lines - easy to explain and extend."

**3-minute pitch:**
[Include: architecture, key algorithm, sample results, one follow-up point]

**5-minute pitch:**
[Include: full walkthrough as above]

## Keep in Mind

✅ Do mention:
- Clean code and modular design
- Time/space complexity
- How you'd improve it
- Understanding of why strategies work

❌ Don't mention:
- "This will make me rich" (clearly won't)
- Overconfidence in the strategy
- Skipped the limitations
- Overly complex features not yet implemented

## Final Note

Your goal isn't to impress with the final results (2 trades, 0.32% return), but to show:
1. **You understand the domain** (trading, backtesting)
2. **You write clean code** (modularity, simplicity)
3. **You can explain complex ideas** (clearly, concisely)
4. **You know the tradeoffs** (speed vs accuracy, risk vs return)
5. **You can extend it** (new strategies, new metrics, new data sources)

Good luck!
