from typing import Callable, Sequence

# Python では「戦略 = 関数」で十分。抽象基底クラスは要らない
Strategy = Callable[[Sequence[dict]], list[dict]]

def by_price(items):  return sorted(items, key=lambda i: i["price"])
def by_name(items):   return sorted(items, key=lambda i: i["name"])
def by_relevance(items):
    return sorted(items, key=lambda i: -i["score"])

class Catalog:
    def __init__(self, items): self.items = items
    def list(self, strategy: Strategy) -> list[str]:
        return [i["name"] for i in strategy(self.items)]

catalog = Catalog([
    {"name": "机", "price": 30000, "score": 0.4},
    {"name": "椅子", "price": 12000, "score": 0.9},
])

print(catalog.list(by_price))       # ['椅子', '机']
print(catalog.list(by_relevance))   # ['椅子', '机']

# 設定を持つ戦略が要るなら、クロージャか __call__ を持つクラスにする
def top_n(n: int) -> Strategy:
    return lambda items: by_relevance(items)[:n]
