#include <optional>
#include <string>
#include <vector>
#include <stdexcept>
#include <iostream>

class Query {                       // 完成品。作りかけの状態を持たない
public:
    Query(std::string table, std::vector<std::string> cols,
          std::vector<std::string> wheres, std::optional<int> limit)
        : table_(std::move(table)), cols_(std::move(cols)),
          wheres_(std::move(wheres)), limit_(limit) {}

    std::string sql() const {
        std::string s = "SELECT ";
        for (size_t i = 0; i < cols_.size(); ++i) s += (i ? ", " : "") + cols_[i];
        s += " FROM " + table_;
        for (size_t i = 0; i < wheres_.size(); ++i) s += (i ? " AND " : " WHERE ") + wheres_[i];
        if (limit_) s += " LIMIT " + std::to_string(*limit_);
        return s;
    }
private:
    std::string table_;
    std::vector<std::string> cols_, wheres_;
    std::optional<int> limit_;
};

class QueryBuilder {
public:
    explicit QueryBuilder(std::string table) : table_(std::move(table)) {}

    QueryBuilder& select(std::string c) { cols_.push_back(std::move(c));   return *this; }
    QueryBuilder& where(std::string c)  { wheres_.push_back(std::move(c)); return *this; }
    QueryBuilder& take(int n)           { limit_ = n;                      return *this; }

    Query build() const {
        if (cols_.empty()) throw std::invalid_argument("列を1つ以上指定してください");
        return Query(table_, cols_, wheres_, limit_);   // 検証は build の一箇所に集める
    }
private:
    std::string table_;
    std::vector<std::string> cols_, wheres_;
    std::optional<int> limit_;
};

int main() {
    auto q = QueryBuilder("orders").select("id").select("total")
                 .where("total > 1000").take(10).build();
    std::cout << q.sql() << "\n";
}
