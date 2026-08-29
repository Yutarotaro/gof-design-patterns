from abc import ABC, abstractmethod

class TempSensor(ABC):                 # こちらが期待する形
    @abstractmethod
    def celsius(self) -> float: ...

class LegacyThermometer:               # 直せない既存コード（華氏を返す）
    def read_fahrenheit(self) -> float:
        return 98.6

class ThermometerAdapter(TempSensor):
    def __init__(self, legacy: LegacyThermometer):
        self._legacy = legacy          # 継承ではなく合成で包む

    def celsius(self) -> float:
        return (self._legacy.read_fahrenheit() - 32) * 5 / 9

def report(sensor: TempSensor) -> str:
    return f"{sensor.celsius():.1f}°C"

print(report(ThermometerAdapter(LegacyThermometer())))   # 37.0°C
