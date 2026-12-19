# Giai đoạn 1: Bộ nhớ và vòng đời object

Mỗi bài có một file `.hpp` chứa đề bài và các chỗ `TODO()`, cùng một file `test.cpp`. Bạn chỉ sửa file `.hpp`.

| Bài | Nội dung | Đọc trước | Thời gian |
|---|---|---|---|
| [ex00_sanitizers](ex00_sanitizers/main.cpp) | 6 lỗi kinh điển, tập đọc báo cáo sanitizer | Undefined behavior | 1–2 giờ |
| [ex01_layout](ex01_layout/layout.hpp) | `sizeof`, padding, alignment | Object, alignment | 1 giờ |
| [ex02_string](ex02_string/string.hpp) | RAII, Rule of Five | Copy/move constructor, copy-and-swap | 3–4 giờ |
| [ex03_unique_ptr](ex03_unique_ptr/unique_ptr.hpp) | Sở hữu duy nhất, deleter | Perfect forwarding, empty base optimization | 3 giờ |
| [ex04_shared_ptr](ex04_shared_ptr/shared_ptr.hpp) | Đếm tham chiếu, control block, cycle | `shared_ptr`, `weak_ptr` | 4–5 giờ |
| [ex05_vector](ex05_vector/vector.hpp) | Raw storage, exception safety | Placement new, `move_if_noexcept` | 6–8 giờ |
| [ex06_pool](ex06_pool/pool.hpp) | Free list, allocator | Union, object lifetime | 3–4 giờ |

## Cách làm

```bash
./scripts/ex.sh ex02_string          # chạy mọi test của bài
./scripts/ex.sh ex02_string append   # chỉ chạy test có tên chứa "append"
```

Lần chạy đầu tiên mọi test sẽ fail, phần lớn ở trạng thái `TODO`; sanitizer có thể báo thêm leak vì destructor chưa được viết. Đó là bình thường. Bài chỉ hoàn thành khi mọi test `OK` **và** sanitizer không báo gì.

Khi bí, theo thứ tự: đọc lại đề trong file `.hpp`, vẽ sơ đồ bộ nhớ ra giấy, dùng gdb, rồi mới hỏi. Đừng mở mã nguồn STL hay lời giải trên mạng trước khi tự thử ít nhất 30 phút.

## Câu hỏi tự kiểm tra

Viết câu trả lời vào `notes/01-memory.md` sau mỗi bài.

**ex01**
1. Vì sao `sizeof` của một struct luôn chia hết cho `alignof` của nó?
2. Vì sao class rỗng có `sizeof` bằng 1, nhưng làm lớp cơ sở lại có thể không tốn byte nào?

**ex02**
1. Copy-and-swap cho exception safety bằng cách nào? Nó có nhược điểm hiệu năng gì?
2. `return std::move(local);` có hại gì so với `return local;`?

**ex03**
1. `unique_ptr<Base>` trỏ tới `Derived` cần điều kiện gì ở `Base`? Liên hệ case 6 của ex00.
2. `unique_ptr<int, void(*)(int*)>` có kích thước bao nhiêu, và vì sao?

**ex04**
1. `make_shared` cấp phát mấy lần, so với `shared_ptr<T>(new T)`? Nó có nhược điểm gì khi còn `weak_ptr`?
2. Điều gì xảy ra nếu tạo hai `shared_ptr` từ cùng một con trỏ thô?

**ex05**
1. Vì sao tăng capacity theo cấp số nhân chứ không cộng thêm hằng số? Chứng minh chi phí amortized.
2. Vì sao `std::vector` copy thay vì move khi move constructor không phải `noexcept`?

**ex06**
1. Pool nhanh hơn `malloc` nhờ đâu? Đánh đổi những gì?
2. Phân mảnh trong và phân mảnh ngoài khác nhau thế nào? Pool gặp loại nào?

## Thử thách thêm

- `UniquePtr`: hỗ trợ chuyển `UniquePtr<Derived>` sang `UniquePtr<Base>`, và bản chuyên biệt cho `T[]`.
- `SharedPtr`: viết `make_shared_ptr` chỉ cấp phát một lần.
- `String`: thêm small string optimization.
- `Vector`: thêm `insert` và `erase` ở vị trí bất kỳ.
