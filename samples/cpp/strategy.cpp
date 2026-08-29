#include <algorithm>
#include <functional>
#include <string>
#include <vector>
#include <iostream>

struct Item { std::string name; int price; double score; };

// std::function を使えば、ラムダも関数ポインタも関数オブジェクトも同じ型で受けられる
using Strategy = std::function<void(std::vector<Item>&)>;

const Strategy byPrice = [](std::vector<Item>& v) {
    std::sort(v.begin(), v.end(), [](const Item& a, const Item& b) { return a.price < b.price; });
};
const Strategy byRelevance = [](std::vector<Item>& v) {
    std::sort(v.begin(), v.end(), [](const Item& a, const Item& b) { return a.score > b.score; });
};

class Catalog {
public:
    explicit Catalog(std::vector<Item> items) : items_(std::move(items)) {}
    std::vector<std::string> list(const Strategy& s) const {
        auto copy = items_;
        s(copy);
        std::vector<std::string> out;
        for (const auto& i : copy) out.push_back(i.name);
        return out;
    }
private:
    std::vector<Item> items_;
};

int main() {
    Catalog c({{"机", 30000, 0.4}, {"椅子", 12000, 0.9}});
    for (const auto& n : c.list(byPrice)) std::cout << n << " ";
    std::cout << "\n";
}
