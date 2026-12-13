#include <iostream>
using namespace std;

class Battery {
public:
  Battery() = default;
  bool getCharge() {
    cout << charge << endl;
    return charge > 0;
  }
  void Cosume() { charge--; }
  void Charge() { charge++; }

private:
  int charge = 100;
};

class Light {
public:
  Light() = default;
  void Switch() { condition = !condition; }
  bool getSwitch() {
    if (condition) {
      cout << "on" << endl;
      return true;
    } else {
      cout << "off" << endl;
      return false;
    }
  }
  bool getBattery() { return battery.getCharge(); }
  void Processing() {
    if (condition) {
      battery.Cosume();
    }
  }

private:
  Battery battery;
  bool condition = false;
};

int main() {
  Light light;
  light.Switch();
  while (light.getSwitch()) {
    light.Processing();
    cout << "battery charge: ";
    bool hasCharge = light.getBattery();
    cout << endl;
    if (!hasCharge) {
      light.Switch();
    }
  }
  light.getSwitch();
  light.getBattery();
  return 0;
}
