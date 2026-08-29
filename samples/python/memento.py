class Editor:
    def __init__(self):
        self._text, self._cursor = "", 0

    class _Memento:                       # 中身は Editor しか触れない
        def __init__(self, state): self._state = state

    def save(self) -> "_Memento":
        return Editor._Memento((self._text, self._cursor))

    def restore(self, m: "_Memento"):
        self._text, self._cursor = m._state

    def write(self, s):
        self._text += s
        self._cursor = len(self._text)

    def __str__(self): return f"{self._text!r} cursor={self._cursor}"

editor = Editor()
editor.write("Hello")
snapshot = editor.save()          # 保管者はこれを不透明な値として持つだけ

editor.write(", world")
print(editor)                     # 'Hello, world' cursor=12
editor.restore(snapshot)
print(editor)                     # 'Hello' cursor=5
