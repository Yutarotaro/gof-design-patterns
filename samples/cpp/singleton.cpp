#include <string>
#include <iostream>

class Config {
public:
    // C++11 以降、関数ローカル static の初期化はスレッドセーフだと規格が保証する。
    // いわゆる Meyers Singleton。自前のロックは不要。
    static Config& instance() {
        static Config c;
        return c;
    }

    const std::string& env() const { return env_; }

    Config(const Config&)            = delete;   // コピーと代入を塞ぐのが要点
    Config& operator=(const Config&) = delete;

private:
    Config() : env_("prod") {}
    std::string env_;
};

int main() {
    std::cout << (&Config::instance() == &Config::instance()) << "\n";  // 1
    std::cout << Config::instance().env() << "\n";                      // prod
}
