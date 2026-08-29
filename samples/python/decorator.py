from abc import ABC, abstractmethod

class Source(ABC):
    @abstractmethod
    def write(self, data: str) -> str: ...

class FileSource(Source):
    def write(self, data): return data

class SourceDecorator(Source):        # 包む側の土台
    def __init__(self, wrapped: Source):
        self._wrapped = wrapped

class Compressed(SourceDecorator):
    def write(self, data):
        return f"gz({self._wrapped.write(data)})"

class Encrypted(SourceDecorator):
    def write(self, data):
        return f"aes({self._wrapped.write(data)})"

s: Source = Encrypted(Compressed(FileSource()))
print(s.write("hello"))          # aes(gz(hello)) ─ 順序は入れ替え自由

# Python では関数デコレータが同じ発想の言語機能になっている
def logged(fn):
    def wrapper(*a, **kw):
        print("call", fn.__name__)
        return fn(*a, **kw)
    return wrapper
