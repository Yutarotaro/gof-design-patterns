#include <memory>
#include <string>
#include <vector>
#include <iostream>

struct Shape {
    int x = 0, y = 0;
    std::vector<int> dash;
    virtual ~Shape() = default;
    virtual std::unique_ptr<Shape> clone() const = 0;   // 共変な複製インタフェース
    virtual std::string name() const = 0;
};

struct Circle : Shape {
    int r = 1;
    std::unique_ptr<Shape> clone() const override {
        return std::make_unique<Circle>(*this);         // コピーコンストラクタに委ねる
    }
    std::string name() const override { return "Circle"; }
};

int main() {
    Circle tmpl;
    tmpl.x = 10; tmpl.y = 10; tmpl.r = 5; tmpl.dash = {2, 2};

    const Shape& proto = tmpl;      // 具体型を知らない立場から
    auto a = proto.clone();
    a->x = 99;

    std::cout << a->name() << " " << a->x << " " << tmpl.x << "\n";   // Circle 99 10
}
