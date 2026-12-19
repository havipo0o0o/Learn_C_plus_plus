# Cài đặt môi trường

Repo này dùng **WSL2 (Ubuntu) trên Windows**, vì `fork`, `epoll`, Unix socket, ThreadSanitizer và valgrind đều cần Linux.

## 1. Cài WSL2

Mở PowerShell bằng **Run as administrator**:

```powershell
wsl --install -d Ubuntu-24.04
```

Khởi động lại máy, mở **Ubuntu** từ Start menu, tạo username và password Linux.

Kiểm tra trong PowerShell, cột `VERSION` phải là 2:

```powershell
wsl -l -v
```

## 2. Lấy code về trong Linux

Mở terminal Ubuntu. Clone vào thư mục home của Linux, không dùng `/mnt/c/...`: ổ Windows truy cập từ WSL chậm hơn nhiều.

```bash
mkdir -p ~/code && cd ~/code
git clone https://github.com/havipo0o0o/Learn_C_plus_plus.git
cd Learn_C_plus_plus
```

## 3. Cài bộ công cụ C++

```bash
./scripts/setup-ubuntu.sh
```

Đăng nhập GitHub để push được từ Linux, và khai báo tên, email cho commit:

```bash
gh auth login
git config --global user.name "Tên của bạn"
git config --global user.email "email của bạn"
```

## 4. VS Code

1. Cài extension **WSL** (`ms-vscode-remote.remote-wsl`).
2. Trong terminal Ubuntu, tại thư mục repo, chạy `code .`
3. VS Code sẽ gợi ý cài **C/C++** và **CMake Tools** vào phía WSL. Chọn cài.

Góc trái dưới của VS Code phải hiện `WSL: Ubuntu-24.04`.

## 5. Kiểm tra

```bash
./scripts/ex.sh ex00_sanitizers 1
```

Kết quả mong đợi là một báo cáo lỗi `AddressSanitizer: heap-buffer-overflow`. Chương trình này cố ý có lỗi, nên thấy báo cáo nghĩa là môi trường đã hoạt động.

## Lệnh thường dùng

| Việc cần làm | Lệnh |
|---|---|
| Build và chạy một bài | `./scripts/ex.sh ex02_string` |
| Chỉ chạy test có tên chứa `move` | `./scripts/ex.sh ex02_string move` |
| Chạy không có sanitizer | `PRESET=debug ./scripts/ex.sh ex02_string` |
| Debug bằng gdb (sau khi build `debug`) | `gdb build/debug/exercises/01-memory/ex02_string` |
| Tìm leak bằng valgrind (sau khi build `debug`) | `valgrind --leak-check=full build/debug/exercises/01-memory/ex02_string` |

| Preset | Dùng khi |
|---|---|
| `asan` | Mặc định. Bắt lỗi bộ nhớ và undefined behavior |
| `tsan` | Bài đa luồng. Bắt data race |
| `debug` | Dùng với gdb hoặc valgrind |
| `release` | Đo hiệu năng. Đừng bao giờ đo bằng ba preset kia |

## Sự cố thường gặp

**`wsl --install` báo lỗi virtualization.** Bật Intel VT-x hoặc AMD-V trong BIOS.

**`FATAL: ThreadSanitizer: unexpected memory mapping`.** Chạy `sudo sysctl vm.mmap_rnd_bits=28` rồi thử lại.

**`Permission denied` khi chạy script.** Chạy `chmod +x scripts/*.sh`.
