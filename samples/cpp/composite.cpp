#include <memory>
#include <numeric>
#include <string>
#include <vector>
#include <iostream>

struct Node {
    virtual ~Node() = default;
    virtual int size() const = 0;
    virtual std::string show(int indent = 0) const = 0;
};

class File : public Node {                       // 葉
public:
    File(std::string name, int size) : name_(std::move(name)), size_(size) {}
    int size() const override { return size_; }
    std::string show(int indent) const override {
        return std::string(indent, ' ') + name_ + "\n";
    }
private:
    std::string name_; int size_;
};

class Directory : public Node {                  // 枝
public:
    explicit Directory(std::string name) : name_(std::move(name)) {}
    void add(std::unique_ptr<Node> n) { children_.push_back(std::move(n)); }

    int size() const override {
        return std::accumulate(children_.begin(), children_.end(), 0,
            [](int acc, const std::unique_ptr<Node>& c) { return acc + c->size(); });
    }
    std::string show(int indent) const override {
        std::string s = std::string(indent, ' ') + name_ + "/\n";
        for (const auto& c : children_) s += c->show(indent + 2);
        return s;
    }
private:
    std::string name_;
    std::vector<std::unique_ptr<Node>> children_;
};

int main() {
    Directory root("src");
    root.add(std::make_unique<File>("main.cpp", 120));
    auto lib = std::make_unique<Directory>("lib");
    lib->add(std::make_unique<File>("util.cpp", 380));
    root.add(std::move(lib));

    std::cout << root.show(0) << root.size() << "\n";   // 500
}
