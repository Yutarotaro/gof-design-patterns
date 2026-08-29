from abc import ABC, abstractmethod

class Node(ABC):
    @abstractmethod
    def size(self) -> int: ...
    @abstractmethod
    def show(self, indent: int = 0) -> str: ...

class File(Node):                       # 葉
    def __init__(self, name, size):
        self.name, self._size = name, size
    def size(self): return self._size
    def show(self, indent=0):
        return " " * indent + f"{self.name} ({self._size})"

class Directory(Node):                  # 枝。葉と同じインタフェース
    def __init__(self, name, children=()):
        self.name, self.children = name, list(children)
    def add(self, node: Node): self.children.append(node); return self
    def size(self): return sum(c.size() for c in self.children)
    def show(self, indent=0):
        lines = [" " * indent + self.name + "/"]
        lines += [c.show(indent + 2) for c in self.children]
        return "\n".join(lines)

root = Directory("src", [File("main.py", 120)])
root.add(Directory("lib", [File("util.py", 300), File("io.py", 80)]))

print(root.show())
print(root.size())   # 500 ─ 呼び出し側は葉か枝かを気にしない
