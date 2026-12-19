#include <type_traits>

#include "common/tracker.hpp"
#include "unique_ptr.hpp"

TEST(destroys_object) {
    Tracker::reset();
    {
        UniquePtr<Tracker> p{new Tracker{5}};
        CHECK_EQ(p->value, 5);
        CHECK_EQ((*p).value, 5);
        CHECK(static_cast<bool>(p));
        CHECK_EQ(Tracker::alive, 1);
    }
    CHECK_EQ(Tracker::alive, 0);
}

TEST(empty) {
    UniquePtr<int> p;
    CHECK(p.get() == nullptr);
    CHECK(!p);
}

TEST(move_transfers_ownership) {
    Tracker::reset();
    {
        UniquePtr<Tracker> a{new Tracker{1}};
        Tracker* raw = a.get();
        UniquePtr<Tracker> b = std::move(a);
        CHECK(b.get() == raw);
        CHECK(a.get() == nullptr);

        UniquePtr<Tracker> c{new Tracker{2}};
        CHECK_EQ(Tracker::alive, 2);
        c = std::move(b);
        CHECK_EQ(Tracker::alive, 1);
        CHECK(c.get() == raw);
        CHECK(b.get() == nullptr);

        UniquePtr<Tracker>& alias = c;
        c = std::move(alias);
        CHECK(c.get() == raw);
    }
    CHECK_EQ(Tracker::alive, 0);
}

TEST(release_and_reset) {
    Tracker::reset();
    UniquePtr<Tracker> p{new Tracker{1}};
    Tracker* raw = p.release();
    CHECK(p.get() == nullptr);
    CHECK_EQ(Tracker::alive, 1);
    p.reset(raw);
    p.reset(new Tracker{2});
    CHECK_EQ(Tracker::alive, 1);
    CHECK_EQ(p->value, 2);
    p.reset();
    CHECK_EQ(Tracker::alive, 0);
}

struct CountingDeleter {
    int* calls = nullptr;
    void operator()(int* p) const {
        ++*calls;
        delete p;
    }
};

TEST(custom_deleter) {
    int calls = 0;
    {
        UniquePtr<int, CountingDeleter> a{new int{1}, CountingDeleter{&calls}};
        UniquePtr<int, CountingDeleter> b = std::move(a);
        CHECK_EQ(calls, 0);
    }
    CHECK_EQ(calls, 1);  // a rỗng nên không được gọi deleter
}

struct Node {
    UniquePtr<Node>* owner;
    bool* owner_was_empty;
    ~Node() { *owner_was_empty = owner->get() == nullptr; }
};

TEST(reset_updates_pointer_before_deleting) {
    bool owner_was_empty = false;
    UniquePtr<Node> p;
    p.reset(new Node{&p, &owner_was_empty});
    p.reset();
    CHECK(owner_was_empty);
}

struct MoveOnly {
    UniquePtr<int> inner;
    explicit MoveOnly(UniquePtr<int> p) : inner(std::move(p)) {}
};

TEST(make_unique_forwards_arguments) {
    auto p = make_unique_ptr<MoveOnly>(make_unique_ptr<int>(9));
    CHECK_EQ(*p->inner, 9);
}

TEST(type_properties) {
    CHECK(!std::is_copy_constructible_v<UniquePtr<int>>);
    CHECK(!std::is_copy_assignable_v<UniquePtr<int>>);
    CHECK(std::is_nothrow_move_constructible_v<UniquePtr<int>>);
    CHECK(std::is_nothrow_move_assignable_v<UniquePtr<int>>);
    CHECK_EQ(sizeof(UniquePtr<int>), sizeof(int*));
}

MINI_TEST_MAIN()
