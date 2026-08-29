#include <memory>
#include <string>
#include <iostream>

struct Source {
    virtual ~Source() = default;
    virtual std::string write(const std::string& data) const = 0;
};

struct FileSource : Source {
    std::string write(const std::string& data) const override { return data; }
};

class SourceDecorator : public Source {          // 包む側の土台
public:
    explicit SourceDecorator(std::unique_ptr<Source> w) : wrapped_(std::move(w)) {}
protected:
    std::unique_ptr<Source> wrapped_;
};

struct Compressed : SourceDecorator {
    using SourceDecorator::SourceDecorator;
    std::string write(const std::string& d) const override {
        return "gz(" + wrapped_->write(d) + ")";
    }
};

struct Encrypted : SourceDecorator {
    using SourceDecorator::SourceDecorator;
    std::string write(const std::string& d) const override {
        return "aes(" + wrapped_->write(d) + ")";
    }
};

int main() {
    std::unique_ptr<Source> s =
        std::make_unique<Encrypted>(
            std::make_unique<Compressed>(
                std::make_unique<FileSource>()));
    std::cout << s->write("hello") << "\n";     // aes(gz(hello))
}
