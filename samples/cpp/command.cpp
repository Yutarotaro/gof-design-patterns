#include <memory>
#include <string>
#include <vector>
#include <iostream>

struct Command {
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
};

struct Document { std::string text; };

class AppendText : public Command {
public:
    AppendText(Document& doc, std::string s) : doc_(doc), s_(std::move(s)) {}
    void execute() override { doc_.text += s_; }
    void undo()    override { doc_.text.erase(doc_.text.size() - s_.size()); }
private:
    Document& doc_;
    std::string s_;
};

class Invoker {                         // 履歴を持つのは呼び出し役の仕事
public:
    void run(std::unique_ptr<Command> c) {
        c->execute();
        history_.push_back(std::move(c));
    }
    void undo() {
        if (history_.empty()) return;
        history_.back()->undo();
        history_.pop_back();
    }
private:
    std::vector<std::unique_ptr<Command>> history_;
};

int main() {
    Document doc; Invoker inv;
    inv.run(std::make_unique<AppendText>(doc, "Hello"));
    inv.run(std::make_unique<AppendText>(doc, ", world"));
    std::cout << doc.text << "\n";      // Hello, world
    inv.undo();
    std::cout << doc.text << "\n";      // Hello
}
