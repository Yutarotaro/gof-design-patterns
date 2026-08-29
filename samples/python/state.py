from abc import ABC, abstractmethod

class State(ABC):
    @abstractmethod
    def insert_coin(self, m: "Machine"): ...
    @abstractmethod
    def push(self, m: "Machine"): ...

class Locked(State):
    def insert_coin(self, m):
        print("  カチッ")
        m.state = Unlocked()          # 次の状態は状態自身が決める
    def push(self, m):
        print("  回らない")

class Unlocked(State):
    def insert_coin(self, m):
        print("  投入済み")
    def push(self, m):
        print("  通過")
        m.state = Locked()

class Machine:
    def __init__(self): self.state: State = Locked()
    def insert_coin(self): self.state.insert_coin(self)
    def push(self):        self.state.push(self)

m = Machine()
m.push()         # 回らない
m.insert_coin()  # カチッ
m.push()         # 通過
m.push()         # 回らない
