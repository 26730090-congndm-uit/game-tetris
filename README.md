# game-tetris
Đồ án môn học KNNN - Game Tetris

## Cách build

```
g++ -Wall -Wextra -static *.cpp -o tetris.exe
```

## Phím điều khiển

- `w`: xoay khối
- `a` / `d`: sang trái / phải
- `s`: rơi nhanh
- `Space`: tạm dừng / tiếp tục
- `r`: chơi lại
- `c`: thoát

## Cấu trúc

- `main.cpp`: vòng lặp game chính
- `tetris.h`: hằng số, enum, khai báo dùng chung
- `board.h/.cpp`: bàn chơi, khối, di chuyển/xoay, vẽ bàn
- `game_logic.h`: xoá hàng, tính điểm/cấp độ, game over
- `ui.h/.cpp`: màn hình start/game over, bảng thông số

## Yêu cầu

- Windows (dùng `conio.h`)
- g++ (MinGW)

## Giao diện hiển thị

Mỗi ô được vẽ bằng hai ký tự console để cân đối hơn: `##` cho viền, `[]` cho khối và khoảng trắng cho ô trống. Bảng bên phải hiển thị trạng thái, điểm, tốc độ rơi và phím điều khiển. Thông báo Pause hoặc Game Over hiển thị trong khung riêng bên dưới bảng thông số.
