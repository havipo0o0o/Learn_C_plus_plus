#include <type_traits>

#include "string.hpp"

static bool same(const String& s, const char* expected) {
    return s.size() == std::strlen(expected) && std::strcmp(s.c_str(), expected) == 0;
}

TEST(construct) {
    CHECK(same(String{}, ""));
    CHECK(same(String{""}, ""));
    CHECK(same(String{"hello"}, "hello"));
}

TEST(copy_is_deep) {
    String a{"hello"};
    String b = a;
    b[0] = 'J';
    CHECK(same(a, "hello"));
    CHECK(same(b, "Jello"));
}

TEST(copy_assign) {
    String a{"hello"};
    String b{"a much longer string than the other"};
    b = a;
    CHECK(same(b, "hello"));
    b[0] = 'J';
    CHECK(same(a, "hello"));
    String& alias = b;
    b = alias;
    CHECK(same(b, "Jello"));
}

TEST(move_steals_buffer) {
    String a{"hello"};
    const char* buf = a.c_str();
    String b = std::move(a);
    CHECK(b.c_str() == buf);
    CHECK(same(b, "hello"));
    CHECK(same(a, ""));
    a += String{"again"};
    CHECK(same(a, "again"));
}

TEST(move_assign) {
    String a{"hello"};
    String b{"old"};
    const char* buf = a.c_str();
    b = std::move(a);
    CHECK(b.c_str() == buf);
    CHECK(same(b, "hello"));
    a = String{"reused"};
    CHECK(same(a, "reused"));
    String& alias = b;
    b = std::move(alias);
    CHECK_EQ(std::strlen(b.c_str()), b.size());  // sau self-move, object chỉ cần còn hợp lệ
}

TEST(moves_are_noexcept) {
    CHECK(std::is_nothrow_move_constructible_v<String>);
    CHECK(std::is_nothrow_move_assignable_v<String>);
}

TEST(append) {
    String a{"foo"};
    a += String{"bar"};
    CHECK(same(a, "foobar"));
    a += a;
    CHECK(same(a, "foobarfoobar"));
    a += String{};
    CHECK(same(a, "foobarfoobar"));
}

TEST(equality) {
    CHECK(String{"a"} == String{"a"});
    CHECK(String{"a"} != String{"b"});
    CHECK(String{"a"} != String{"ab"});
    CHECK(String{} == String{""});
}

MINI_TEST_MAIN()
