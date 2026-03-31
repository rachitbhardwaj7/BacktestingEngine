# Simple C++ Backtesting Engine

A beginner-friendly backtesting engine for learning basic algorithmic trading concepts.

## Project Structure

```
backtesting_engine/
├── src/
│   ├── main.cpp              # Entry point
│   ├── backtest_engine.h     # Main backtesting engine
│   ├── portfolio.h           # Portfolio tracking
│   ├── strategy.h            # Trading strategy (Moving Average)
│   └── data.h                # Data structures
├── data/
│   └── prices.csv            # Sample stock price data
├── output/
│   └── backtest_results.txt   # Test results output
└── CMakeLists.txt            # Build configuration
```

## How It Works

### Architecture

The engine follows a simple 4-component design:

1. **Data Layer** (`data.h`)
   - `Price`: Stores date, close price, and volume
   - `Order`: Tracks buy/sell orders
   - `Trade`: Records completed trades with P&L

2. **Portfolio Manager** (`portfolio.h`)
   - Tracks cash and shares held
   - Executes buy/sell orders
   - Calculates profit/loss per trade
   - Maintains order and trade history

3. **Trading Strategy** (`strategy.h`)
   - **Moving Average Crossover**: Uses a 5-day moving average
   - Signals: BUY when price crosses above MA, SELL when crosses below
   - Returns trading signals (1 = BUY, -1 = SELL, 0 = HOLD)

4. **Backtesting Engine** (`backtest_engine.h`)
   - Loads historical price data from CSV
   - Processes each bar in sequence
   - Executes trades based on strategy signals
   - Calculates performance metrics
   - Outputs results to file and console

### Trading Logic

```
for each price bar:
  1. Add price to strategy
  2. Get trading signal from strategy
  3. If BUY signal and no position:
     - Buy 95% of available cash worth of shares
  4. If SELL signal and holding position:
     - Sell all shares
  5. Record profit/loss
```

### Key Metrics

- **Portfolio Value** = Cash + (Shares × Current Price)
- **P&L** = Revenue from sale - Cost of purchase
- **Return %** = (P&L / Cost) × 100

## Building and Running

### Prerequisites
- C++ compiler (g++ or clang)
- Standard C++ 11 library

### Compile
```bash
cd d:\backtesting_engine
g++ -std=c++11 -o backtest_engine.exe src/main.cpp -I src
```

### Run
```bash
.\backtest_engine.exe
```

### Output
Results are printed to console AND saved to `output/backtest_results.txt`

## Strategy Visualization

To visualize the trading signals and price movement:

```bash
python visualize.py
```

This generates a chart showing:
- **Blue Line**: Stock price over time
- **Orange Dashed Line**: 5-day moving average
- **Green Triangles**: BUY signals (where strategy buys)
- **Red Triangles**: SELL signals (where strategy sells)

The chart is saved to `output/strategy_visualization.png`

```
Backtesting Engine - Simple Moving Average Crossover Strategy
=============================================================

Loading price data...
Price data loaded successfully!

Running backtest...
Backtest completed!

===== BACKTEST RESULTS =====
Initial Capital: $10000.00
Final Portfolio Value: $10032.20
Total Profit/Loss: $32.20
Return (%): 0.32%

===== TRADES =====
Total Trades: 4
Completed Trades: 2

--- Trade Details ---
Trade 1: Entry=2024-01-16 @ $110.20 | Exit=2024-01-18 @ $109.50 | Profit=$-60.20 (-0.64%)
Trade 2: Entry=2024-01-19 @ $112.30 | Exit=2024-01-20 @ $113.40 | Profit=$92.40 (0.98%)
```

## Interview Talking Points

### Why This Design?

1. **Modularity**: Each component has a single responsibility
   - `data.h` = Data structures
   - `strategy.h` = Trading logic
   - `portfolio.h` = Position tracking
   - `backtest_engine.h` = Orchestration

2. **Simplicity**: Minimal code (~250 lines total)
   - Easy to understand and explain
   - No external dependencies
   - Clear variable names

3. **Extensibility**: Easy to add features
   - Add new strategies by inheriting from Strategy
   - Track more metrics by extending Trade struct
   - Support multiple assets by creating multiple Portfolio instances

### What Would You Improve?

- **Risk Management**: Add stop-loss and take-profit levels
- **Optimization**: Use virtual functions for multiple strategies
- **Performance**: Process millions of bars using memory-mapped files
- **Output**: Add visualization with charts
- **Testing**: Add unit tests for each component
- **Logging**: Add detailed trade logs for debugging

### Complexity Analysis

- **Time**: O(n) where n is number of price bars
- **Space**: O(n) for storing prices and trades
- **Strategy Signal**: O(m) where m is moving average period

## Data Format

CSV file format (see `data/prices.csv`):
```
date,close,volume
2024-01-01,100.0,1000000
2024-01-02,101.5,1100000
...
```

## Testing

The engine includes 20 trading days of sample data that demonstrate:
- Uptrend detection (buy signal at low point)
- Downtrend detection (sell signal at high point)
- Realistic P&L calculations
- Multiple trade execution

## Files Explained

### main.cpp
- Entry point
- Initializes engine with $10,000 capital
- Loads data → runs backtest → prints/saves results

### backtest_engine.h
- Loads CSV data
- Manages backtest loop
- Calculates metrics (return %, P&L)
- Formats output

### portfolio.h
- buy(): Execute purchase, track cost
- sell(): Execute sale, calculate trade P&L
- getPortfolioValue(): Current total value
- orders/trades vectors: History tracking

### strategy.h
- addPrice(): Queue new price
- getMovingAverage(): Calculate MA
- getSignal(): Generate trading signal (BUY/SELL/HOLD)

### data.h
- Lightweight structs (no methods)
- Easy to serialize/deserialize
- Compile-time constant size

## Next Steps to Enhance

1. **Risk**: Add position sizing based on volatility
2. **Fees**: Deduct transaction costs
3. **Multiple Strategies**: Compare MA vs RSI vs Momentum
4. **Performance Metrics**: Sharpe ratio, max drawdown, win rate
5. **Optimization**: Parameter tuning for MA period
6. **Real Data**: Connect to market data APIs

---

**Note**: This is for educational purposes. Not financial advice. Always backtest thoroughly before trading with real money.
