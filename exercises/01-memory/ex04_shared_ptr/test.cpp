#include <type_traits>

#include "common/tracker.hpp"
#include "shared_ptr.hpp"

TEST(empty) {
    SharedPtr<int> p;
    CHECK(p.get() == nullptr);
    CHECK(!p);
    CHECK_EQ(p.use_count(), std::size_t{0});
    SharedPtr<int> q = p;
    CHECK_EQ(q.use_count(), std::size_t{0});
}

TEST(copies_share_ownership) {
    Tracker::reset();
    {
        SharedPtr<Tracker> a{new Tracker{3}};
        CHECK_EQ(a.use_count(), std::size_t{1});
        {
            SharedPtr<Tracker> b = a;
            CHECK_EQ(a.use_count(), std::size_t{2});
            CHECK(a.get() == b.get());
            b->value = 4;
        }
        CHECK_EQ(a.use_count(), std::size_t{1});
        CHECK_EQ((*a).value, 4);
        CHECK_EQ(Tracker::alive, 1);
    }
    CHECK_EQ(Tracker::alive, 0);
}

TEST(assignment) {
    Tracker::reset();
    {
        SharedPtr<Tracker> a{new Tracker{1}};
        SharedPtr<Tracker> b{new Tracker{2}};
        b = a;
        CHECK_EQ(Tracker::alive, 1);
        CHECK_EQ(a.use_count(), std::size_t{2});
        SharedPtr<Tracker>& alias = a;
        a = alias;
        CHECK_EQ(a.use_count(), std::size_t{2});
        b = a;  // hai SharedPtr khác nhau nhưng cùng control block
        CHECK_EQ(a.use_count(), std::size_t{2});
        CHECK_EQ(a->value, 1);
    }
    CHECK_EQ(Tracker::alive, 0);
}

TEST(move_does_not_change_count) {
    Tracker::reset();
    {
        SharedPtr<Tracker> a{new Tracker{1}};
        SharedPtr<Tracker> b = std::move(a);
        CHECK_EQ(b.use_count(), std::size_t{1});
        CHECK(a.get() == nullptr);
        SharedPtr<Tracker> c{new Tracker{2}};
        c = std::move(b);
        CHECK_EQ(c.use_count(), std::size_t{1});
        CHECK_EQ(c->value, 1);
        CHECK_EQ(Tracker::alive, 1);
    }
    CHECK_EQ(Tracker::alive, 0);
    CHECK(std::is_nothrow_move_constructible_v<SharedPtr<int>>);
    CHECK(std::is_nothrow_move_assignable_v<SharedPtr<int>>);
}

TEST(reset_releases) {
    Tracker::reset();
    SharedPtr<Tracker> a{new Tracker{1}};
    SharedPtr<Tracker> b = a;
    a.reset();
    CHECK(!a);
    CHECK_EQ(b.use_count(), std::size_t{1});
    CHECK_EQ(Tracker::alive, 1);
    b.reset();
    CHECK_EQ(Tracker::alive, 0);
}

TEST(weak_does_not_keep_alive) {
    Tracker::reset();
    SharedPtr<Tracker> s{new Tracker{7}};
    WeakPtr<Tracker> w = s;
    CHECK_EQ(s.use_count(), std::size_t{1});
    CHECK(!w.expired());
    {
        SharedPtr<Tracker> locked = w.lock();
        REQUIRE(static_cast<bool>(locked));
        CHECK_EQ(locked->value, 7);
        CHECK_EQ(s.use_count(), std::size_t{2});
    }
    s.reset();
    CHECK_EQ(Tracker::alive, 0);
    CHECK(w.expired());
    CHECK(!w.lock());
    WeakPtr<Tracker> w2 = w;
    CHECK(w2.expired());
}

TEST(empty_weak) {
    WeakPtr<int> w;
    CHECK(w.expired());
    CHECK(!w.lock());
}

struct TreeNode {
    static inline int alive = 0;
    SharedPtr<TreeNode> child;
    WeakPtr<TreeNode> parent;
    TreeNode() { ++alive; }
    ~TreeNode() { --alive; }
};

TEST(weak_breaks_cycle) {
    TreeNode::alive = 0;
    {
        SharedPtr<TreeNode> parent{new TreeNode};
        SharedPtr<TreeNode> child{new TreeNode};
        parent->child = child;
        child->parent = parent;
        CHECK_EQ(TreeNode::alive, 2);
    }
    CHECK_EQ(TreeNode::alive, 0);
}

TEST(object_owning_weak_to_itself) {
    TreeNode::alive = 0;
    {
        SharedPtr<TreeNode> n{new TreeNode};
        n->parent = n;
    }
    CHECK_EQ(TreeNode::alive, 0);
}

MINI_TEST_MAIN()
