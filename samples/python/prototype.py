import copy
from dataclasses import dataclass, field

@dataclass
class Shape:
    x: int = 0
    y: int = 0
    style: dict = field(default_factory=dict)

    def clone(self) -> "Shape":
        return copy.deepcopy(self)   # 浅いか深いかは必ず意識して選ぶ

@dataclass
class Circle(Shape):
    r: int = 1

template = Circle(x=10, y=10, r=5, style={"stroke": "red", "dash": [2, 2]})

a = template.clone()
a.x = 99
a.style["stroke"] = "blue"

print(template.x, template.style)   # 10 {'stroke': 'red', 'dash': [2, 2]}
print(a.x, a.style)                 # 99 {'stroke': 'blue', 'dash': [2, 2]}
print(type(a).__name__)             # Circle ─ 呼び出し側は型を知らずに複製できた
