from abc import ABC, abstractmethod

class Visitor(ABC):
    @abstractmethod
    def visit_circle(self, c: "Circle"): ...
    @abstractmethod
    def visit_rect(self, r: "Rect"): ...

class Shape(ABC):
    @abstractmethod
    def accept(self, v: Visitor): ...

class Circle(Shape):
    def __init__(self, r): self.r = r
    def accept(self, v): return v.visit_circle(self)   # 二重ディスパッチ

class Rect(Shape):
    def __init__(self, w, h): self.w, self.h = w, h
    def accept(self, v): return v.visit_rect(self)

class AreaVisitor(Visitor):
    def visit_circle(self, c): return 3.14159 * c.r ** 2
    def visit_rect(self, r):   return r.w * r.h

class SvgVisitor(Visitor):                 # 要素を触らずに操作だけ追加できた
    def visit_circle(self, c): return f'<circle r="{c.r}"/>'
    def visit_rect(self, r):   return f'<rect width="{r.w}" height="{r.h}"/>'

shapes: list[Shape] = [Circle(2), Rect(3, 4)]
print(sum(s.accept(AreaVisitor()) for s in shapes))    # 24.56636
print([s.accept(SvgVisitor()) for s in shapes])
