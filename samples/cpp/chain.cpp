#include <memory>
#include <optional>
#include <string>
#include <iostream>

struct Request { std::string user; int hits = 0; };

class Handler {
public:
    virtual ~Handler() = default;

    Handler* then(std::unique_ptr<Handler> nxt) {
        Handler* raw = nxt.get();
        next_ = std::move(nxt);
        return raw;                                 // 連結しやすいよう次を返す
    }

    std::string handle(const Request& r) const {
        if (auto res = tryHandle(r)) return *res;
        if (!next_) return "誰も処理できなかった";
        return next_->handle(r);
    }
protected:
    virtual std::optional<std::string> tryHandle(const Request&) const = 0;
private:
    std::unique_ptr<Handler> next_;
};

struct AuthHandler : Handler {
    std::optional<std::string> tryHandle(const Request& r) const override {
        if (r.user.empty()) return "401 未認証";
        return std::nullopt;
    }
};
struct RateLimitHandler : Handler {
    std::optional<std::string> tryHandle(const Request& r) const override {
        if (r.hits > 100) return "429 too many requests";
        return std::nullopt;
    }
};
struct AppHandler : Handler {
    std::optional<std::string> tryHandle(const Request& r) const override {
        return "200 OK for " + r.user;
    }
};

int main() {
    AuthHandler chain;
    chain.then(std::make_unique<RateLimitHandler>())
         ->then(std::make_unique<AppHandler>());

    std::cout << chain.handle({"", 0}) << "\n";
    std::cout << chain.handle({"yu", 5}) << "\n";
}
