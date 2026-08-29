#include <functional>
#include <map>
#include <string>
#include <iostream>

class Stock {
public:
    using Observer = std::function<void(const std::string&, double)>;

    Stock(std::string symbol, double price)
        : symbol_(std::move(symbol)), price_(price) {}

    int subscribe(Observer o) {
        observers_[++nextId_] = std::move(o);
        return nextId_;                       // 解除用のトークンを返す
    }
    void unsubscribe(int id) { observers_.erase(id); }

    void setPrice(double v) {
        if (v == price_) return;              // 変化がないときは通知しない
        price_ = v;
        for (auto& [id, obs] : observers_) obs(symbol_, price_);
    }
private:
    std::string symbol_;
    double price_;
    std::map<int, Observer> observers_;
    int nextId_ = 0;
};

int main() {
    Stock s("ACME", 180.0);
    int logId = s.subscribe([](const std::string& sym, double p) {
        std::cout << "  log: " << sym << " = " << p << "\n";
    });
    s.subscribe([](const std::string& sym, double p) {
        if (p > 200) std::cout << "  alert: " << sym << " が 200 を超えた\n";
    });

    s.setPrice(210.0);
    s.unsubscribe(logId);
    s.setPrice(190.0);
}
