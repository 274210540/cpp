#include <iostream>
#include <stdexcept>
using namespace std;

int main() {
  int x, y;
  cout << "请输入两个整数: ";
  if (!(cin >> x >> y)) {
    cerr << "输入无效，请输入两个整数" << endl;
    return 1;
  }

  try {
    if (y == 0) {
      throw runtime_error("除数不能为 0");
    }
    cout << "结果: " << static_cast<double>(x) / y << endl;
  } catch (const runtime_error &e) {
    cerr << "错误: " << e.what() << endl;
    return 1;
  }

  return 0;
}
