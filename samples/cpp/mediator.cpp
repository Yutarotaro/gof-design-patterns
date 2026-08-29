#include <string>
#include <iostream>

class Widget;

struct Mediator {                       // 仲介役のインタフェース
    virtual ~Mediator() = default;
    virtual void changed(Widget* sender) = 0;
};

class Widget {
public:
    Widget(Mediator* m, std::string name) : mediator_(m), name_(std::move(name)) {}
    virtual ~Widget() = default;
protected:
    Mediator* mediator_;                // 他の部品ではなく仲介役だけを知る
    std::string name_;
};

class TextBox : public Widget {
public:
    using Widget::Widget;
    void typeIn(std::string s) { text = std::move(s); mediator_->changed(this); }
    std::string text;
};

class Button : public Widget {
public:
    using Widget::Widget;
    bool enabled = true;
};

class Dialog : public Mediator {        // 関係のルールはここだけにある
public:
    Dialog() : login(this, "login"), password(this, "password"), submit(this, "submit") {
        submit.enabled = false;
    }
    void changed(Widget* sender) override {
        if (sender == &login || sender == &password) {
            submit.enabled = !login.text.empty() && !password.text.empty();
            std::cout << "submit.enabled = " << submit.enabled << "\n";
        }
    }
    TextBox login, password;
    Button  submit;
};

int main() {
    Dialog d;
    d.login.typeIn("yu");         // 0
    d.password.typeIn("secret");  // 1
}
