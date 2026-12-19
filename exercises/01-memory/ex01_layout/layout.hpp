// Bài 1: sizeof, alignment, padding.
#pragma once

#include <cstddef>
#include <cstdint>

#include "common/check.hpp"

// ---- Phần A ----
// Tính tay rồi điền kết quả (x86-64). Đừng dùng sizeof để lấy đáp án: hãy vẽ từng byte ra giấy.

struct A { char c; int i; char d; };
struct B { int i; char c; char d; };
struct C { char c; double d; int i; };
struct G { char a[3]; short s; };
struct Empty {};
struct InheritEmpty : Empty { int x; };
struct ContainEmpty { Empty e; int x; };
struct Virtual { virtual ~Virtual() = default; int x = 0; };

inline constexpr std::size_t kSizeA = 0;             // TODO
inline constexpr std::size_t kSizeB = 0;             // TODO
inline constexpr std::size_t kSizeC = 0;             // TODO
inline constexpr std::size_t kSizeG = 0;             // TODO
inline constexpr std::size_t kSizeEmpty = 0;         // TODO
inline constexpr std::size_t kSizeInheritEmpty = 0;  // TODO
inline constexpr std::size_t kSizeContainEmpty = 0;  // TODO
inline constexpr std::size_t kSizeVirtual = 0;       // TODO

// ---- Phần B ----
// TODO: sắp xếp lại các field để sizeof(Packet) nhỏ nhất. Không thêm, bớt, đổi kiểu field,
// không dùng #pragma pack.
struct Packet {
    bool urgent;
    double timestamp;
    char type;
    std::int32_t id;
    bool ack;
    std::int16_t port;
};

// ---- Phần C ----
// Hai hàm này là nền tảng của mọi allocator. `alignment` luôn là luỹ thừa của 2.

// Trả về số nhỏ nhất >= n và chia hết cho alignment. Không dùng phép nhân, chia, modulo, vòng lặp.
inline std::size_t align_up(std::size_t n, std::size_t alignment) { TODO(); }

// Con trỏ p có nằm ở địa chỉ chia hết cho alignment không?
inline bool is_aligned(const void* p, std::size_t alignment) { TODO(); }
