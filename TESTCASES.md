# Danh sách test case (thủ công, chạy trên Windows)

**Điều kiện chung:** build bằng `g++ -Wall -Wextra *.cpp -o tetris.exe` và chạy trên Windows.
**Phím:** W xoay, A trái, S xuống, D phải, Space tạm dừng, R chơi lại, C thoát.
**Bàn chơi:** 20×15 gồm viền, vùng chơi 18 hàng × 13 cột.
**Điểm:** 1/2/3/4 hàng ứng với 100/300/500/800. **Tốc độ:** 500 ms, giảm 20 ms mỗi hàng, tối thiểu 100 ms.

## BASE-01: Nền tảng
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-B01 | Clone repo, chạy `g++ -Wall -Wextra *.cpp -o tetris.exe` | Build thành công, không lỗi. Ghi lại các cảnh báo (nếu có). | | |
| TC-B02 | Chạy `tetris.exe` | Hiện màn hình Start, không crash. | | |
| TC-B03 | `git status` sau khi build | Không có file `.exe` hay `.o` bị theo dõi (đã có trong `.gitignore`). | | |
| TC-B04 | Push lên GitHub, xem tab Actions | Workflow build xanh và có artifact `tetris.exe`. | | |

## FR-01: Lưới và hiển thị
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-101 | Bắt đầu game | Khung 20×15 có viền kín, không thiếu cạnh nào. | | |
| TC-102 | Quan sát khối đầu tiên | Khối xuất hiện ở giữa phía trên (x=5, y=1), nằm trong khung. | | |
| TC-103 | Chơi nhiều khối, ghi loại khối xuất hiện | Đủ 7 loại I, O, T, S, Z, J, L, hình đúng mẫu. | | |
| TC-104 | Nhấn R rồi xem khối đầu | Bàn chơi trống, điểm về 0, khối sinh ra ở đúng vị trí ban đầu. | | |

## FR-02: Khối tự rơi
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-201 | Không bấm phím | Khối tự rơi đều mỗi ~0,5 s. | | |
| TC-202 | Bấm S liên tục | Khối rơi nhanh hơn, dừng đúng ở hàng đáy trong cùng (hàng 18). | | |
| TC-203 | Để khối chạm đáy | Khối cố định tại chỗ, khối mới sinh ra. | | |
| TC-204 | Xếp khối chồng lên khối khác | Khối dừng ngay trên khối bên dưới, không đè lên. | | |
| TC-205 | Bấm A, D sát hai tường | Khối không đi xuyên tường trái và phải. | | |
| TC-206 | Xếp chồng lên tới đỉnh | Hiện Game Over, không crash. | | |

## FR-03: removeLine()
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-301 | Lấp đầy 1 hàng | Hàng biến mất, các hàng phía trên rơi xuống 1 ô, viền không bị ảnh hưởng. | | |
| TC-302 | Lấp đầy 2 hàng liền kề cùng lúc | Cả 2 hàng bị xoá, điểm +300. | | |
| TC-303 | Lấp đầy 3 và 4 hàng cùng lúc (dùng khối I) | Xoá đúng cả 3 hoặc 4 hàng, điểm +500 và +800. | | |
| TC-304 | Hai hàng đầy không liền kề | Cả 2 hàng bị xoá, phần còn lại dồn xuống đúng. | | |
| TC-305 | Hàng đầy ở sát đáy (hàng 18) | Xoá đúng, không lỗi mảng. | | |
| TC-306 | Hàng đầy ở sát đỉnh (hàng 1) | Xoá đúng, không crash. | | |
| TC-307 | Hàng thiếu 1 ô | Không bị xoá. | | |
| TC-308 | Bấm phím trong lúc hàng đang xoá (~200 ms) | Không crash, không sinh ký tự lạ, phím không thực hiện sai thao tác. | | |

## FR-04: Giao diện vuông vức
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-401 | Nhìn tổng thể bàn chơi | Mỗi ô nhìn gần hình vuông, không bị dẹt hay cao như hình chữ nhật. | | |
| TC-402 | Nhìn viền | Viền đều, không đứt, không vỡ khung. | | |
| TC-403 | Nhìn panel bên phải | Không đè lên bàn chơi. Cách bàn chơi một khoảng cố định. | | |
| TC-404 | Đổi cỡ chữ console | Khung vẫn cân đối. | | |

## FR-05: Xoay khối
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-501 | Bấm W trên khối T, 4 lần | Xoay đủ 4 hướng, về hướng ban đầu sau 4 lần. | | |
| TC-502 | Xoay khối I giữa bàn | Đổi ngang ↔ dọc đúng. | | |
| TC-503 | Xoay khối O | Không thay đổi hình dạng và vị trí. | | |
| TC-504 | Xoay sát tường trái và phải | Không xuyên tường. Nếu không xoay được thì khối giữ nguyên (hoặc kick vào nếu có wall kick). | | |
| TC-505 | Xoay khi sát khối đã cố định | Không đè lên khối cố định. | | |
| TC-506 | Xoay sát đáy | Không ra ngoài khung. | | |
| TC-507 | Xoay khối T, để chạm đáy, đợi khối T kế tiếp | Khối T mới sinh ra ở **hướng gốc**. Đây là lỗi hiện có, hay mang hướng cũ. | | |
| TC-508 | Xoay khối 3×3 (T, S, Z, J, L) tại chỗ | Khối xoay quanh tâm, không bị dịch lệch vị trí. | | |

## FR-06: Tăng tốc
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-601 | Xoá 1 hàng, quan sát tốc độ rơi | Rơi nhanh hơn rõ rệt so với trước. | | |
| TC-602 | Xoá liên tiếp nhiều hàng (≥ 20) | Tốc độ tăng dần, dừng ở mức nhanh nhất 100 ms, không nhanh hơn nữa. | | |
| TC-603 | Xoá 4 hàng một lần | Tốc độ tăng tương ứng với 4 hàng. | | |
| TC-604 | Nhấn R sau khi đã tăng tốc | Tốc độ về 500 ms. | | |
| TC-605 | Không xoá hàng nào | Tốc độ không đổi. | | |

## NFR-01: OOP (chạy sau khi dev làm xong)
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-O01 | Đọc code | Có `class Blocks`, `virtual rotate()`, destructor ảo, và 7 lớp con kế thừa. | | |
| TC-O02 | Chạy lại TC-501 đến TC-508 | Tất cả đạt, hành vi xoay của từng loại khối đúng. | | |
| TC-O03 | Chơi 30 phút, theo dõi bộ nhớ | Không rò rỉ bộ nhớ (kiểm tra `new` và `delete`). | | |

## NFR-02: Không nhấp nháy, không lệch
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-N01 | Chơi liên tục 5 lượt (Game Over → R) | Không ký tự lạ, không lệch viền. | | |
| TC-N02 | Điểm tăng từ 1 chữ số lên nhiều chữ số | Panel không sót chữ số cũ, viền phải không lệch. | | |
| TC-N03 | Quan sát khi khối di chuyển nhanh (giữ S, A, D) | Không nhấp nháy rõ rệt, không để lại vệt khối cũ. | | |
| TC-N04 | Quan sát khi xoá hàng | Không giật hình hay vỡ khung. | | |
| TC-N05 | Chuyển Start → Playing → Pause → Playing → Game Over → Restart | Màn hình chuyển sạch, không còn ký tự màn trước. | | |
| TC-N06 | Con trỏ nhấp nháy | Con trỏ bị ẩn trong lúc chơi. | | |

## Trạng thái game
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-S01 | Bấm Space khi đang chơi | Tạm dừng, khối không rơi. | | |
| TC-S02 | Bấm Space lần nữa | Tiếp tục từ đúng vị trí cũ. | | |
| TC-S03 | Bấm W, A, S, D lúc đang tạm dừng | Khối không di chuyển. | | |
| TC-S04 | Bấm C | Thoát chương trình, màn hình sạch. | | |
| TC-S05 | Bấm phím ngoài danh sách, hoặc chữ hoa (Caps Lock) | Không crash. Ghi lại xem có nhận W, A, S, D chữ hoa không. | | |
