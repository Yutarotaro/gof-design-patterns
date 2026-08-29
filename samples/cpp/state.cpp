#include <memory>
#include <iostream>

class Machine;

struct State {
    virtual ~State() = default;
    virtual void insertCoin(Machine&) = 0;
    virtual void push(Machine&) = 0;
};

class Machine {
public:
    Machine();
    void insertCoin() { state_->insertCoin(*this); }
    void push()       { state_->push(*this); }
    void setState(std::unique_ptr<State> s) { state_ = std::move(s); }
private:
    std::unique_ptr<State> state_;
};

struct Unlocked;

struct Locked : State {
    void insertCoin(Machine& m) override;
    void push(Machine&) override { std::cout << "  回らない\n"; }
};

struct Unlocked : State {
    void insertCoin(Machine&) override { std::cout << "  投入済み\n"; }
    void push(Machine& m) override {
        std::cout << "  通過\n";
        m.setState(std::make_unique<Locked>());
    }
};

void Locked::insertCoin(Machine& m) {
    std::cout << "  カチッ\n";
    m.setState(std::make_unique<Unlocked>());   // 次の状態は状態自身が決める
}

Machine::Machine() : state_(std::make_unique<Locked>()) {}

int main() {
    Machine m;
    m.push(); m.insertCoin(); m.push(); m.push();
}
