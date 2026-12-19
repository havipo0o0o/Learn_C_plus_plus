// Bài 2: quản lý tài nguyên bằng RAII và Rule of Five.
//
// String sở hữu một mảng char trên heap, luôn kết thúc bằng '\0'.
// Yêu cầu:
//   - Không leak, không double free (chạy với preset asan).
//   - Object đã bị move-from vẫn dùng được như một chuỗi rỗng: size() == 0, c_str() trả về "".
//   - Move không cấp phát bộ nhớ và không ném exception: tự thêm noexcept ở đúng chỗ.
//   - Nếu phép gán copy ném bad_alloc thì object cũ phải còn nguyên.
// Không dùng std::string hay smart pointer bên trong.
#pragma once

#include <cstddef>
#include <cstring>
#include <utility>

#include "common/check.hpp"

class String {
  public:
    String() { TODO(); }
    String(const char* s) { TODO(); }
    ~String() { /* TODO */ }

    String(const String& other) { TODO(); }
    String& operator=(const String& other) { TODO(); }
    String(String&& other) { TODO(); }
    String& operator=(String&& other) { TODO(); }

    std::size_t size() const { TODO(); }
    const char* c_str() const { TODO(); }

    char& operator[](std::size_t i) { TODO(); }
    const char& operator[](std::size_t i) const { TODO(); }

    // Chú ý trường hợp s += s.
    String& operator+=(const String& other) { TODO(); }

    friend bool operator==(const String& a, const String& b) { TODO(); }

  private:
    char* data_ = nullptr;
    std::size_t size_ = 0;
};
