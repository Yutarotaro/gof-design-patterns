from abc import ABC, abstractmethod

class Button(ABC):
    @abstractmethod
    def render(self) -> str: ...

class Checkbox(ABC):
    @abstractmethod
    def render(self) -> str: ...

class MacButton(Button):
    def render(self): return "( OK )"

class MacCheckbox(Checkbox):
    def render(self): return "[x]"

class WinButton(Button):
    def render(self): return "[ OK ]"

class WinCheckbox(Checkbox):
    def render(self): return "(v)"

class GuiFactory(ABC):            # 一族まるごとを作る役
    @abstractmethod
    def button(self) -> Button: ...
    @abstractmethod
    def checkbox(self) -> Checkbox: ...

class MacFactory(GuiFactory):
    def button(self): return MacButton()
    def checkbox(self): return MacCheckbox()

class WinFactory(GuiFactory):
    def button(self): return WinButton()
    def checkbox(self): return WinCheckbox()

def build_form(f: GuiFactory) -> str:
    # 具象クラス名がこの関数に一切出てこないのが本質
    return f"{f.button().render()} {f.checkbox().render()}"

print(build_form(MacFactory()))   # ( OK ) [x]
print(build_form(WinFactory()))   # [ OK ] (v)
