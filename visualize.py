import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
from datetime import datetime

# Read price data
prices = pd.read_csv('data/prices.csv')
prices['date'] = pd.to_datetime(prices['date'])
prices = prices.reset_index(drop=True)
prices['day'] = prices.index + 1  # Day 1, 2, 3, ...

# Calculate 5-day moving average
prices['ma'] = prices['close'].rolling(window=5, min_periods=1).mean()

# Parse trades from backtest results
trades = []
with open('output/backtest_results.txt', 'r') as f:
    content = f.read()
    lines = content.split('\n')
    in_trades = False
    for line in lines:
        if 'Trade Details' in line or (in_trades and line.strip().startswith('2024')):
            in_trades = True
            if line.strip().startswith('2024'):
                trades.append(line.strip())

# Extract buy/sell points
buy_days = []
buy_prices = []
sell_days = []
sell_prices = []

for trade in trades:
    if len(trade) > 10:
        parts = trade.split()
        if len(parts) >= 4:
            entry_date_str = parts[0]
            exit_date_str = parts[1]
            entry_price = float(parts[2])
            exit_price = float(parts[3])
            
            # Find matching day numbers
            entry_date = pd.to_datetime(entry_date_str)
            exit_date = pd.to_datetime(exit_date_str)
            
            entry_day = ((prices['date'] - entry_date).abs().idxmin() + 1) if entry_date in prices['date'].values else None
            exit_day = ((prices['date'] - exit_date).abs().idxmin() + 1) if exit_date in prices['date'].values else None
            
            if entry_day:
                buy_days.append(entry_day)
                buy_prices.append(entry_price)
            if exit_day:
                sell_days.append(exit_day)
                sell_prices.append(exit_price)

# Create visualization
plt.figure(figsize=(12, 6))

# Plot price line
plt.plot(prices['day'], prices['close'], 'b-', linewidth=2, label='Stock Price')

# Plot moving average line
plt.plot(prices['day'], prices['ma'], 'orange', linewidth=2, linestyle='--', label='5-Day Moving Average')

# Plot buy signals (green upward triangles)
if buy_days:
    plt.scatter(buy_days, buy_prices, color='green', marker='^', s=200, label='BUY Signal', zorder=5)
    for day, price in zip(buy_days, buy_prices):
        plt.annotate(f'BUY\nDay {day}', xy=(day, price), xytext=(0, 10), 
                    textcoords='offset points', ha='center', fontsize=9, color='green', weight='bold')

# Plot sell signals (red downward triangles)
if sell_days:
    plt.scatter(sell_days, sell_prices, color='red', marker='v', s=200, label='SELL Signal', zorder=5)
    for day, price in zip(sell_days, sell_prices):
        plt.annotate(f'SELL\nDay {day}', xy=(day, price), xytext=(0, -15), 
                    textcoords='offset points', ha='center', fontsize=9, color='red', weight='bold')

plt.xlabel('Day', fontsize=12, weight='bold')
plt.ylabel('Price ($)', fontsize=12, weight='bold')
plt.title('Backtesting Strategy: Price Movement with Buy/Sell Signals', fontsize=14, weight='bold')
plt.legend(loc='best', fontsize=11)
plt.grid(True, alpha=0.3)
plt.tight_layout()

# Save the plot
plt.savefig('output/strategy_visualization.png', dpi=150, bbox_inches='tight')
print("✓ Visualization saved to: output/strategy_visualization.png")
print(f"\nBuy Signals: {len(buy_days)}")
print(f"Sell Signals: {len(sell_days)}")
