#include <memory>
#include <string>
#include <iostream>

struct Document {
    virtual ~Document() = default;
    virtual std::string render() const = 0;
};

struct PdfDocument  : Document { std::string render() const override { return "%PDF-1.7 ..."; } };
struct HtmlDocument : Document { std::string render() const override { return "<html>...</html>"; } };

class Exporter {
public:
    virtual ~Exporter() = default;

    std::string exportTo(const std::string& path) const {   // 流れは基底が固定する
        auto doc = createDocument();
        auto body = doc->render();
        return "wrote " + std::to_string(body.size()) + " bytes to " + path;
    }
protected:
    virtual std::unique_ptr<Document> createDocument() const = 0;   // ファクトリメソッド
};

struct PdfExporter : Exporter {
protected:
    std::unique_ptr<Document> createDocument() const override {
        return std::make_unique<PdfDocument>();
    }
};

struct HtmlExporter : Exporter {
protected:
    std::unique_ptr<Document> createDocument() const override {
        return std::make_unique<HtmlDocument>();
    }
};

int main() {
    std::cout << PdfExporter().exportTo("report.pdf") << "\n";
    std::cout << HtmlExporter().exportTo("report.html") << "\n";
}
