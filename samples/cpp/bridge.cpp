#include <memory>
#include <string>
#include <iostream>

struct Renderer {                                     // 実装側の階層
    virtual ~Renderer() = default;
    virtual std::string circle(int x, int y, int r) const = 0;
};

struct SvgRenderer : Renderer {
    std::string circle(int x, int y, int r) const override {
        return "<circle cx=\"" + std::to_string(x) + "\" r=\"" + std::to_string(r) + "\"/>";
    }
};

struct AsciiRenderer : Renderer {
    std::string circle(int x, int y, int r) const override {
        return "o(r=" + std::to_string(r) + ")";
    }
};

class Shape {                                         // 抽象側の階層
public:
    explicit Shape(std::shared_ptr<Renderer> r) : renderer_(std::move(r)) {}  // 橋
    virtual ~Shape() = default;
    virtual std::string draw() const = 0;
protected:
    std::shared_ptr<Renderer> renderer_;
};

class Circle : public Shape {
public:
    Circle(std::shared_ptr<Renderer> r, int x, int y, int rad)
        : Shape(std::move(r)), x_(x), y_(y), r_(rad) {}
    std::string draw() const override { return renderer_->circle(x_, y_, r_); }
private:
    int x_, y_, r_;
};

int main() {
    std::cout << Circle(std::make_shared<SvgRenderer>(),   5, 5, 3).draw() << "\n";
    std::cout << Circle(std::make_shared<AsciiRenderer>(), 5, 5, 3).draw() << "\n";
}
