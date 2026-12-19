// Bài 5: tự viết Vector. Đây là bài khó nhất của module.
//
// Yêu cầu:
//   - Tách "cấp phát bộ nhớ" khỏi "khởi tạo object": reserve(100) không được tạo object nào.
//     Dùng ::operator new / ::operator delete, std::construct_at / std::destroy_at.
//   - T không cần có default constructor. T có thể có alignas lớn hơn bình thường:
//     dùng phiên bản operator new / delete nhận std::align_val_t.
//   - push_back có độ phức tạp amortized O(1).
//   - Strong exception guarantee: nếu copy T ném exception trong push_back hoặc reserve thì
//     vector giữ nguyên như trước khi gọi, không leak. Gợi ý: std::move_if_noexcept.
//   - v.push_back(v[0]) phải đúng kể cả khi phải cấp phát lại.
//   - Tự thêm noexcept vào những chỗ cần thiết.
#pragma once

#include <cstddef>
#include <memory>
#include <new>
#include <stdexcept>
#include <utility>

#include "common/check.hpp"

template <class T>
class Vector {
  public:
    Vector() { TODO(); }
    ~Vector() { /* TODO */ }

    Vector(const Vector& other) { TODO(); }
    Vector& operator=(const Vector& other) { TODO(); }
    Vector(Vector&& other) { TODO(); }
    Vector& operator=(Vector&& other) { TODO(); }

    std::size_t size() const { TODO(); }
    std::size_t capacity() const { TODO(); }
    bool empty() const { TODO(); }

    T* data() { TODO(); }
    const T* data() const { TODO(); }
    T* begin() { TODO(); }
    T* end() { TODO(); }
    const T* begin() const { TODO(); }
    const T* end() const { TODO(); }

    T& operator[](std::size_t i) { TODO(); }
    const T& operator[](std::size_t i) const { TODO(); }
    // Ném std::out_of_range nếu i >= size().
    T& at(std::size_t i) { TODO(); }

    void reserve(std::size_t new_capacity) { TODO(); }
    void push_back(const T& value) { TODO(); }
    void push_back(T&& value) { TODO(); }
    template <class... Args>
    T& emplace_back(Args&&... args) {
        TODO();
    }
    void pop_back() { TODO(); }
    // Huỷ mọi phần tử nhưng giữ nguyên capacity.
    void clear() { TODO(); }

  private:
    T* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};
