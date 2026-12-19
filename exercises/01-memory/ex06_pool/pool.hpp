// Bài 6: memory pool với free list.
//
// Pool<T> cấp phát một lần một vùng nhớ chứa được `capacity` object, sau đó create/destroy
// chạy O(1) mà không gọi new/malloc. Thủ thuật: ô nhớ đang trống được dùng để lưu con trỏ tới
// ô trống kế tiếp, nên free list không tốn thêm bộ nhớ.
//
// Yêu cầu:
//   - create ném std::bad_alloc khi hết ô.
//   - Nếu constructor của T ném exception thì ô nhớ phải được trả lại pool.
//   - destroy(nullptr) không làm gì.
//   - Ô vừa được giải phóng phải được dùng lại trước tiên (LIFO). Vì sao điều này tốt cho cache?
//   - T có thể nhỏ hơn một con trỏ, hoặc có alignas lớn.
// Điều kiện do người gọi đảm bảo: đã destroy mọi object trước khi pool bị huỷ.
#pragma once

#include <cstddef>
#include <memory>
#include <new>
#include <utility>

#include "common/check.hpp"

template <class T>
class Pool {
  public:
    explicit Pool(std::size_t capacity) { TODO(); }
    ~Pool() { /* TODO */ }

    Pool(const Pool&) = delete;
    Pool& operator=(const Pool&) = delete;

    template <class... Args>
    T* create(Args&&... args) {
        TODO();
    }
    void destroy(T* p) { TODO(); }

    std::size_t capacity() const { TODO(); }
    // Số ô còn trống.
    std::size_t available() const { TODO(); }

  private:
    // TODO: tự thiết kế. Gợi ý: một union gồm con trỏ `next` và vùng nhớ thô cho T.
};
