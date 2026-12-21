// Chương trình CỐ Ý có lỗi. Mỗi case là một lỗi bộ nhớ hoặc undefined behavior kinh điển.
//
//   ./scripts/ex.sh ex00_sanitizers 1               (có sanitizer)
//   PRESET=debug ./scripts/ex.sh ex00_sanitizers 1  (không có sanitizer)
//
// Với mỗi case từ 1 đến 6:
//   1. Đọc code, đoán xem lỗi gì và chương trình sẽ in ra gì.
//   2. Chạy bằng preset debug: có crash không, hay vẫn "chạy đúng"?
//   3. Chạy bằng preset asan: đọc báo cáo, tìm dòng gây lỗi và dòng cấp phát.
//   4. Sửa lỗi rồi chạy lại.

#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>
#include <string_view>
#include <vector>
#include<memory>

static void case1() {
    int* a = new int[4]{1, 2, 3, 4};
    int sum = 0;
    for (int i = 0; i < 4; ++i) sum += a[i];
    std::cout << "sum = " << sum << '\n';
    delete[] a;
}

static void case2() {
    std::vector<int> v{1, 2, 3};
    v.reserve(104);
    const int& first = v[0]; // Nếu có & thì biến first sẽ trỏ thằng đến địa chỉ chứa v[0] mà không sao chép giá trị nhé, nghĩa là v[0] mà mất thì first sẽ là dangling pointer
    for (int i = 0; i < 100; ++i) v.push_back(i);
    std::cout << "first = " << first << '\n';
}

static void case3() {
    auto make_name = [] { return std::string("mot chuoi du dai de nam tren heap"); };
    std::string name = make_name();
    std::cout << "name = " << name << '\n';
}

static void case4() {
    auto p = std::make_unique<int>(42);
    std::cout << "p = " << *p << '\n';
    // delete p;
    p = std::make_unique<int>(43);
    std::cout << "p = " << *p << '\n';
    // delete p;
}

static void case5(int x) {
    long long next = (long long) x + 1;
    std::cout << "next > x ? " << (next > (long long) x) << '\n';
}

struct Base {
    virtual ~Base() { std::cout << "~Base\n"; }
};
struct Derived : Base {
    std::vector<int> data = std::vector<int>(1000);
    ~Derived() { std::cout << "~Derived\n"; }
};
struct Child : Derived {
    ~Child() {std::cout<<"~Child\n";}
};

static void case6() {
    Base* b = new Derived;
    delete b;
}

int main(int argc, char** argv) {
    switch (argc > 1 ? std::atoi(argv[1]) : 0) {
        case 1: case1(); break;
        case 2: case2(); break;
        case 3: case3(); break;
        case 4: case4(); break;
        case 5: case5(std::numeric_limits<int>::max()); break;
        case 6: case6(); break;
        default: std::cout << "usage: ex00_sanitizers <1..6>\n"; return 2;
    }
}
