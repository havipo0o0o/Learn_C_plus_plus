# Lộ trình

Điểm xuất phát: vững syntax và STL ở mức sử dụng, thuật toán khoảng 1700 điểm contest. Phần còn thiếu là hiểu bên dưới lớp STL có gì, và kinh nghiệm viết chương trình hệ thống. Vì vậy lộ trình bỏ qua cú pháp cơ bản và thuật toán.

Thời lượng tính theo 8–10 giờ mỗi tuần, tổng khoảng 20 tuần. Nhanh hay chậm hơn đều được; tiêu chí "xong khi" quan trọng hơn số tuần.

| # | Giai đoạn | Tuần | Sản phẩm |
|---|---|---|---|
| 0 | [Môi trường](docs/SETUP.md) | 1–2 ngày | WSL2, CMake, sanitizer, gdb |
| 1 | [Bộ nhớ và vòng đời object](#1-bộ-nhớ-và-vòng-đời-object) | 3 | `String`, `UniquePtr`, `SharedPtr`, `Vector`, `Pool` |
| 2 | [CPU và cấu trúc dữ liệu](#2-cpu-và-cấu-trúc-dữ-liệu) | 3 | `HashMap`, LRU cache, báo cáo benchmark |
| 3 | [Thiết kế và design pattern](#3-thiết-kế-và-design-pattern) | 2 | **Dự án 1: Logger** |
| 4 | [Thread và concurrency](#4-thread-và-concurrency) | 3 | **Dự án 2: Thread pool** |
| 5 | [Process và IPC](#5-process-và-ipc) | 2 | **Dự án 3: Mini shell và process pool** |
| 6 | [Socket và network I/O](#6-socket-và-network-io) | 2 | Chat server dùng epoll |
| 7 | [System design](#7-system-design-và-dự-án-tổng-hợp) | 5 | **Dự án 4: Mini Redis** |

Thứ tự này có chủ đích. Thread pool cần move semantics và RAII; lock-free cần hiểu cache line; server cần cả thread lẫn file descriptor. Đừng nhảy cóc sang giai đoạn 4 khi chưa làm xong `Vector` và `SharedPtr`.

Bài tập của giai đoạn 1 đã có sẵn trong repo. Bài của các giai đoạn sau được mô tả bên dưới và sẽ được dựng khi bạn học tới.

---

## 1. Bộ nhớ và vòng đời object

Thư mục: [exercises/01-memory](exercises/01-memory/README.md)

**Kiến thức**
- Stack, heap, vùng static; layout, padding, alignment
- Undefined behavior; AddressSanitizer, UBSan, valgrind
- RAII, Rule of Zero/Five, copy-and-swap
- Lvalue/rvalue, move semantics, perfect forwarding, copy elision
- Các mức exception safety; vì sao `noexcept` trên move lại ảnh hưởng tới `std::vector`
- Placement new, allocator, memory pool, phân mảnh

**Xong khi**
- 6 bài pass với preset `asan`.
- Giải thích được, không nhìn tài liệu: điều gì xảy ra trong bộ nhớ khi `vector<string>` phải cấp phát lại, nếu `string` có và không có move `noexcept`.

## 2. CPU và cấu trúc dữ liệu

**Kiến thức**
- Cache L1/L2/L3, cache line, locality, prefetching, TLB
- Branch prediction, pipeline, out-of-order execution, SIMD cơ bản
- Đọc assembly trên [Compiler Explorer](https://godbolt.org), hiểu `-O2` làm gì
- Cách đo đúng: Google Benchmark, `perf stat`, cachegrind, các lỗi benchmark thường gặp
- Bên trong STL: `vector`, `deque`, `map`, `unordered_map`, `string` (SSO)

**Bài tập**
1. Nhân ma trận: đổi thứ tự vòng lặp rồi blocking. Giải thích chênh lệch bằng số cache miss.
2. Tổng có điều kiện trên mảng đã và chưa sắp xếp; viết bản không có nhánh.
3. `vector` so với `list`: chèn vào giữa với n từ 10 đến 100 000. Vẽ biểu đồ, tìm điểm giao.
4. Array of Structs so với Struct of Arrays cho một hệ hạt (particle).
5. Tự viết `HashMap` open addressing, đo với `std::unordered_map`.
6. Tự viết `LruCache` O(1), dùng `Pool` của giai đoạn 1 để cấp phát node.

**Xong khi**
- Có một báo cáo ngắn cho bài 5, với số liệu và giải thích vì sao nhanh hoặc chậm hơn.
- Nhìn một đoạn code, dự đoán được nó bị giới hạn bởi bộ nhớ hay bởi CPU, rồi kiểm chứng bằng `perf`.

## 3. Thiết kế và design pattern

**Kiến thức**
- SOLID, composition thay vì kế thừa, dependency injection
- Chi phí của virtual call; đa hình động so với tĩnh (template, concepts, CRTP, `std::variant`)
- Pattern qua góc nhìn C++ hiện đại: Strategy, Observer, Factory, Builder, Command, State, Decorator, Adapter, Pimpl, type erasure
- Vì sao Singleton thường là lựa chọn tồi, và khi nào chấp nhận được
- Unit test với GoogleTest

**Bài tập**
1. Strategy viết theo ba cách: virtual, template, `std::function`. So sánh tốc độ và độ linh hoạt.
2. Observer an toàn khi listener bị huỷ (dùng `weak_ptr`) hoặc tự huỷ đăng ký trong lúc được thông báo.
3. State machine cho một kết nối TCP bằng `std::variant` và `std::visit`.
4. Tự viết `Function<R(Args...)>` bằng type erasure, có small buffer optimization.

**Dự án 1: Logger.** Có level, formatter, nhiều sink (console, file, rotating file), cấu hình bằng Builder, test đầy đủ. Bản đầu là đồng bộ; giai đoạn 4 sẽ nâng lên bất đồng bộ.

**Xong khi**
- Thêm được một sink mới mà không sửa dòng nào trong phần lõi của logger.

## 4. Thread và concurrency

**Kiến thức**
- `std::jthread`, `mutex`, `scoped_lock`, `shared_mutex`, `condition_variable`, `future`
- Data race, race condition, deadlock, starvation, priority inversion
- Memory model: happens-before, acquire/release, `seq_cst`; `std::atomic`, CAS
- False sharing, lock contention, chi phí context switch
- ThreadSanitizer (preset `tsan`)

**Bài tập**
1. Tái hiện rồi sửa: data race, deadlock, lost wakeup.
2. `BlockingQueue` có giới hạn kích thước và đóng (shutdown) sạch sẽ.
3. Làm `SharedPtr` của giai đoạn 1 thread-safe. Giải thích memory order đã chọn cho từng phép tăng, giảm.
4. Đo false sharing: các bộ đếm chung và khác cache line.
5. SPSC ring buffer lock-free, so sánh tốc độ với `BlockingQueue`.

**Dự án 2: Thread pool.** `submit()` trả về `future`, chuyển tiếp exception, shutdown an toàn. Sau đó thêm work stealing và đo lại. Dùng nó để viết parallel merge sort, và nâng Logger lên bất đồng bộ.

**Xong khi**
- Toàn bộ test sạch với preset `tsan`.
- Có biểu đồ tốc độ theo số thread từ 1 đến 16, và giải thích được vì sao không tăng tuyến tính.

## 5. Process và IPC

**Kiến thức**
- `fork`, `exec`, `waitpid`, zombie và orphan, file descriptor và sự kế thừa
- Virtual memory, page table, copy-on-write, `mmap`
- Signal và hàm async-signal-safe
- Pipe, FIFO, Unix domain socket, shared memory, semaphore; chọn cái nào khi nào
- Thread hay process: đánh đổi giữa cô lập lỗi và chi phí

**Bài tập**
1. Bọc file descriptor bằng RAII (`UniqueFd`). Dùng lại cho mọi bài sau.
2. Chương trình cha và con trao đổi hai chiều qua pipe, không deadlock, không zombie.
3. Ring buffer trong shared memory giữa hai process, đồng bộ bằng semaphore.
4. Đo độ trễ và băng thông của pipe, Unix socket, shared memory.

**Dự án 3: Mini shell và process pool.** Shell hỗ trợ pipeline, redirection, background job, Ctrl-C. Sau đó viết một master quản lý N worker process, tự khởi động lại worker bị crash.

**Xong khi**
- `ls | grep cpp | wc -l > out.txt` chạy đúng trên shell của bạn.
- `kill -9` một worker thì master dựng lại worker mới và không để lại zombie.

## 6. Socket và network I/O

**Kiến thức**
- TCP: bắt tay, TIME_WAIT, backlog, Nagle; TCP là luồng byte, không phải luồng message
- Blocking, non-blocking, `select`/`poll`/`epoll`, level-triggered và edge-triggered
- Framing, serialization, byte order
- Mô hình server: thread-per-connection, Reactor, thread pool kết hợp epoll

**Bài tập**
1. Echo server một kết nối, rồi một thread cho mỗi kết nối.
2. Parser cho giao thức length-prefixed, đúng cả khi dữ liệu tới từng byte một.
3. Echo server bằng epoll, chịu được 1 000 kết nối đồng thời.
4. Chat server nhiều phòng trên epoll, xử lý client đọc chậm (backpressure).

**Xong khi**
- Chat server sống sót khi client ngắt đột ngột, gửi nửa message, hoặc không chịu đọc.
- Tự viết được load generator và báo cáo throughput, p50, p99.

## 7. System design và dự án tổng hợp

**Kiến thức**
- Latency và throughput, ước lượng tải, p99, định luật Little
- Caching, eviction, sharding, consistent hashing, replication, CAP
- Durability: write-ahead log, snapshot, `fsync`
- Timeout, retry, idempotency, backpressure, graceful shutdown

**Dự án 4: Mini Redis.** Ghép lại mọi thứ đã viết. Làm theo từng mốc, mỗi mốc đều chạy được:

| Mốc | Nội dung | Dùng lại từ |
|---|---|---|
| 1 | `GET`/`SET`/`DEL` qua giao thức RESP, dùng được `redis-cli` | Giai đoạn 6 |
| 2 | Lưu trữ bằng `HashMap` tự viết, TTL, giới hạn bộ nhớ với LRU | Giai đoạn 1, 2 |
| 3 | Append-only file; snapshot bằng `fork` và copy-on-write | Giai đoạn 5 |
| 4 | I/O đa luồng, async logging, metrics | Giai đoạn 3, 4 |
| 5 | Leader–follower replication | Mới |
| 6 | Sharding bằng consistent hashing | Mới |

Viết design doc 1–2 trang **trước** khi code mốc 1: yêu cầu, ước lượng tải, kiến trúc, các lựa chọn đã loại và lý do.

**Xong khi**
- `redis-benchmark` chạy được với server của bạn, và bạn giải thích được nút thắt nằm ở đâu.
- `kill -9` server giữa lúc ghi, khởi động lại, dữ liệu mất đúng bằng mức mà thiết kế cho phép.

---

## Nhịp học gợi ý mỗi tuần

- 2 giờ đọc lý thuyết, 5–6 giờ code, 1 giờ viết lại những gì đã hiểu vào `notes/`.
- Vẫn làm 1 contest mỗi tuần để giữ phong độ thuật toán. Không cần nhiều hơn trong thời gian này.

## Tài liệu

Không cần đọc hết. Đọc chương liên quan tới giai đoạn đang học.

| Giai đoạn | Tài liệu |
|---|---|
| 1 | *Effective Modern C++* (Scott Meyers); [cppreference](https://en.cppreference.com) để tra cứu |
| 2 | [Algorithms for Modern Hardware](https://en.algorithmica.org/hpc/) (Sergey Slotin), rất hợp với người học từ competitive programming; *Computer Systems: A Programmer's Perspective*, chương 5, 6 và 9 |
| 3 | [Refactoring.Guru](https://refactoring.guru/design-patterns); [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines) |
| 4 | *C++ Concurrency in Action*, ấn bản 2 (Anthony Williams) |
| 5 | *The Linux Programming Interface* (Michael Kerrisk) |
| 6 | [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/) |
| 7 | *Designing Data-Intensive Applications* (Martin Kleppmann) |
