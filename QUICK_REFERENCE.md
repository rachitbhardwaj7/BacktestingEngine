# Quick Reference Card

## Project Summary
**Name**: Simple C++ Backtesting Engine  
**Lines of Code**: ~300  
**Compiler**: g++ (C++11)  
**Time to Build**: 2 seconds  
**Results**: Trades executed, P&L calculated  

---

## File Size Reference
```
data.h              35 lines   Data structures
portfolio.h         65 lines   Buy/sell logic, P&L tracking
strategy.h          55 lines   Moving average signals
backtest_engine.h  110 lines   CSV loading, metrics, output
main.cpp            27 lines   Initialization & orchestration
─────────────────────────
TOTAL              292 lines
```

---

## Key Metrics Produced
| Metric | Value | Formula |
|--------|-------|---------|
| Portfolio Value | $10,032.20 | Cash + (Shares × Current Price) |
| Total Profit | $32.20 | Final Value - Initial Capital |
| Return % | 0.32% | (Profit / Initial) × 100 |
| Number of Trades | 4 BUY + SELL | Order count |
| Completed Trades | 2 | Closed positions |
| Win Rate | 50% | Profitable / Total trades |

---

## Core Algorithm - Backtest Loop
```
Initialize Portfolio with $10,000
For each price bar in data:
    1. Add price to moving average buffer
    2. Calculate 5-day MA
    3. Check if price crosses MA
    4. IF signal == BUY AND no position:
           Buy 95% of available cash
    5. ELSE IF signal == SELL AND holding:
           Sell all shares
    6. Track trade P&L
Close remaining position at end of data
Report final metrics
```

**Time Complexity**: O(n) where n = number of bars  
**Space Complexity**: O(n) to store prices  

---

## One-Sentence Explanations

**Strategy**: Buys when price rises above 5-day moving average, sells when price falls below it (trend following).

**Portfolio**: Tracks cash and shares; calculates profit as (sale_price - entry_price) × shares.

**Backtest**: Processes historical prices sequentially, executing trades based on strategy signals, recording results.

**Engine**: Loads CSV data, runs backtest loop, calculates and outputs metrics.

---

## Interview Checklist

- [ ] Know what each file does (30 seconds each)
- [ ] Understand the moving average logic
- [ ] Explain profit/loss calculation
- [ ] Show the backtest loop
- [ ] Name 2-3 improvements
- [ ] Discuss one limitation (fees, slippage, overfitting)
- [ ] Show compiled executable runs
- [ ] Mention complexity analysis

---

## Quick Compile & Run

```bash
cd d:\backtesting_engine

# Compile
g++ -std=c++11 -o backtest_engine.exe src/main.cpp -I src

# Run
.\backtest_engine.exe

# Output appears in: output/backtest_results.txt
```

---

## Trade Example walkthrough

**Trade 1**: 
```
Entry:  2024-01-16 @ $110.20  (Buy 86 shares = $9,467.20)
Exit:   2024-01-18 @ $109.50  (Sell for $9,407.00)
P&L:    -$60.20 (-0.64%)     (Loss due to price drop)
```

**Trade 2**:
```
Entry:  2024-01-19 @ $112.30  (Buy 84 shares = $9,433.20)
Exit:   2024-01-20 @ $113.40  (Sell for $9,525.60)
P&L:    +$92.40 (+0.98%)     (Win due to price rise)
```

**Net**: Start $10,000 → End $10,032.20 → Return 0.32%  

---

## Common Concise Answers

**Q: Why moving averages?**  
A: Simple trend indicator; buys uptrends, sells downtrends.

**Q: Why 5-day period?**  
A: Short enough to catch trends, long enough to filter noise. Can optimize.

**Q: How do you know it works?**  
A: Backtesting shows +0.32% return, but real trading has fees/slippage.

**Q: What's the worst that could happen?**  
A: Buy at peak, sell at trough. Maximum loss: 100% (position goes to zero).

**Q: Would you use this for real trading?**  
A: Not as-is. Add: risk limits, stop-losses, fees, multi-timeframe analysis.

---

## Complexity Analysis Quick Reference

```
Loading 20 prices from CSV:      O(n)
Calculating 5-day MA:            O(5) = O(1)
Processing each bar:              O(n)
Calculating P&L:                 O(1)
Storing trades:                  O(m) where m = completed trades
Total backtest:                  O(n)

Memory for 1 year daily prices:  365 × sizeof(Price) ≈ 15 KB
Memory for 100 trades:            100 × sizeof(Trade) ≈ 4 KB
```

---

## Why This Approach is Interview-Friendly

✅ **Minimal**: Easy to explain in 5 minutes  
✅ **Complete**: Fully functional, compiles, produces output  
✅ **Modular**: Shows software engineering (separation of concerns)  
✅ **Explainable**: No magic, pure C++, easy to understand  
✅ **Extensible**: Simple to add features (stop-loss, new strategies)  
✅ **Real Results**: Actual trades and P&L, not just a skeleton  

---

## 30-Second Demo Script

```
1. Show source files: "4 clean components, 300 lines total"
2. Compile: "g++ -std=c++11 -o backtest_engine.exe src/main.cpp -I src"
3. Run: ".\backtest_engine.exe"
4. Show output: "Loaded prices, executed 4 trades (2 closed), 0.32% return"
5. Point to results file: "Details in output/backtest_results.txt"
```

**Total time**: ~60 seconds, demonstrates working code.

---

## Explanation Flow for Interview

```
1. "This is a backtesting engine..." (project intro - 30 sec)
   └── Shows the README

2. "Let me walk through the architecture..." (structure - 2 min)
   └── Points to src/ folder, shows each header file

3. "The core logic is the backtest loop..." (algorithm - 1 min)
   └── Shows key section of backtest_engine.h

4. "Here's the moving average strategy..." (strategy - 1 min)
   └── Shows getSignal() function

5. "Let me compile and run it..." (demo - 1 min)
   └── Runs executable, shows output

6. "Here's what I'd improve..." (self-awareness - 1 min)
   └── Lists 3-4 limitations and enhancements
```

**Total**: ~6 minutes, covers everything.

---

## Data Input/Output

**Input** (data/prices.csv):
```
date,close,volume
2024-01-01,100.0,1000000
2024-01-02,101.5,1100000
...
2024-01-20,113.4,1200000
```

**Output** (console + file):
```
Backtesting Engine - Simple Moving Average Crossover Strategy
Initial Capital: $10000.00
Final Portfolio Value: $10032.20
Total Profit/Loss: $32.20
Return (%): 0.32%
[Trade details...]
```

---

## Last-Minute Tips

- **Compile before interview**: Test everything works
- **Know your numbers**: Initial capital, P&L, return %, trade count
- **Practice explanation**: 2-minute and 5-minute versions
- **Have questions ready**: "What would you change?", "What's the bottleneck?"
- **Show confidence**: You wrote this, you know it inside-out
- **Mention tradeoffs**: Speed vs accuracy, simple vs complex

Good luck! 🚀
