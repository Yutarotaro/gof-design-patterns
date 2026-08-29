class Dialog:                          # 仲介役。関係のルールはここだけにある
    def __init__(self):
        self.login = TextBox(self, "login")
        self.password = TextBox(self, "password")
        self.submit = Button(self, "submit")
        self.submit.enabled = False

    def changed(self, sender):
        if sender in (self.login, self.password):
            self.submit.enabled = bool(self.login.text and self.password.text)
            print(f"submit.enabled = {self.submit.enabled}")

class Widget:
    def __init__(self, dialog: Dialog, name: str):
        self.dialog, self.name = dialog, name

class TextBox(Widget):
    text = ""
    def type_in(self, s):
        self.text = s
        self.dialog.changed(self)      # 相手ではなく仲介役に伝える

class Button(Widget):
    enabled = True

d = Dialog()
d.login.type_in("yu")          # submit.enabled = False
d.password.type_in("secret")   # submit.enabled = True
