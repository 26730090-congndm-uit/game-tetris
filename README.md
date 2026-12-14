# game-tetris
Đồ án môn học KNNN - Game Tetris

## Cách build

```
g++ -static *.cpp -o tetris.exe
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
