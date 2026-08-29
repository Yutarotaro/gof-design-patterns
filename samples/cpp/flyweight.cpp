#include <map>
#include <memory>
#include <string>
#include <iostream>

class Glyph {                                  // 内因的状態のみ（重い・不変）
public:
    Glyph(char c, std::string font) : c_(c), font_(std::move(font)) {}
    std::string draw(int x, int y) const {     // 外因的状態は引数で受け取る
        return std::string(1, c_) + "@(" + std::to_string(x) + "," + std::to_string(y) + ")";
    }
private:
    char c_;
    std::string font_;
    std::string outline_ = "…数KBの字形データ…";
};

class GlyphFactory {                           // 共有プール
public:
    const Glyph& get(char c, const std::string& font) {
        auto key = std::make_pair(c, font);
        auto it = pool_.find(key);
        if (it == pool_.end())
            it = pool_.emplace(key, std::make_unique<Glyph>(c, font)).first;
        return *it->second;
    }
    size_t created() const { return pool_.size(); }
private:
    std::map<std::pair<char, std::string>, std::unique_ptr<Glyph>> pool_;
};

int main() {
    GlyphFactory f;
    for (char c : std::string("banana")) f.get(c, "Mincho");
    std::cout << f.created() << "\n";          // 3
}
