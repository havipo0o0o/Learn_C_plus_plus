// Kiểu dữ liệu tự đếm số lần được tạo, copy, move, huỷ. Dùng để kiểm tra vòng đời object.
#pragma once

struct Tracker {
    static inline int alive = 0;
    static inline int copies = 0;
    static inline int moves = 0;
    static void reset() { alive = copies = moves = 0; }

    int value;

    explicit Tracker(int v) : value(v) { ++alive; }
    Tracker(const Tracker& o) : value(o.value) {
        ++alive;
        ++copies;
    }
    Tracker(Tracker&& o) noexcept : value(o.value) {
        o.value = -1;
        ++alive;
        ++moves;
    }
    Tracker& operator=(const Tracker& o) {
        value = o.value;
        ++copies;
        return *this;
    }
    Tracker& operator=(Tracker&& o) noexcept {
        if (this != &o) {
            value = o.value;
            o.value = -1;
        }
        ++moves;
        return *this;
    }
    ~Tracker() { --alive; }
};
