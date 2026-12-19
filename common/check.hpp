// Khung test tối giản, đủ dùng cho các bài tập. Bạn không cần sửa file này.
#pragma once

#include <cstring>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace mini {

struct NotImplemented : std::logic_error {
    using std::logic_error::logic_error;
};
struct RequireFailed : std::exception {};

struct TestCase {
    const char* name;
    void (*fn)();
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}
inline int& failures() {
    static int count = 0;
    return count;
}

struct Registrar {
    Registrar(const char* name, void (*fn)()) { registry().push_back({name, fn}); }
};

inline bool check(bool ok, const char* expr, const char* file, int line) {
    if (!ok) {
        ++failures();
        std::cout << "    " << file << ':' << line << ": CHECK failed: " << expr << '\n';
    }
    return ok;
}

template <class A, class B>
void check_eq(const A& a, const B& b, const char* expr, const char* file, int line) {
    if (!check(a == b, expr, file, line)) {
        std::cout << "        left = " << a << ", right = " << b << '\n';
    }
}

// argv[1] (tuỳ chọn): chỉ chạy các test có tên chứa chuỗi này.
inline int run_all(int argc, char** argv) {
    int run = 0;
    int failed = 0;
    for (const auto& t : registry()) {
        if (argc > 1 && std::strstr(t.name, argv[1]) == nullptr) continue;
        ++run;
        const int before = failures();
        std::cout << "[ RUN  ] " << t.name << std::endl;
        bool todo = false;
        try {
            t.fn();
        } catch (const NotImplemented& e) {
            todo = true;
            ++failures();
            std::cout << "    not implemented: " << e.what() << '\n';
        } catch (const RequireFailed&) {
        } catch (const std::exception& e) {
            ++failures();
            std::cout << "    unexpected exception: " << e.what() << '\n';
        } catch (...) {
            ++failures();
            std::cout << "    unexpected exception of unknown type\n";
        }
        const bool ok = failures() == before;
        if (!ok) ++failed;
        std::cout << (ok ? "[  OK  ] " : todo ? "[ TODO ] " : "[ FAIL ] ") << t.name << std::endl;
    }
    std::cout << "\n" << (run - failed) << "/" << run << " passed\n";
    return (failed == 0 && run > 0) ? 0 : 1;
}

}  // namespace mini

#define MINI_STR2(x) #x
#define MINI_STR(x) MINI_STR2(x)

// Đánh dấu chỗ bạn cần viết code.
#define TODO() throw ::mini::NotImplemented(__FILE__ ":" MINI_STR(__LINE__))

#define TEST(name)                                          \
    static void name();                                     \
    static const ::mini::Registrar reg_##name{#name, name}; \
    static void name()

#define CHECK(...) \
    ::mini::check(static_cast<bool>(__VA_ARGS__), #__VA_ARGS__, __FILE__, __LINE__)
#define CHECK_EQ(a, b) ::mini::check_eq((a), (b), #a " == " #b, __FILE__, __LINE__)
// Như CHECK nhưng dừng test ngay khi sai.
#define REQUIRE(...)                                            \
    do {                                                        \
        if (!CHECK(__VA_ARGS__)) throw ::mini::RequireFailed{}; \
    } while (false)
#define CHECK_THROWS_AS(expr, type)                                         \
    do {                                                                    \
        bool caught_ = false;                                               \
        try {                                                               \
            (void)(expr);                                                   \
        } catch (const type&) {                                             \
            caught_ = true;                                                 \
        }                                                                   \
        ::mini::check(caught_, #expr " throws " #type, __FILE__, __LINE__); \
    } while (false)

#define MINI_TEST_MAIN() \
    int main(int argc, char** argv) { return ::mini::run_all(argc, argv); }
