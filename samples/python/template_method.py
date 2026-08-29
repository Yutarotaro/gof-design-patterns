from abc import ABC, abstractmethod

class Report(ABC):
    def generate(self) -> str:          # テンプレートメソッド。ここは上書きさせない
        rows = self.fetch()
        rows = self.transform(rows)
        return self.format(rows)

    @abstractmethod
    def fetch(self) -> list[dict]: ...
    @abstractmethod
    def format(self, rows: list[dict]) -> str: ...

    def transform(self, rows):          # フック。上書きは任意
        return rows

class SalesCsv(Report):
    def fetch(self):
        return [{"month": "01", "amount": 120}, {"month": "02", "amount": 0}]
    def transform(self, rows):
        return [r for r in rows if r["amount"] > 0]     # 必要な派生だけが上書き
    def format(self, rows):
        return "\n".join(f"{r['month']},{r['amount']}" for r in rows)

print(SalesCsv().generate())   # 01,120
