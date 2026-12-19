// Bài 3: tự viết UniquePtr.
//
// Yêu cầu:
//   - Sở hữu duy nhất: không copy được, move được, và move phải noexcept (tự thêm).
//   - Deleter chỉ được gọi khi con trỏ khác nullptr, và gọi đúng một lần.
//   - sizeof(UniquePtr<int>) == sizeof(int*). Gợi ý: [[no_unique_address]] của C++20,
//     liên hệ với InheritEmpty và ContainEmpty ở bài 1.
//   - reset() phải cập nhật con trỏ trước rồi mới xoá object cũ. Nghĩ xem vì sao.
#pragma once

#include <utility>

#include "common/check.hpp"

template <class T>
struct DefaultDelete {
    void operator()(T* p) const { delete p; }
};

template <class T, class Deleter = DefaultDelete<T>>
class UniquePtr {
  public:
    UniquePtr() { TODO(); }
    explicit UniquePtr(T* p) { TODO(); }
    UniquePtr(T* p, Deleter d) : deleter_(std::move(d)) { TODO(); }
    ~UniquePtr() { /* TODO */ }

    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;
    UniquePtr(UniquePtr&& other) { TODO(); }
    UniquePtr& operator=(UniquePtr&& other) { TODO(); }

    T* get() const { TODO(); }
    T& operator*() const { TODO(); }
    T* operator->() const { TODO(); }
    explicit operator bool() const { TODO(); }

    // Nhả quyền sở hữu, không xoá object.
    T* release() { TODO(); }
    // Xoá object đang giữ, chuyển sang giữ p.
    void reset(T* p = nullptr) { TODO(); }

  private:
    T* ptr_ = nullptr;
    Deleter deleter_{};
};

template <class T, class... Args>
UniquePtr<T> make_unique_ptr(Args&&... args) {
    TODO();
}
