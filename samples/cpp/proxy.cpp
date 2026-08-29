#include <memory>
#include <string>
#include <iostream>

struct Image {
    virtual ~Image() = default;
    virtual std::string display() = 0;
};

class RealImage : public Image {
public:
    explicit RealImage(std::string path) : path_(std::move(path)) {
        std::cout << "  [load] " << path_ << "\n";    // 高価な処理
    }
    std::string display() override { return "showing " + path_; }
private:
    std::string path_;
};

class LazyImage : public Image {                       // virtual proxy
public:
    explicit LazyImage(std::string path) : path_(std::move(path)) {}
    std::string display() override {
        if (!real_) real_ = std::make_unique<RealImage>(path_);   // 必要になるまで作らない
        return real_->display();
    }
private:
    std::string path_;
    std::unique_ptr<RealImage> real_;
};

int main() {
    LazyImage img("photo0.jpg");
    std::cout << "構築完了 ─ まだ読み込んでいない\n";
    std::cout << img.display() << "\n";
}
