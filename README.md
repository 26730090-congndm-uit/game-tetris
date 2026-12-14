# game-tetris
Đồ án môn học KNNN - Game Tetris

## Cách build

```
g++ -static main.cpp -o tetris.exe
```

## Phím điều khiển

- `a`: sang trái
- `d`: sang phải
- `x`: rơi xuống
- `q`: thoát

## Yêu cầu

- Windows (dùng `conio.h`)
- g++ (MinGW)

## Giao diện

Mỗi ô được vẽ bằng hai ký tự console: `##` cho viền, `[]` cho khối và khoảng trắng cho ô trống.
Bảng bên phải căn chỉnh tốc độ rơi (500 ms mỗi nhịp), trạng thái và phím điều khiển.
Mục điểm được dành chỗ trong bố cục nhưng phiên bản hiện tại chưa theo dõi điểm.

Tài liệu giới thiệu và hướng dẫn chơi 4 trang nằm trong `docs/huong-dan-tetris.html`.
