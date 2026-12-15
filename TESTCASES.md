# Danh sách test case (thủ công, chạy trên Windows)

**Điều kiện chung:** build bằng `g++ -Wall -Wextra *.cpp -o tetris.exe` và chạy trên Windows.
**Phím:** W xoay, A trái, S xuống, D phải, Space tạm dừng, R chơi lại, C thoát.
**Bàn chơi:** 20×15 gồm viền, vùng chơi 18 hàng × 13 cột.
**Điểm:** 1/2/3/4 hàng ứng với 100/300/500/800. **Tốc độ:** 500 ms, giảm 20 ms mỗi hàng, tối thiểu 100 ms.

## Thông tin lần kiểm thử
- **Thời gian kiểm thử:** 2026-12-15, 09:08 – 09:14 (GMT+7)
- **Commit được test:** nhánh `main` tại `3771e1ef23a7a28baac49a8ead6c111a045265bf` (`3771e1e`, "Huy pham: Batch board rendering and update UI docs", 2026-12-15 08:32)
- **Người test:** Claude Code (theo yêu cầu của nhóm)
- **Môi trường:** Windows 11 Pro 26H2 (build 26300.9457, chưa kích hoạt) chạy trên máy ảo QEMU/KVM, console `conhost`, font mặc định cỡ 16; g++ 16.2.0 (WinLibs, MinGW-w64 UCRT)
- **Cách test:**
  - **BB (black-box):** chạy `tetris.exe` thật. Một chương trình điều khiển dùng chung console để gửi phím (`WriteConsoleInput`), đọc nội dung màn hình (`ReadConsoleOutputCharacter`), đo thời gian và chụp màn hình máy ảo. Một bot chơi thật để tạo các trạng thái xoá hàng, tăng tốc và Game Over.
  - **WB (white-box):** chương trình test gọi trực tiếp các hàm thật của game (`removeLine`, `updateScore`, `updateSpeed`, `canMove`, `rotateBlock`) trên bàn chơi dựng sẵn. Dùng cho những trạng thái khó tạo khi chơi.
- **Tổng kết:** 53 test case: **47 Pass**, **3 Fail** (TC-507, TC-508, TC-O01), 2 Không áp dụng (TC-O02, TC-O03), 1 Chưa test (TC-B04).

## BASE-01: Nền tảng
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-B01 | Clone repo, chạy `g++ -Wall -Wextra *.cpp -o tetris.exe` | Build thành công, không lỗi. Ghi lại các cảnh báo (nếu có). | Build thành công (exit 0), **0 cảnh báo**. | Pass |
| TC-B02 | Chạy `tetris.exe` | Hiện màn hình Start, không crash. | Hiện màn hình Start, không crash. Ghi chú: build không có `-static` nên `tetris.exe` cần `libstdc++-6.dll`, `libgcc_s_seh-1.dll`, `libwinpthread-1.dll`. Chạy ngoài PATH của MinGW thì báo thiếu DLL (mã 0xC0000135). Đã chép 3 DLL vào cạnh exe để chạy. CI build có `-static` nên không gặp lỗi này. | Pass |
| TC-B03 | `git status` sau khi build | Không có file `.exe` hay `.o` bị theo dõi (đã có trong `.gitignore`). | `git check-ignore`: `tetris.exe` bị bỏ qua bởi `.gitignore:37 *.exe`, `*.o` bởi `.gitignore:7`. | Pass |
| TC-B04 | Push lên GitHub, xem tab Actions | Workflow build xanh và có artifact `tetris.exe`. | Chưa kiểm tra: repo private, máy test không có `gh` và GitHub API trả 404. Cần xem tab Actions của commit `3771e1e`. | Chưa test |

## FR-01: Lưới và hiển thị
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-101 | Bắt đầu game | Khung 20×15 có viền kín, không thiếu cạnh nào. | BB: khung 30 ký tự × 20 dòng, viền `##` kín 4 cạnh. | Pass |
| TC-102 | Quan sát khối đầu tiên | Khối xuất hiện ở giữa phía trên (x=5, y=1), nằm trong khung. | BB: khối đầu (Z) ở hàng 2 cột 5–6 và hàng 3 cột 6–7, đúng x=5, y=1. | Pass |
| TC-103 | Chơi nhiều khối, ghi loại khối xuất hiện | Đủ 7 loại I, O, T, S, Z, J, L, hình đúng mẫu. | BB: trong 107 khối có đủ 7 loại: I=8, O=14, T=15, S=16, Z=19, J=13, L=22. Mọi khối đều khớp hình mẫu. | Pass |
| TC-104 | Nhấn R rồi xem khối đầu | Bàn chơi trống, điểm về 0, khối sinh ra ở đúng vị trí ban đầu. | BB: bấm R giữa ván (điểm 1200, tốc độ 280 ms): bàn trống, điểm 0, tốc độ 500 ms, khối mới ở hàng 2 cột 5–8. | Pass |

## FR-02: Khối tự rơi
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-201 | Không bấm phím | Khối tự rơi đều mỗi ~0,5 s. | BB: đo khoảng cách giữa các lần rơi: 492, 507, 508, 506 ms. | Pass |
| TC-202 | Bấm S liên tục | Khối rơi nhanh hơn, dừng đúng ở hàng đáy trong cùng (hàng 18). | BB: bấm S 20 lần, trong vòng 20 ms khối xuống tới hàng 18. | Pass |
| TC-203 | Để khối chạm đáy | Khối cố định tại chỗ, khối mới sinh ra. | BB: khối cố định tại đáy, khối mới sinh ở đỉnh. | Pass |
| TC-204 | Xếp khối chồng lên khối khác | Khối dừng ngay trên khối bên dưới, không đè lên. | BB: bot đặt hơn 150 khối, bàn chơi luôn khớp mô phỏng, không có khối đè lên nhau. WB: `canMove` chặn ở hàng 18 và khi có khối bên dưới. | Pass |
| TC-205 | Bấm A, D sát hai tường | Khối không đi xuyên tường trái và phải. | BB: bấm A 10 lần thì khối dừng ở cột 1, bấm D 19 lần thì dừng ở cột 13. Không xuyên tường. | Pass |
| TC-206 | Xếp chồng lên tới đỉnh | Hiện Game Over, không crash. | BB: thả khối thẳng xuống liên tục, Game Over sau 7–10 khối, hiện màn GAME OVER. Lặp 6 lần, tiến trình vẫn chạy, không crash. | Pass |

## FR-03: removeLine()
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-301 | Lấp đầy 1 hàng | Hàng biến mất, các hàng phía trên rơi xuống 1 ô, viền không bị ảnh hưởng. | BB: hơn 25 lần xoá 1 hàng, mỗi lần +100. WB: hàng trên dồn xuống 1 ô, viền không đổi. | Pass |
| TC-302 | Lấp đầy 2 hàng liền kề cùng lúc | Cả 2 hàng bị xoá, điểm +300. | BB: xoá 2 hàng: 900→1200 và 1800→2100 (+300). WB: Pass. | Pass |
| TC-303 | Lấp đầy 3 và 4 hàng cùng lúc (dùng khối I) | Xoá đúng cả 3 hoặc 4 hàng, điểm +500 và +800. | BB: xoá 3 hàng bằng khối I: 300→800 (+500). Khi chơi chưa gặp lần xoá 4 hàng. WB: 3 hàng +500, 4 hàng +800. | Pass |
| TC-304 | Hai hàng đầy không liền kề | Cả 2 hàng bị xoá, phần còn lại dồn xuống đúng. | WB: hàng 18 và 16 đầy, hàng 17 thiếu 1 ô: xoá 2 hàng, +300, hàng 17 dồn xuống hàng 18 đúng. | Pass |
| TC-305 | Hàng đầy ở sát đáy (hàng 18) | Xoá đúng, không lỗi mảng. | BB: phần lớn các lần xoá hàng ở hàng 18, không lỗi. WB: Pass. | Pass |
| TC-306 | Hàng đầy ở sát đỉnh (hàng 1) | Xoá đúng, không crash. | WB: hàng 1 đầy được xoá, không crash. Chưa tạo được trạng thái này khi chơi thật. | Pass |
| TC-307 | Hàng thiếu 1 ô | Không bị xoá. | WB: hàng thiếu 1 ô được giữ, điểm và tốc độ không đổi. BB: không có hàng chưa đầy nào bị xoá. | Pass |
| TC-308 | Bấm phím trong lúc hàng đang xoá (~200 ms) | Không crash, không sinh ký tự lạ, phím không thực hiện sai thao tác. | BB: 10 lần bấm W, A, S, D, W, D trong lúc đang xoá hàng: không crash, không ký tự lạ. Các phím được giữ lại và áp lên **khối mới** sau khi xoá xong, không áp lên khối cũ. | Pass |

## FR-04: Giao diện vuông vức
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-401 | Nhìn tổng thể bàn chơi | Mỗi ô nhìn gần hình vuông, không bị dẹt hay cao như hình chữ nhật. | Ảnh chụp, font cỡ 16: mỗi ô `[]` rộng 16 px, cao 16 px, vuông. | Pass |
| TC-402 | Nhìn viền | Viền đều, không đứt, không vỡ khung. | Ảnh chụp: viền liền, không đứt. | Pass |
| TC-403 | Nhìn panel bên phải | Không đè lên bàn chơi. Cách bàn chơi một khoảng cố định. | BB: bàn chơi ở cột 0–29, panel bắt đầu từ cột 33, cách 3 cột ở mọi trạng thái. | Pass |
| TC-404 | Đổi cỡ chữ console | Khung vẫn cân đối. | Font cỡ 28: ô 26×28 px. Font cỡ 10: ô 10×10 px. Khung vẫn cân đối. | Pass |

## FR-05: Xoay khối
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-501 | Bấm W trên khối T, 4 lần | Xoay đủ 4 hướng, về hướng ban đầu sau 4 lần. | WB: xoay khối T 4 lần thì về hướng ban đầu. BB: bấm W đổi hướng khối T. | Pass |
| TC-502 | Xoay khối I giữa bàn | Đổi ngang ↔ dọc đúng. | WB: khối I đổi ngang → dọc → ngang đúng. | Pass |
| TC-503 | Xoay khối O | Không thay đổi hình dạng và vị trí. | WB: khối O giữ nguyên hình và vị trí. | Pass |
| TC-504 | Xoay sát tường trái và phải | Không xuyên tường. Nếu không xoay được thì khối giữ nguyên (hoặc kick vào nếu có wall kick). | WB: xoay khối I dọc sát tường trái và phải bị từ chối, khối giữ nguyên. Game không có wall kick. | Pass |
| TC-505 | Xoay khi sát khối đã cố định | Không đè lên khối cố định. | WB: xoay vào ô đã có khối bị từ chối. | Pass |
| TC-506 | Xoay sát đáy | Không ra ngoài khung. | WB: xoay sát đáy bị từ chối, khối không ra ngoài khung. | Pass |
| TC-507 | Xoay khối T, để chạm đáy, đợi khối T kế tiếp | Khối T mới sinh ra ở **hướng gốc**. Đây là lỗi hiện có, hay mang hướng cũ. | BB: trong 107 khối, T sinh ra ở hướng đã xoay **8/15 lần** (I 5/8, S 12/16, Z 14/19, J 7/13, L 15/22). WB: sau khi xoay, mẫu `blocks[2]` không về hướng gốc. Nguyên nhân: `rotateBlock()` ghi đè lên mẫu `blocks[b]`. Bấm R cũng không đặt lại hướng. | **Fail** |
| TC-508 | Xoay khối 3×3 (T, S, Z, J, L) tại chỗ | Khối xoay quanh tâm, không bị dịch lệch vị trí. | WB: 4 hướng của T, S, Z, J, L trải ra cả khung 4×4 (hàng 0–3, cột 0–3) thay vì nằm gọn trong khung 3×3, nên khối bị lệch 1 ô khi xoay. Nguyên nhân: xoay cả ma trận 4×4. | **Fail** |

## FR-06: Tăng tốc
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-601 | Xoá 1 hàng, quan sát tốc độ rơi | Rơi nhanh hơn rõ rệt so với trước. | BB: panel đổi 500 → 480 ms sau khi xoá 1 hàng, đúng thiết kế. Ghi chú: 20 ms (4%) khó thấy bằng mắt, nên sửa kỳ vọng "rõ rệt" thành "Fall speed: 480 ms". | Pass |
| TC-602 | Xoá liên tiếp nhiều hàng (≥ 20) | Tốc độ tăng dần, dừng ở mức nhanh nhất 100 ms, không nhanh hơn nữa. | BB: tốc độ giảm 20 ms mỗi hàng, tới hàng thứ 20 là 100 ms, hàng thứ 21 vẫn 100 ms. WB: xoá 25 hàng vẫn 100 ms. | Pass |
| TC-603 | Xoá 4 hàng một lần | Tốc độ tăng tương ứng với 4 hàng. | WB: xoá 4 hàng: 500 → 420 ms. BB: xoá 3 hàng: 440 → 380 ms. | Pass |
| TC-604 | Nhấn R sau khi đã tăng tốc | Tốc độ về 500 ms. | BB: bấm R khi tốc độ là 280 ms: về 500 ms, đo được 494 và 507 ms. | Pass |
| TC-605 | Không xoá hàng nào | Tốc độ không đổi. | BB: 6 khối đầu cố định mà không xoá hàng, tốc độ giữ 500 ms. WB: Pass. | Pass |

## NFR-01: OOP (chạy sau khi dev làm xong)
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-O01 | Đọc code | Có `class Blocks`, `virtual rotate()`, destructor ảo, và 7 lớp con kế thừa. | Code tại `3771e1e` chưa có `class Blocks`, `virtual` hay `new`/`delete`. NFR-01 chưa được làm. | **Fail** |
| TC-O02 | Chạy lại TC-501 đến TC-508 | Tất cả đạt, hành vi xoay của từng loại khối đúng. | Chưa áp dụng vì NFR-01 chưa làm. Kết quả xoay của code hiện tại xem TC-501 đến TC-508. | Không áp dụng |
| TC-O03 | Chơi 30 phút, theo dõi bộ nhớ | Không rò rỉ bộ nhớ (kiểm tra `new` và `delete`). | Chưa áp dụng vì NFR-01 chưa làm. Ghi chú: bộ nhớ riêng 786 KB → 807 KB sau 107 khối, số handle 48 → 48. | Không áp dụng |

## NFR-02: Không nhấp nháy, không lệch
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-N01 | Chơi liên tục 5 lượt (Game Over → R) | Không ký tự lạ, không lệch viền. | BB: 6 lần Game Over → R: khung đủ, mép phải panel thẳng ở cột 63, không ký tự thừa dưới bàn chơi. | Pass |
| TC-N02 | Điểm tăng từ 1 chữ số lên nhiều chữ số | Panel không sót chữ số cũ, viền phải không lệch. | BB: điểm tăng từ 0 lên 2500. Dòng Score không còn chữ số cũ, ký tự viền phải \| vẫn đúng cột. | Pass |
| TC-N03 | Quan sát khi khối di chuyển nhanh (giữ S, A, D) | Không nhấp nháy rõ rệt, không để lại vệt khối cũ. | BB: đọc màn hình khoảng 60 lần/giây trong hơn 2.600 khung hình. Không có vệt khối cũ. Có vài khung bị xé tạm thời (6 hoặc 9 ô thay vì 4 hoặc 8), khung kế tiếp tự đúng. Không thấy nhấp nháy trên ảnh chụp. | Pass |
| TC-N04 | Quan sát khi xoá hàng | Không giật hình hay vỡ khung. | BB: hơn 30 lần xoá hàng: 1/2.675 khung đọc được ký tự vẽ dở, không thấy vỡ khung. | Pass |
| TC-N05 | Chuyển Start → Playing → Pause → Playing → Game Over → Restart | Màn hình chuyển sạch, không còn ký tự màn trước. | BB: Start → Playing → Pause → Playing → Game Over → Restart: màn hình cuối mỗi bước sạch. Ghi chú: 100 ms sau khi bấm R, bàn chơi vẫn đang vẽ dở (hàng 0–4 trống, chưa có panel), khung sau thì đủ. | Pass |
| TC-N06 | Con trỏ nhấp nháy | Con trỏ bị ẩn trong lúc chơi. | BB: `GetConsoleCursorInfo` trả `bVisible = 0` khi đang chơi. | Pass |

## Trạng thái game
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-S01 | Bấm Space khi đang chơi | Tạm dừng, khối không rơi. | BB: Status đổi thành PAUSED, màn hình không đổi trong 1,5 s (88 lần đọc). | Pass |
| TC-S02 | Bấm Space lần nữa | Tiếp tục từ đúng vị trí cũ. | BB: tiếp tục từ đúng vị trí cũ, rơi lại sau 441 và 492 ms. | Pass |
| TC-S03 | Bấm W, A, S, D lúc đang tạm dừng | Khối không di chuyển. | BB: bấm W, A, S, D khi đang tạm dừng, khối không đổi. | Pass |
| TC-S04 | Bấm C | Thoát chương trình, màn hình sạch. | BB: thoát với mã 0. Màn hình chỉ còn dòng "Cam on ban da choi Tetris 2026!". Bấm C ở màn Start, khi Pause và ở Game Over cũng thoát với mã 0. | Pass |
| TC-S05 | Bấm phím ngoài danh sách, hoặc chữ hoa (Caps Lock) | Không crash. Ghi lại xem có nhận W, A, S, D chữ hoa không. | BB: W, A, S, D chữ hoa đều được nhận (xoay, trái 2, phải 4, xuống 4). Các phím x, 1, !, ?, / không gây crash. | Pass |
