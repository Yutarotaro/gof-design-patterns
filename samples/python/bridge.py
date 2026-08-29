from abc import ABC, abstractmethod

class Renderer(ABC):                       # 実装側の階層
    @abstractmethod
    def circle(self, x, y, r) -> str: ...

class SvgRenderer(Renderer):
    def circle(self, x, y, r):
        return f'<circle cx="{x}" cy="{y}" r="{r}"/>'

class AsciiRenderer(Renderer):
    def circle(self, x, y, r):
        return f"o(r={r}) at ({x},{y})"

class Shape(ABC):                          # 抽象側の階層
    def __init__(self, renderer: Renderer):
        self.renderer = renderer           # ここが「橋」
    @abstractmethod
    def draw(self) -> str: ...

class Circle(Shape):
    def __init__(self, renderer, x, y, r):
        super().__init__(renderer)
        self.x, self.y, self.r = x, y, r
    def draw(self):
        return self.renderer.circle(self.x, self.y, self.r)

print(Circle(SvgRenderer(), 5, 5, 3).draw())
print(Circle(AsciiRenderer(), 5, 5, 3).draw())
# 形が n 種類、描画先が m 種類でも、クラスは n+m 個で済む
