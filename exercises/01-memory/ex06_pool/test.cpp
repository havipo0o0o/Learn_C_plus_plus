#include <cstdint>
#include <cstdlib>
#include <set>
#include <stdexcept>
#include <vector>

#include "common/tracker.hpp"
#include "pool.hpp"

// Đếm số lần gọi operator new để chứng minh create/destroy không cấp phát thêm.
static int g_news = 0;
void* operator new(std::size_t n) {
    ++g_news;
    if (void* p = std::malloc(n)) return p;
    throw std::bad_alloc{};
}
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }

TEST(create_and_destroy) {
    Tracker::reset();
    Pool<Tracker> pool{3};
    CHECK_EQ(pool.capacity(), std::size_t{3});
    CHECK_EQ(pool.available(), std::size_t{3});
    Tracker* a = pool.create(1);
    Tracker* b = pool.create(2);
    CHECK_EQ(a->value, 1);
    CHECK_EQ(b->value, 2);
    CHECK_EQ(Tracker::alive, 2);
    CHECK_EQ(pool.available(), std::size_t{1});
    pool.destroy(a);
    pool.destroy(b);
    pool.destroy(nullptr);
    CHECK_EQ(Tracker::alive, 0);
    CHECK_EQ(pool.available(), std::size_t{3});
}

TEST(exhaustion_throws_bad_alloc) {
    Pool<int> pool{2};
    int* a = pool.create(1);
    int* b = pool.create(2);
    CHECK_THROWS_AS(pool.create(3), std::bad_alloc);
    pool.destroy(a);
    int* c = pool.create(3);
    CHECK_EQ(*b, 2);
    CHECK_EQ(*c, 3);
    pool.destroy(b);
    pool.destroy(c);
}

TEST(zero_capacity) {
    Pool<int> pool{0};
    CHECK_THROWS_AS(pool.create(1), std::bad_alloc);
}

TEST(reuses_last_freed_slot_first) {
    Pool<int> pool{4};
    int* a = pool.create(1);
    int* b = pool.create(2);
    pool.destroy(a);
    pool.destroy(b);
    int* c = pool.create(3);
    int* d = pool.create(4);
    CHECK(c == b);
    CHECK(d == a);
    pool.destroy(c);
    pool.destroy(d);
}

TEST(small_objects_do_not_overlap) {
    Pool<char> pool{100};
    std::vector<char*> ptrs;
    for (char i = 0; i < 100; ++i) ptrs.push_back(pool.create(i));
    char expected = 0;
    for (char* p : ptrs) CHECK(*p == expected++);
    CHECK_EQ(std::set<char*>(ptrs.begin(), ptrs.end()).size(), std::size_t{100});
    for (char* p : ptrs) pool.destroy(p);
}

struct alignas(64) CacheLine {
    int x;
    explicit CacheLine(int v) : x(v) {}
};

TEST(over_aligned_type) {
    Pool<CacheLine> pool{5};
    std::vector<CacheLine*> ptrs;
    for (int i = 0; i < 5; ++i) ptrs.push_back(pool.create(i));
    for (CacheLine* p : ptrs) {
        CHECK(reinterpret_cast<std::uintptr_t>(p) % 64 == 0);
        pool.destroy(p);
    }
}

struct Bomb {
    explicit Bomb(bool explode) {
        if (explode) throw std::runtime_error("boom");
    }
};

TEST(constructor_exception_returns_slot) {
    Pool<Bomb> pool{1};
    CHECK_THROWS_AS(pool.create(true), std::runtime_error);
    CHECK_EQ(pool.available(), std::size_t{1});
    pool.destroy(pool.create(false));
}

TEST(create_does_not_touch_the_heap) {
    Pool<int> pool{64};
    const int before = g_news;
    for (int round = 0; round < 1000; ++round) {
        int* a = pool.create(round);
        int* b = pool.create(round);
        pool.destroy(a);
        pool.destroy(b);
    }
    CHECK_EQ(g_news, before);
}

MINI_TEST_MAIN()
