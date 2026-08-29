from abc import ABC, abstractmethod

class Image(ABC):
    @abstractmethod
    def display(self) -> str: ...

class RealImage(Image):
    def __init__(self, path):
        self.path = path
        print(f"  [load] {path}")     # 高価な処理
    def display(self):
        return f"showing {self.path}"

class LazyImage(Image):               # virtual proxy
    def __init__(self, path):
        self.path, self._real = path, None
    def display(self):
        if self._real is None:        # 本当に必要になるまで作らない
            self._real = RealImage(self.path)
        return self._real.display()

gallery = [LazyImage(f"photo{i}.jpg") for i in range(3)]
print("構築完了 ─ まだ何も読み込んでいない")
print(gallery[0].display())           # ここで初めて load が走る
