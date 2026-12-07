#include <iostream>
#include <vector>
using namespace std;

// 1. 定义结构体 Student（学号、成绩、等级三个成员）

struct Student {
  int number;
  float grade;
  char level;
};

// 2. void assignGrade(Student& s)：用 if-else 链定等级并写回成员，规则 >=90
// A、>=80 B、>=70 C、>=60 D、其余 F。

void assign(Student &s) {
  if (s.grade >= 90) {
    s.level = 'A';
  } else if (s.grade >= 80) {
    s.level = 'B';
  } else if (s.grade >= 70) {
    s.level = 'C';
  } else if (s.grade >= 60) {
    s.level = 'D';
  } else {
    s.level = 'F';
  }
}

// 3. double average(const Student* s, int n)：用 const 指针传数组，返回平均分。

double average(const vector<Student> &s) {
  double sum = 0;
  for (auto &i : s) {
    sum += i.grade;
  }
  return sum / s.size();
}

// 4. const Student& best(const Student* s, int n)：返回最高分学生的 const
// 引用。

const Student &best(const vector<Student> &s, Student &max) {
  for (auto &i : s) {
    if (i.grade > max.grade) {
      max = i;
    }
  }
  return max;
}

// 5. void swapStu(Student&, Student&) 与 void sortDesc(Student*,
// int)：冒泡降序，交换只准调 swapStu。

void swapStu(vector<Student> &s) {
  for (decltype(s.size()) i = 0; i < s.size(); i++) {
    for (decltype(s.size()) j = 0; j < s.size() - 1 - i; j++) {
      if (s[j].grade < s[j + 1].grade) {
        Student temp = s[j];
        s[j] = s[j + 1];
        s[j + 1] = temp;
      }
    }
  }
}

// 6. main 遍历数组打印表格（数组能直接用范围 for 就用范围 for）；等级用 switch
// 输出评语（A优秀 B良好 C中等 D及格 F不及格），评语另起一行。

int main() {
  int N;

  cin >> N;

  vector<Student> s(N);

  for (int i = 0; i < N; i++) {
    cin >> s[i].number >> s[i].grade;
  }
  for (int i = 0; i < N; i++) {
    assign(s[i]);
  }
  swapStu(s);
  cout << "学号    成绩    等级" << endl;
  for (auto &i : s) {
    cout << i.number << "    " << i.grade << "    " << i.level << endl;
  }
  cout << "平均分 " << average(s) << "    最高分 " << best(s, s[0]).number
       << "    " << best(s, s[0]).grade << " (" << best(s, s[0]).level << ")"
       << endl;
  cout << "sizeof(Student)=" << sizeof(Student)
       << "  sizeof(int)=" << sizeof(int)
       << "  sizeof(double)=" << sizeof(double)
       << "  sizeof(int*)=" << sizeof(int *);
  return 0;
}