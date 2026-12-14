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
- `r`: bắt đầu lại

## Yêu cầu

- Windows (dùng `conio.h`)
- g++ (MinGW)

## Giao diện

Mỗi ô được vẽ bằng hai ký tự console để khung chơi và các khối trông cân đối hơn.
Bảng bên phải hiển thị điểm, số hàng đã xóa, level, tốc độ rơi và trạng thái.
Mỗi 10 hàng được xóa sẽ tăng level và tốc độ rơi; sau Game Over, nhấn `r` để chơi lại.
