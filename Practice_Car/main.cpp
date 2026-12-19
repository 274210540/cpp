#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>


using namespace std;

// 汽车基本信息
struct CarInfo {
  string brand;
  string model;
  string num_id;
  int max_speed;
  double max_volume;
};

// 发动机：只负责管理发动机自身的状态和转速
class Car_Engine {
public:
  Car_Engine() = default;

  bool SwitchOn() {
    if (is_on)
      return false;

    is_on = true;
    rpm = idle_rpm;
    return true;
  }

  bool SwitchOff() {
    if (!is_on)
      return false;

    is_on = false;
    rpm = 0;
    return true;
  }

  bool isRunning() const { return is_on; }

  int getRPM() const { return rpm; }

  void setRPM(int new_rpm) {
    if (!is_on) {
      rpm = 0;
      return;
    }

    // 简化模拟：发动机启动后，转速最低为怠速，最高为 5000
    rpm = max(idle_rpm, min(new_rpm, max_rpm));
  }

private:
  bool is_on = false;
  int rpm = 0;
  const int idle_rpm = 800;
  const int max_rpm = 5000;
};

// 油箱：只负责管理燃油容量和剩余油量
class Car_Volume {
public:
  Car_Volume() = default;

  explicit Car_Volume(double capacity)
      : max_volume(capacity), volume(capacity) {}

  bool Refuel(double amount) {
    if (amount <= 0 || volume + amount > max_volume)
      return false;

    volume += amount;
    return true;
  }

  bool Consume(double amount) {
    if (amount < 0 || amount > volume)
      return false;

    volume -= amount;
    if (volume < 0)
      volume = 0;

    return true;
  }

  double getVolume() const { return volume; }

  double getMaxVolume() const { return max_volume; }

private:
  double max_volume = 0;
  double volume = 0;
};

// 变速箱：只负责管理当前挡位
class Car_SpeedBox {
public:
  bool ChangeGear(int new_gear) {
    if (new_gear < 0 || new_gear > max_gear)
      return false;

    gear = new_gear;
    return true;
  }

  int getGear() const { return gear; }

private:
  int gear = 0; // 0 为空挡
  static constexpr int max_gear = 5;
};

// 仪表盘：只负责记录里程和显示仪表信息
class Car_Pannel {
public:
  void AddDistance(double distance) {
    if (distance > 0)
      total_distance += distance;
  }

  double getDistance() const { return total_distance; }

  void Display(int speed, int gear, int rpm, double fuel) const {
    cout << "\n========== 仪表盘 ==========\n";
    cout << "当前速度：" << speed << " km/h\n";
    cout << "当前挡位：" << gear << '\n';
    cout << "发动机转速：" << rpm << " rpm\n";
    cout << "剩余油量：" << fixed << setprecision(2) << fuel << " L\n";
    cout << "累计里程：" << total_distance << " km\n";
    cout << "============================\n";
  }

private:
  double total_distance = 0;
};

// 汽车：组合各个部分，并负责协调整体运行
class Car {
public:
  Car() = default;

  explicit Car(const CarInfo &info)
      : car_info(info), car_volume(info.max_volume) {}

  // 返回基本信息的只读引用，避免不必要的复制，也不允许外部修改
  const CarInfo &getInfo() const { return car_info; }

  int getSpeed() const { return current_speed; }

  bool Start() {
    if (engine.isRunning()) {
      cout << "发动机已经启动。\n";
      return false;
    }

    if (current_speed != 0) {
      cout << "汽车尚未停止，不能启动。\n";
      return false;
    }

    if (gearbox.getGear() != 0) {
      cout << "请先挂入空挡。\n";
      return false;
    }

    if (car_volume.getVolume() <= 0) {
      cout << "燃油不足，无法启动。\n";
      return false;
    }

    engine.SwitchOn();
    cout << "汽车启动成功，发动机处于怠速状态。\n";
    return true;
  }

  bool Stop() {
    if (!engine.isRunning()) {
      cout << "发动机已经关闭。\n";
      return false;
    }

    if (current_speed != 0) {
      cout << "汽车尚未停止，不能关闭发动机。\n";
      return false;
    }

    engine.SwitchOff();
    gearbox.ChangeGear(0);
    cout << "发动机已关闭，变速箱已回到空挡。\n";
    return true;
  }

  bool ChangeGear(int new_gear) {
    if (!engine.isRunning()) {
      cout << "发动机未启动，不能换挡。\n";
      return false;
    }

    if (current_speed != 0) {
      cout << "本练习设定：汽车停止后才能换挡。\n";
      return false;
    }

    if (!gearbox.ChangeGear(new_gear)) {
      cout << "挡位无效，请选择 0～5 挡。\n";
      return false;
    }

    cout << "换挡成功，当前挡位：" << gearbox.getGear() << '\n';
    return true;
  }

  bool SpeedUp() {
    if (!engine.isRunning()) {
      cout << "发动机未启动，不能加速。\n";
      return false;
    }

    if (gearbox.getGear() == 0) {
      cout << "当前为空挡，不能加速。\n";
      return false;
    }

    if (car_volume.getVolume() <= 0) {
      cout << "燃油不足，不能加速。\n";
      return false;
    }

    if (current_speed >= car_info.max_speed) {
      cout << "已经达到最高速度。\n";
      return false;
    }

    current_speed = min(current_speed + 10, car_info.max_speed);
    UpdateEngineRPM();
    cout << "加速成功，当前速度：" << current_speed << " km/h\n";
    return true;
  }

  bool SpeedDown() {
    if (current_speed <= 0) {
      cout << "汽车已经停止。\n";
      return false;
    }

    current_speed = max(0, current_speed - 10);
    UpdateEngineRPM();
    cout << "减速成功，当前速度：" << current_speed << " km/h\n";
    return true;
  }

  // minutes 为行驶时间，单位为分钟
  bool Drive(double minutes) {
    if (!engine.isRunning()) {
      cout << "发动机未启动，不能行驶。\n";
      return false;
    }

    if (gearbox.getGear() == 0) {
      cout << "当前为空挡，不能行驶。\n";
      return false;
    }

    if (current_speed <= 0) {
      cout << "当前速度为 0，请先加速。\n";
      return false;
    }

    if (minutes <= 0) {
      cout << "行驶时间必须大于 0。\n";
      return false;
    }

    // 简化规则：每行驶 1 km 消耗 0.08 L 燃油
    const double requested_distance = current_speed * minutes / 60.0;
    const double fuel_rate = 0.08;
    const double possible_distance = car_volume.getVolume() / fuel_rate;

    const double actual_distance = min(requested_distance, possible_distance);

    const double fuel_used = actual_distance * fuel_rate;
    car_volume.Consume(fuel_used);
    pannel.AddDistance(actual_distance);

    cout << fixed << setprecision(2) << "本次行驶 " << actual_distance
         << " km，"
         << "消耗燃油 " << fuel_used << " L。\n";

    if (actual_distance < requested_distance) {
      current_speed = 0;
      engine.SwitchOff();
      gearbox.ChangeGear(0);
      cout << "燃油耗尽，汽车已停止，发动机已关闭。\n";
    }

    return true;
  }

  bool Refuel(double amount) {
    if (engine.isRunning()) {
      cout << "请先关闭发动机再加油。\n";
      return false;
    }

    if (current_speed != 0) {
      cout << "汽车未停止，不能加油。\n";
      return false;
    }

    if (!car_volume.Refuel(amount)) {
      cout << "加油失败：加油量无效或超过油箱容量。\n";
      return false;
    }

    cout << "加油成功，当前油量：" << fixed << setprecision(2)
         << car_volume.getVolume() << " L\n";
    return true;
  }

  void ShowInfo() const {
    cout << "\n========== 汽车基本信息 ==========\n";
    cout << "品牌：" << car_info.brand << '\n';
    cout << "型号：" << car_info.model << '\n';
    cout << "车牌号：" << car_info.num_id << '\n';
    cout << "最高速度：" << car_info.max_speed << " km/h\n";
    cout << "油箱容量：" << car_info.max_volume << " L\n";

    cout << "\n========== 当前运行状态 ==========\n";
    cout << "发动机状态：" << (engine.isRunning() ? "已启动" : "已关闭")
         << '\n';
    cout << "汽车状态："
         << (current_speed > 0    ? "行驶中"
             : engine.isRunning() ? "已启动、静止"
                                  : "已关闭")
         << '\n';

    pannel.Display(current_speed, gearbox.getGear(), engine.getRPM(),
                   car_volume.getVolume());
  }

private:
  void UpdateEngineRPM() {
    if (!engine.isRunning()) {
      engine.setRPM(0);
      return;
    }

    if (current_speed == 0) {
      engine.setRPM(800);
      return;
    }

    // 简化模拟：速度越高、挡位越低，发动机转速越高
    const int gear = max(1, gearbox.getGear());
    const int rpm = 800 + current_speed * 35 / gear;
    engine.setRPM(rpm);
  }

  CarInfo car_info;
  Car_Engine engine;
  Car_Volume car_volume;
  Car_SpeedBox gearbox;
  Car_Pannel pannel;
  int current_speed = 0;
};

void ShowMenu() {
  cout << "\n========== 汽车管理系统 ==========\n"
       << "1. 启动汽车\n"
       << "2. 关闭发动机\n"
       << "3. 加速\n"
       << "4. 减速\n"
       << "5. 换挡\n"
       << "6. 行驶\n"
       << "7. 加油\n"
       << "8. 查看汽车信息\n"
       << "0. 退出\n"
       << "请选择：";
}

int main() {
  CarInfo info{"Toyota", "Camry", "A12345", 200, 60.0};

  Car car(info);

  int choice = -1;

  while (choice != 0) {
    ShowMenu();

    if (!(cin >> choice)) {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "输入无效，请输入数字。\n";
      continue;
    }

    switch (choice) {
    case 1:
      car.Start();
      break;

    case 2:
      car.Stop();
      break;

    case 3:
      car.SpeedUp();
      break;

    case 4:
      car.SpeedDown();
      break;

    case 5: {
      int gear;
      cout << "请输入目标挡位（0～5）：";
      cin >> gear;
      car.ChangeGear(gear);
      break;
    }

    case 6: {
      double minutes;
      cout << "请输入行驶时间（分钟）：";
      cin >> minutes;
      car.Drive(minutes);
      break;
    }

    case 7: {
      double amount;
      cout << "请输入加油量（L）：";
      cin >> amount;
      car.Refuel(amount);
      break;
    }

    case 8:
      car.ShowInfo();
      break;

    case 0:
      cout << "退出汽车管理系统。\n";
      break;

    default:
      cout << "没有这个选项，请重新选择。\n";
      break;
    }
  }

  return 0;
}
