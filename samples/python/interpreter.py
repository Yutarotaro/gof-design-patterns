from abc import ABC, abstractmethod

class Expr(ABC):
    @abstractmethod
    def eval(self, ctx: dict) -> bool: ...

class Var(Expr):                       # 終端記号
    def __init__(self, name): self.name = name
    def eval(self, ctx): return bool(ctx.get(self.name))

class And(Expr):                       # 非終端記号
    def __init__(self, l: Expr, r: Expr): self.l, self.r = l, r
    def eval(self, ctx): return self.l.eval(ctx) and self.r.eval(ctx)

class Or(Expr):
    def __init__(self, l: Expr, r: Expr): self.l, self.r = l, r
    def eval(self, ctx): return self.l.eval(ctx) or self.r.eval(ctx)

class Not(Expr):
    def __init__(self, e: Expr): self.e = e
    def eval(self, ctx): return not self.e.eval(ctx)

# (admin or owner) and not suspended
rule = And(Or(Var("admin"), Var("owner")), Not(Var("suspended")))

print(rule.eval({"owner": True}))                     # True
print(rule.eval({"owner": True, "suspended": True}))  # False
