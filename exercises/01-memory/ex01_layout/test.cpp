#include "layout.hpp"

TEST(part_a_sizes) {
    CHECK(kSizeA == sizeof(A));
    CHECK(kSizeB == sizeof(B));
    CHECK(kSizeC == sizeof(C));
    CHECK(kSizeG == sizeof(G));
    CHECK(kSizeEmpty == sizeof(Empty));
    CHECK(kSizeInheritEmpty == sizeof(InheritEmpty));
    CHECK(kSizeContainEmpty == sizeof(ContainEmpty));
    CHECK(kSizeVirtual == sizeof(Virtual));
}

TEST(part_b_packet_is_minimal) {
    Packet p{};
    p.urgent = p.ack = true;
    p.timestamp = 1.5;
    p.type = 'x';
    p.id = 7;
    p.port = 80;
    CHECK(p.urgent && p.ack && p.timestamp > 1.0 && p.type == 'x' && p.id == 7 && p.port == 80);
    CHECK_EQ(alignof(Packet), alignof(double));  // #pragma pack sẽ làm sai dòng này
    CHECK_EQ(sizeof(Packet), std::size_t{24});
}

TEST(part_c_align_up) {
    CHECK_EQ(align_up(0, 8), std::size_t{0});
    CHECK_EQ(align_up(1, 8), std::size_t{8});
    CHECK_EQ(align_up(8, 8), std::size_t{8});
    CHECK_EQ(align_up(9, 8), std::size_t{16});
    CHECK_EQ(align_up(13, 1), std::size_t{13});
    CHECK_EQ(align_up(65, 64), std::size_t{128});
}

TEST(part_c_is_aligned) {
    alignas(64) char buf[128] = {};
    CHECK(is_aligned(buf, 64));
    CHECK(is_aligned(buf + 8, 8));
    CHECK(!is_aligned(buf + 8, 16));
    CHECK(!is_aligned(buf + 1, 2));
    CHECK(is_aligned(buf + 1, 1));
}

MINI_TEST_MAIN()
