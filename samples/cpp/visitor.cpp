#include <string>
#include <vector>
#include <memory>
#include <iostream>

struct Circle; struct Rect;

struct Visitor {
    virtual ~Visitor() = default;
    virtual void visit(const Circle&) = 0;
    virtual void visit(const Rect&)   = 0;
};

struct Shape {
    virtual ~Shape() = default;
    virtual void accept(Visitor&) const = 0;
};

struct Circle : Shape {
    double r;
    explicit Circle(double r) : r(r) {}
    void accept(Visitor& v) const override { v.visit(*this); }   // 二重ディスパッチ
};

struct Rect : Shape {
    double w, h;
    Rect(double w, double h) : w(w), h(h) {}
    void accept(Visitor& v) const override { v.visit(*this); }
};

struct AreaVisitor : Visitor {
    double total = 0;
    void visit(const Circle& c) override { total += 3.14159 * c.r * c.r; }
    void visit(const Rect& r)   override { total += r.w * r.h; }
};

int main() {
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(2));
    shapes.push_back(std::make_unique<Rect>(3, 4));

    AreaVisitor area;
    for (const auto& s : shapes) s->accept(area);
    std::cout << area.total << "\n";     // 24.5664

    // C++17 以降なら std::variant + std::visit で同じことがより簡潔に書ける
}
