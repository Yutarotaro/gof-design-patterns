#include <cstddef>
#include <vector>
#include <iostream>

template <typename T>
class RingBuffer {                       // 独自コンテナ
public:
    explicit RingBuffer(std::size_t cap) : data_(cap) {}
    void push(T v) { data_[head_] = std::move(v); head_ = (head_ + 1) % data_.size(); ++n_; }

    class iterator {                     // 最小限の前方イテレータ
    public:
        iterator(const RingBuffer* rb, std::size_t i) : rb_(rb), i_(i) {}
        const T& operator*() const { return rb_->at(i_); }
        iterator& operator++() { ++i_; return *this; }
        bool operator!=(const iterator& o) const { return i_ != o.i_; }
    private:
        const RingBuffer* rb_;
        std::size_t i_;
    };

    iterator begin() const { return {this, 0}; }
    iterator end()   const { return {this, size()}; }

    std::size_t size() const { return n_ < data_.size() ? n_ : data_.size(); }
    const T& at(std::size_t i) const {
        std::size_t start = n_ < data_.size() ? 0 : head_;
        return data_[(start + i) % data_.size()];
    }
private:
    std::vector<T> data_;
    std::size_t head_ = 0, n_ = 0;
};

int main() {
    RingBuffer<int> rb(3);
    for (int i = 1; i <= 5; ++i) rb.push(i);
    for (int v : rb) std::cout << v << " ";   // 3 4 5 ─ 内部構造を知らずに回せる
    std::cout << "\n";
}
