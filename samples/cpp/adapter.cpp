#include <iostream>
#include <memory>

struct TempSensor {                    // こちらが期待する形
    virtual ~TempSensor() = default;
    virtual double celsius() const = 0;
};

class LegacyThermometer {              // 直せない既存コード（華氏を返す）
public:
    double readFahrenheit() const { return 98.6; }
};

class ThermometerAdapter : public TempSensor {
public:
    explicit ThermometerAdapter(LegacyThermometer legacy) : legacy_(legacy) {}
    double celsius() const override {
        return (legacy_.readFahrenheit() - 32.0) * 5.0 / 9.0;
    }
private:
    LegacyThermometer legacy_;         // 継承ではなく合成で包む
};

void report(const TempSensor& s) {
    std::cout << s.celsius() << "C\n";
}

int main() { report(ThermometerAdapter(LegacyThermometer())); }   // 37C
