from dataclasses import dataclass, field

@dataclass(frozen=True)           # 完成品は不変。作りかけを外に出さない
class Query:
    table: str
    columns: tuple[str, ...]
    wheres: tuple[str, ...] = ()
    limit: int | None = None

    def sql(self) -> str:
        s = f"SELECT {', '.join(self.columns) or '*'} FROM {self.table}"
        if self.wheres:
            s += " WHERE " + " AND ".join(self.wheres)
        if self.limit is not None:
            s += f" LIMIT {self.limit}"
        return s

class QueryBuilder:
    def __init__(self, table: str):
        self._table, self._cols, self._wheres, self._limit = table, [], [], None

    def select(self, *cols):  self._cols += cols;    return self
    def where(self, cond):    self._wheres.append(cond); return self
    def take(self, n):        self._limit = n;       return self

    def build(self) -> Query:
        if not self._cols:
            raise ValueError("列を1つ以上指定してください")   # 検証は build の一箇所に集める
        return Query(self._table, tuple(self._cols), tuple(self._wheres), self._limit)

q = (QueryBuilder("orders")
     .select("id", "total")
     .where("total > 1000")
     .take(10)
     .build())
print(q.sql())   # SELECT id, total FROM orders WHERE total > 1000 LIMIT 10
