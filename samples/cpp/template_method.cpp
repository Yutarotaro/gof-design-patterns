#include <string>
#include <vector>
#include <iostream>

struct Row { std::string month; int amount; };

class Report {
public:
    virtual ~Report() = default;

    // テンプレートメソッド。非仮想なので派生は流れを変えられない
    std::string generate() const {
        auto rows = fetch();
        rows = transform(std::move(rows));
        return format(rows);
    }
protected:
    virtual std::vector<Row> fetch() const = 0;
    virtual std::string format(const std::vector<Row>&) const = 0;

    virtual std::vector<Row> transform(std::vector<Row> rows) const {   // 任意のフック
        return rows;
    }
};

class SalesCsv : public Report {
protected:
    std::vector<Row> fetch() const override { return {{"01", 120}, {"02", 0}}; }

    std::vector<Row> transform(std::vector<Row> rows) const override {
        std::vector<Row> out;
        for (auto& r : rows) if (r.amount > 0) out.push_back(r);
        return out;
    }
    std::string format(const std::vector<Row>& rows) const override {
        std::string s;
        for (const auto& r : rows) s += r.month + "," + std::to_string(r.amount) + "\n";
        return s;
    }
};

int main() { std::cout << SalesCsv().generate(); }   // 01,120
