// Bài 4: tự viết SharedPtr và WeakPtr.
//
// Mọi SharedPtr/WeakPtr trỏ tới cùng object dùng chung một control block trên heap.
// Hai mốc thời gian khác nhau:
//   - strong về 0           -> xoá OBJECT
//   - strong và weak về 0   -> xoá CONTROL BLOCK
// Bộ đếm hiện là số thường (không atomic). Ở giai đoạn 4 bạn sẽ quay lại làm nó thread-safe.
//
// Cẩn thận: destructor của object có thể huỷ WeakPtr cuối cùng trỏ tới chính nó
// (xem test object_owning_weak_to_itself).
#pragma once

#include <cstddef>
#include <utility>

#include "common/check.hpp"

struct ControlBlock {
    std::size_t strong = 0;
    std::size_t weak = 0;
};

template <class T>
class WeakPtr;

template <class T>
class SharedPtr {
  public:
    SharedPtr() { TODO(); }
    explicit SharedPtr(T* p) { TODO(); }
    ~SharedPtr() { /* TODO */ }

    SharedPtr(const SharedPtr& other) { TODO(); }
    SharedPtr& operator=(const SharedPtr& other) { TODO(); }
    SharedPtr(SharedPtr&& other) { TODO(); }
    SharedPtr& operator=(SharedPtr&& other) { TODO(); }

    T* get() const { TODO(); }
    T& operator*() const { TODO(); }
    T* operator->() const { TODO(); }
    explicit operator bool() const { TODO(); }
    // SharedPtr rỗng trả về 0.
    std::size_t use_count() const { TODO(); }
    void reset() { TODO(); }

  private:
    friend class WeakPtr<T>;
    T* ptr_ = nullptr;
    ControlBlock* cb_ = nullptr;
};

template <class T>
class WeakPtr {
  public:
    WeakPtr() { TODO(); }
    WeakPtr(const SharedPtr<T>& s) { TODO(); }
    ~WeakPtr() { /* TODO */ }

    WeakPtr(const WeakPtr& other) { TODO(); }
    WeakPtr& operator=(const WeakPtr& other) { TODO(); }

    bool expired() const { TODO(); }
    // Trả về SharedPtr rỗng nếu object đã bị xoá.
    SharedPtr<T> lock() const { TODO(); }

  private:
    T* ptr_ = nullptr;
    ControlBlock* cb_ = nullptr;
};
