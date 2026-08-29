from dataclasses import dataclass
from functools import lru_cache

@dataclass(frozen=True)
class Glyph:                     # 内因的状態のみ。重い＆不変＆共有可能
    char: str
    font: str
    outline: str = "…数KBの字形データ…"

    def draw(self, x: int, y: int, color: str) -> str:
        # 外因的状態は引数で受け取る。自分では持たない
        return f"{self.char}@({x},{y}) {color}"

@lru_cache(maxsize=None)         # これがフライウェイト工場
def glyph(char: str, font: str) -> Glyph:
    return Glyph(char, font)

text = "banana"
print(len({id(glyph(c, "Mincho")) for c in text}))   # 3 ─ b,a,n の3個しか作られない
print(glyph("a", "Mincho").draw(10, 20, "black"))
