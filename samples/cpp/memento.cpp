#include <string>
#include <iostream>

class Editor {
public:
    class Memento {                       // 中身は Editor しか触れない
        friend class Editor;
        Memento(std::string t, size_t c) : text_(std::move(t)), cursor_(c) {}
        std::string text_;
        size_t cursor_;
    };

    Memento save() const { return Memento(text_, cursor_); }
    void restore(const Memento& m) { text_ = m.text_; cursor_ = m.cursor_; }

    void write(const std::string& s) { text_ += s; cursor_ = text_.size(); }
    void print() const { std::cout << text_ << " cursor=" << cursor_ << "\n"; }
private:
    std::string text_;
    size_t cursor_ = 0;
};

int main() {
    Editor e;
    e.write("Hello");
    auto snapshot = e.save();      // 保管者は中身を読めない

    e.write(", world");
    e.print();                     // Hello, world cursor=12
    e.restore(snapshot);
    e.print();                     // Hello cursor=5
}
