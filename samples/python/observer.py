from typing import Callable

class Stock:
    def __init__(self, symbol: str, price: float):
        self.symbol, self._price = symbol, price
        self._observers: list[Callable[[str, float], None]] = []

    def subscribe(self, fn):
        self._observers.append(fn)
        return lambda: self._observers.remove(fn)   # 解除手段を返すのが親切

    @property
    def price(self): return self._price

    @price.setter
    def price(self, value):
        if value == self._price:      # 変化がないときは通知しない
            return
        self._price = value
        for fn in list(self._observers):
            fn(self.symbol, value)

def log(symbol, price):   print(f"  log: {symbol} = {price}")
def alert(symbol, price):
    if price > 200: print(f"  alert: {symbol} が 200 を超えた")

s = Stock("ACME", 180.0)
unsubscribe = s.subscribe(log)
s.subscribe(alert)

s.price = 210.0     # log と alert の両方が走る
unsubscribe()
s.price = 190.0     # log は解除済み
