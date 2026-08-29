#include <map>
#include <memory>
#include <string>
#include <iostream>

using Context = std::map<std::string, bool>;

struct Expr {
    virtual ~Expr() = default;
    virtual bool eval(const Context&) const = 0;
};
using ExprPtr = std::unique_ptr<Expr>;

class Var : public Expr {                       // 終端記号
public:
    explicit Var(std::string n) : n_(std::move(n)) {}
    bool eval(const Context& c) const override {
        auto it = c.find(n_);
        return it != c.end() && it->second;
    }
private:
    std::string n_;
};

class And : public Expr {                       // 非終端記号
public:
    And(ExprPtr l, ExprPtr r) : l_(std::move(l)), r_(std::move(r)) {}
    bool eval(const Context& c) const override { return l_->eval(c) && r_->eval(c); }
private:
    ExprPtr l_, r_;
};

class Or : public Expr {
public:
    Or(ExprPtr l, ExprPtr r) : l_(std::move(l)), r_(std::move(r)) {}
    bool eval(const Context& c) const override { return l_->eval(c) || r_->eval(c); }
private:
    ExprPtr l_, r_;
};

class Not : public Expr {
public:
    explicit Not(ExprPtr e) : e_(std::move(e)) {}
    bool eval(const Context& c) const override { return !e_->eval(c); }
private:
    ExprPtr e_;
};

int main() {
    // (admin or owner) and not suspended
    ExprPtr rule = std::make_unique<And>(
        std::make_unique<Or>(std::make_unique<Var>("admin"), std::make_unique<Var>("owner")),
        std::make_unique<Not>(std::make_unique<Var>("suspended")));

    std::cout << rule->eval({{"owner", true}}) << "\n";                    // 1
    std::cout << rule->eval({{"owner", true}, {"suspended", true}}) << "\n"; // 0
}
