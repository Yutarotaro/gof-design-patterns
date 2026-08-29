from abc import ABC, abstractmethod

class Command(ABC):
    @abstractmethod
    def execute(self) -> None: ...
    @abstractmethod
    def undo(self) -> None: ...

class Document:
    def __init__(self): self.text = ""

class AppendText(Command):
    def __init__(self, doc: Document, s: str):
        self.doc, self.s = doc, s
    def execute(self): self.doc.text += self.s
    def undo(self):    self.doc.text = self.doc.text[:-len(self.s)]

class Invoker:                          # 履歴を持つのは呼び出し役の仕事
    def __init__(self): self.history: list[Command] = []
    def run(self, cmd: Command):
        cmd.execute()
        self.history.append(cmd)
    def undo(self):
        if self.history:
            self.history.pop().undo()

doc, inv = Document(), Invoker()
inv.run(AppendText(doc, "Hello"))
inv.run(AppendText(doc, ", world"))
print(doc.text)   # Hello, world
inv.undo()
print(doc.text)   # Hello
