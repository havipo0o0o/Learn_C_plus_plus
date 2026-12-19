#include <cstdint>
#include <string>
#include <type_traits>

#include "common/tracker.hpp"
#include "vector.hpp"

TEST(push_and_iterate) {
    Vector<int> v;
    CHECK(v.empty());
    for (int i = 0; i < 1000; ++i) v.push_back(i);
    CHECK_EQ(v.size(), std::size_t{1000});
    CHECK(v.capacity() >= v.size());
    int expected = 0;
    for (int x : v) CHECK_EQ(x, expected++);
    CHECK_EQ(expected, 1000);
    CHECK_EQ(v[10], 10);
    CHECK_EQ(v.at(999), 999);
    CHECK_THROWS_AS(v.at(1000), std::out_of_range);
}

TEST(reserve_does_not_construct) {
    Tracker::reset();  // Tracker không có default constructor
    {
        Vector<Tracker> v;
        v.reserve(100);
        CHECK_EQ(Tracker::alive, 0);
        CHECK_EQ(v.size(), std::size_t{0});
        CHECK(v.capacity() >= 100);
        const Tracker* buf = v.data();
        for (int i = 0; i < 100; ++i) v.emplace_back(i);
        CHECK(v.data() == buf);
        CHECK_EQ(Tracker::copies + Tracker::moves, 0);
        v.reserve(1);
        CHECK(v.capacity() >= 100);
    }
    CHECK_EQ(Tracker::alive, 0);
}

TEST(pop_and_clear_destroy_elements) {
    Tracker::reset();
    Vector<Tracker> v;
    for (int i = 0; i < 10; ++i) v.emplace_back(i);
    v.pop_back();
    CHECK_EQ(Tracker::alive, 9);
    CHECK_EQ(v.size(), std::size_t{9});
    const std::size_t cap = v.capacity();
    v.clear();
    CHECK_EQ(Tracker::alive, 0);
    CHECK_EQ(v.capacity(), cap);
}

TEST(growth_is_amortized_and_uses_move) {
    Tracker::reset();
    Vector<Tracker> v;
    int reallocations = 0;
    for (int i = 0; i < 10000; ++i) {
        const std::size_t cap = v.capacity();
        v.push_back(Tracker{i});
        if (v.capacity() != cap) ++reallocations;
    }
    CHECK(reallocations < 50);
    CHECK_EQ(Tracker::copies, 0);
    CHECK_EQ(v[9999].value, 9999);
}

TEST(copy_is_deep) {
    Vector<std::string> a;
    a.push_back("one");
    a.push_back("two");
    Vector<std::string> b = a;
    b[0] = "changed";
    CHECK_EQ(a[0], "one");
    CHECK_EQ(b[1], "two");
    Vector<std::string> c;
    c.push_back("old");
    c = a;
    CHECK_EQ(c.size(), std::size_t{2});
    CHECK_EQ(c[1], "two");
    Vector<std::string>& alias = c;
    c = alias;
    CHECK_EQ(c[1], "two");
}

TEST(move_steals_buffer) {
    Vector<std::string> a;
    a.push_back("one");
    const std::string* buf = a.data();
    Vector<std::string> b = std::move(a);
    CHECK(b.data() == buf);
    CHECK(a.empty());
    a.push_back("reused");
    CHECK_EQ(a[0], "reused");
    a = std::move(b);
    CHECK(a.data() == buf);
    CHECK(std::is_nothrow_move_constructible_v<Vector<int>>);
    CHECK(std::is_nothrow_move_assignable_v<Vector<int>>);
}

TEST(push_back_element_of_itself) {
    const std::string text = "a string long enough to live on the heap";
    Vector<std::string> v;
    v.push_back(text);
    for (int i = 0; i < 100; ++i) v.push_back(v[0]);
    CHECK_EQ(v.size(), std::size_t{101});
    for (const auto& s : v) CHECK_EQ(s, text);
}

// Copy ném exception theo yêu cầu; move không noexcept nên vector phải copy khi cấp phát lại.
struct Fragile {
    static inline int alive = 0;
    static inline int copies_until_throw = -1;
    int value;
    explicit Fragile(int v) : value(v) { ++alive; }
    Fragile(const Fragile& o) : value(o.value) {
        if (copies_until_throw == 0) throw std::runtime_error("copy failed");
        if (copies_until_throw > 0) --copies_until_throw;
        ++alive;
    }
    Fragile(Fragile&& o) : value(o.value) {
        o.value = -1;
        ++alive;
    }
    ~Fragile() { --alive; }
};

TEST(strong_exception_guarantee) {
    Fragile::alive = 0;
    Fragile::copies_until_throw = -1;
    {
        Vector<Fragile> v;
        v.reserve(4);
        const std::size_t cap = v.capacity();
        for (std::size_t i = 0; i < cap; ++i) v.emplace_back(static_cast<int>(i));
        const Fragile* buf = v.data();

        const Fragile extra{99};
        Fragile::copies_until_throw = 2;
        CHECK_THROWS_AS(v.push_back(extra), std::runtime_error);
        Fragile::copies_until_throw = 2;
        CHECK_THROWS_AS(v.reserve(cap * 4), std::runtime_error);
        Fragile::copies_until_throw = 2;
        CHECK_THROWS_AS(Vector<Fragile>(v), std::runtime_error);
        Fragile::copies_until_throw = -1;

        CHECK_EQ(v.size(), cap);
        CHECK_EQ(v.capacity(), cap);
        CHECK(v.data() == buf);
        for (std::size_t i = 0; i < cap; ++i) CHECK_EQ(v[i].value, static_cast<int>(i));
        CHECK_EQ(Fragile::alive, static_cast<int>(cap) + 1);
    }
    CHECK_EQ(Fragile::alive, 0);
}

struct alignas(64) CacheLine {
    int x;
};

TEST(over_aligned_type) {
    Vector<CacheLine> v;
    for (int i = 0; i < 20; ++i) {
        v.push_back(CacheLine{i});
        CHECK(reinterpret_cast<std::uintptr_t>(v.data()) % 64 == 0);
    }
    CHECK_EQ(v[19].x, 19);
}

MINI_TEST_MAIN()
