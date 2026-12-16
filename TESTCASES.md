# Danh sách test case (thủ công, chạy trên Windows)

**Điều kiện chung:** build bằng `g++ -Wall -Wextra *.cpp -o tetris.exe` và chạy trên Windows.
**Phím:** W xoay, A trái, S xuống (3 hàng mỗi lần bấm), D phải, Space tạm dừng, R chơi lại, C thoát.
**Bàn chơi:** 26×15 gồm viền, vùng chơi 24 hàng × 13 cột.
**Điểm:** 1/2/3/4 hàng ứng với 100/300/500/800. **Tốc độ:** 500 ms, giảm 20 ms mỗi hàng, tối thiểu 100 ms.

## Thông tin lần kiểm thử
- **Thời gian kiểm thử:** 2026-12-16, 08:40 – 09:36 (GMT+7)
- **Commit được test:** nhánh `main` tại `b078d0b43244dfb167887e627b818ce2ab255520` (`b078d0b`, "Merge pull request #21 from 26730090-congndm-uit/fix/interface_bug", 2026-12-15 14:56)
- **Người test:** Claude Code (theo yêu cầu của nhóm)
- **Môi trường:** Windows 11 Pro 26H2 (build 26300.9457, chưa kích hoạt) chạy trên máy ảo QEMU/KVM, màn hình 1024×768, console `conhost`, font mặc định cỡ 16; g++ 16.2.0 (WinLibs, MinGW-w64 UCRT)
- **Cách test:**
  - **BB (black-box):** chạy `tetris.exe` thật. Một chương trình điều khiển dùng chung console để gửi phím, đọc nội dung màn hình, đo thời gian và chụp màn hình máy ảo. Một bot chơi thật để tạo các trạng thái xoá hàng, tăng tốc và Game Over.
  - **WB (white-box):** chương trình test gọi trực tiếp các hàm thật của game (`removeLine`, `updateScore`, `updateSpeed`, `canMove`, `rotateBlock`, `createBlock`) trên bàn chơi dựng sẵn. Dùng cho những trạng thái khó tạo khi chơi.
- **Tổng kết:** 59 test case: **55 Pass**, **3 Fail** (TC-404, TC-508, TC-O02), 1 Chưa test (TC-B04).
- **So với lần trước:** TC-507 và TC-O01 đã đạt. TC-O02 và TC-O03 test được vì NFR-01 đã làm. TC-404 có lỗi mới. Đã cập nhật kỳ vọng theo bàn chơi mới (26×15) và thêm mục FR-08 (2 test case) cho hiệu ứng Game Over.
- **Lịch sử:**
  - `main@6e34ee5` (2026-12-15, 09:39 – 09:48): 57 test case, 51 Pass, 3 Fail, 2 Không áp dụng, 1 Chưa test.
  - `main@3771e1e` (2026-12-15, 09:08 – 09:14): 53 test case, 47 Pass, 3 Fail, 2 Không áp dụng, 1 Chưa test.

## BASE-01: Nền tảng
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-B01 | Clone repo, chạy `g++ -Wall -Wextra *.cpp -o tetris.exe` | Build thành công, không lỗi. Ghi lại các cảnh báo (nếu có). | Build thành công (exit 0), **0 cảnh báo**. | Pass |
| TC-B02 | Chạy `tetris.exe` | Hiện màn hình Start, không crash. | Hiện màn hình Start, không crash. Ghi chú: build không có `-static` nên phải có 3 DLL của MinGW (`libstdc++-6.dll`, `libgcc_s_seh-1.dll`, `libwinpthread-1.dll`) trong PATH hoặc cạnh exe. Lệnh build trong README và CI có `-static` nên không cần. | Pass |
| TC-B03 | `git status` sau khi build | Không có file `.exe` hay `.o` bị theo dõi (đã có trong `.gitignore`). | `git check-ignore`: `tetris.exe` bị bỏ qua bởi `.gitignore:37 *.exe`, `*.o` bởi `.gitignore:7`. | Pass |
| TC-B04 | Push lên GitHub, xem tab Actions | Workflow build xanh và có artifact `tetris.exe`. | Chưa kiểm tra: GitHub API trả 404 khi không đăng nhập, máy test không có `gh`. Cần xem tab Actions của commit `b078d0b`. | Chưa test |

## FR-01: Lưới và hiển thị
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-101 | Bắt đầu game | Khung 26×15 có viền kín, không thiếu cạnh nào. | BB: khung 30 ký tự × 26 dòng, viền `##` kín 4 cạnh. | Pass |
| TC-102 | Quan sát khối đầu tiên | Khối xuất hiện ở giữa phía trên (x=5, y=1), nằm trong khung. | BB: khối đầu (O) ở hàng 2–3, cột 6–7, đúng x=5, y=1. | Pass |
| TC-103 | Chơi nhiều khối, ghi loại khối xuất hiện | Đủ 7 loại I, O, T, S, Z, J, L, hình đúng mẫu. | BB: trong 200 khối có đủ 7 loại: I=28, O=32, T=26, S=21, Z=37, J=24, L=32. Mọi khối đều khớp hình mẫu. | Pass |
| TC-104 | Nhấn R rồi xem khối đầu | Bàn chơi trống, điểm về 0, khối sinh ra ở đúng vị trí ban đầu. | BB: bấm R giữa ván (điểm 6000, tốc độ 100 ms): bàn trống, điểm 0, tốc độ 500 ms, khối mới ở đỉnh. | Pass |

## FR-02: Khối tự rơi
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-201 | Không bấm phím | Khối tự rơi đều mỗi ~0,5 s. | BB: đo khoảng cách giữa các lần rơi: 493, 521, 504, 506, 506, 506 ms. | Pass |
| TC-202 | Bấm S liên tục | Khối rơi nhanh hơn, dừng đúng ở hàng đáy trong cùng (hàng 24). | BB: mỗi lần bấm S khối rơi 3 hàng, phản hồi sau 30 ms. Bấm liên tục thì dừng đúng ở hàng 24. | Pass |
| TC-203 | Để khối chạm đáy | Khối cố định tại chỗ, khối mới sinh ra. | BB: khối cố định tại đáy, khối mới sinh ở đỉnh. | Pass |
| TC-204 | Xếp khối chồng lên khối khác | Khối dừng ngay trên khối bên dưới, không đè lên. | BB: bot đặt 2.744 khối liên tục, bàn chơi luôn khớp mô phỏng, không có khối đè lên nhau. WB: `canMove` chặn ở đáy và khi có khối bên dưới. | Pass |
| TC-205 | Bấm A, D sát hai tường | Khối không đi xuyên tường trái và phải. | BB: bấm A 10 lần thì khối O dừng ở cột 1–2, bấm D 19 lần thì dừng ở cột 12–13. Không xuyên tường. | Pass |
| TC-206 | Xếp chồng lên tới đỉnh | Hiện Game Over, không crash. | BB: thả khối thẳng xuống liên tục, Game Over sau 12–13 khối. Lặp 7 lần, không crash. | Pass |

## FR-03: removeLine()
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-301 | Lấp đầy 1 hàng | Hàng biến mất, các hàng phía trên rơi xuống 1 ô, viền không bị ảnh hưởng. | BB: 43 lần xoá 1 hàng trong 200 khối, mỗi lần +100. WB: hàng trên dồn xuống 1 ô, viền không đổi. | Pass |
| TC-302 | Lấp đầy 2 hàng liền kề cùng lúc | Cả 2 hàng bị xoá, điểm +300. | BB: 4 lần xoá 2 hàng, mỗi lần +300 (ví dụ 800→1100). WB: Pass. | Pass |
| TC-303 | Lấp đầy 3 và 4 hàng cùng lúc (dùng khối I) | Xoá đúng cả 3 hoặc 4 hàng, điểm +500 và +800. | BB: xoá 3 hàng: 5300→5800 (+500). Xoá 4 hàng gặp 1 lần trong ván 2.744 khối, cộng đúng 800. WB: Pass. | Pass |
| TC-304 | Hai hàng đầy không liền kề | Cả 2 hàng bị xoá, phần còn lại dồn xuống đúng. | WB: hàng 24 và 22 đầy, hàng 23 thiếu 1 ô: xoá 2 hàng, +300, phần còn lại dồn xuống đúng. | Pass |
| TC-305 | Hàng đầy ở sát đáy (hàng 24) | Xoá đúng, không lỗi mảng. | WB: hàng 24 đầy được xoá đúng, không lỗi mảng. | Pass |
| TC-306 | Hàng đầy ở sát đỉnh (hàng 1) | Xoá đúng, không crash. | WB: hàng 1 đầy được xoá, không crash. Chưa tạo được trạng thái này khi chơi thật. | Pass |
| TC-307 | Hàng thiếu 1 ô | Không bị xoá. | WB: hàng thiếu 1 ô được giữ, điểm và tốc độ không đổi. | Pass |
| TC-308 | Bấm phím trong lúc hàng đang xoá (~200 ms) | Không crash, không sinh ký tự lạ, phím không thực hiện sai thao tác. | BB: 25 lần bấm W, A, S, D, W, D trong lúc đang xoá hàng: không crash, không ký tự lạ. Các phím được giữ lại và áp lên **khối mới** sau khi xoá xong. | Pass |

## FR-04: Giao diện vuông vức
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-401 | Nhìn tổng thể bàn chơi | Mỗi ô nhìn gần hình vuông, không bị dẹt hay cao như hình chữ nhật. | Font cỡ 16: mỗi ô `[]` rộng 16 px, cao 16 px, vuông. | Pass |
| TC-402 | Nhìn viền | Viền đều, không đứt, không vỡ khung. | Ảnh chụp: viền liền, không đứt. Panel cao bằng bàn chơi (26 dòng). | Pass |
| TC-403 | Nhìn panel bên phải | Không đè lên bàn chơi. Cách bàn chơi một khoảng cố định. | BB: bàn chơi ở cột 0–29, panel từ cột 33 đến 63, cách 3 cột ở mọi trạng thái. | Pass |
| TC-404 | Đổi cỡ chữ console | Khung vẫn cân đối. | **Lỗi khi mở game lúc font đang lớn:** nếu console chỉ hiện được từ 26 dòng trở xuống (font cỡ 26 và 28 trên màn 1024×768) thì khung bị vỡ: hàng trên cùng bị cuộn mất, panel lệch. Nguyên nhân: `setupConsole()` thu buffer theo chiều cao màn hình, trong khi `draw()` cần ít nhất 27 dòng. Từ 27 dòng trở lên thì khung đúng (đã thử font cỡ 16, 24, 25). Đổi font sang cỡ 10 hoặc 28 khi game đang chạy thì khung vẫn đúng. | **Fail** |

## FR-05: Xoay khối
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-501 | Bấm W trên khối T, 4 lần | Xoay đủ 4 hướng, về hướng ban đầu sau 4 lần. | WB: cả 7 loại khối về hướng ban đầu sau 4 lần xoay. BB: bấm W đổi hướng khối. | Pass |
| TC-502 | Xoay khối I giữa bàn | Đổi ngang ↔ dọc đúng. | WB: khối I đổi ngang → dọc → ngang đúng. | Pass |
| TC-503 | Xoay khối O | Không thay đổi hình dạng và vị trí. | WB: khối O giữ nguyên hình và vị trí. | Pass |
| TC-504 | Xoay sát tường trái và phải | Không xuyên tường. Nếu không xoay được thì khối giữ nguyên (hoặc kick vào nếu có wall kick). | WB: xoay khối I dọc sát tường trái và phải bị từ chối, khối giữ nguyên. Game không có wall kick. | Pass |
| TC-505 | Xoay khi sát khối đã cố định | Không đè lên khối cố định. | WB: xoay vào ô đã có khối bị từ chối. | Pass |
| TC-506 | Xoay sát đáy | Không ra ngoài khung. | WB: xoay sát đáy bị từ chối, khối không ra ngoài khung. | Pass |
| TC-507 | Xoay khối T, để chạm đáy, đợi khối T kế tiếp | Khối T mới sinh ra ở **hướng gốc**. | BB: trong 200 khối, không khối nào sinh ra ở hướng đã xoay. WB: Pass. Lỗi ở lần test trước đã được sửa vì mỗi khối giờ là một đối tượng mới. | Pass |
| TC-508 | Xoay khối 3×3 (T, S, Z, J, L) tại chỗ | Khối xoay quanh tâm, không bị dịch lệch vị trí. | WB: 4 hướng của T, S, Z, J, L trải ra cả khung 4×4 (hàng 0–3, cột 0–3) thay vì nằm gọn trong khung 3×3, nên khối bị lệch khi xoay. Nguyên nhân: `Blocks::rotate()` xoay cả ma trận 4×4. | **Fail** |

## FR-06: Tăng tốc
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-601 | Xoá 1 hàng, quan sát tốc độ rơi | Rơi nhanh hơn rõ rệt so với trước. | BB: panel đổi 500 → 480 ms sau khi xoá 1 hàng, đúng thiết kế. Ghi chú: 20 ms (4%) khó thấy bằng mắt, nên sửa kỳ vọng "rõ rệt" thành "Fall speed: 480 ms". | Pass |
| TC-602 | Xoá liên tiếp nhiều hàng (≥ 20) | Tốc độ tăng dần, dừng ở mức nhanh nhất 100 ms, không nhanh hơn nữa. | BB: tốc độ giảm dần tới 100 ms rồi giữ nguyên tới hết 54 hàng. WB: 20 hàng về 100 ms, 25 hàng vẫn 100 ms. | Pass |
| TC-603 | Xoá 4 hàng một lần | Tốc độ tăng tương ứng với 4 hàng. | WB: xoá 4 hàng: 500 → 420 ms. BB: xoá 2 hàng: 340 → 300 ms. | Pass |
| TC-604 | Nhấn R sau khi đã tăng tốc | Tốc độ về 500 ms. | BB: bấm R khi tốc độ là 100 ms: về 500 ms, đo được 496, 505, 507 ms. | Pass |
| TC-605 | Không xoá hàng nào | Tốc độ không đổi. | BB: 10 khối đầu không xoá hàng, tốc độ giữ 500 ms. WB: Pass. | Pass |

## FR-07: Khối kế tiếp (NEXT)
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-701 | Bắt đầu game, nhìn ô NEXT ở panel bên phải | Ô NEXT hiện một khối đủ 4 ô, đúng hình mẫu, không đè lên phần khác của panel. | BB: ô NEXT ở hàng 19–25 của panel, hiện khối 4 ô, không đè phần khác. | Pass |
| TC-702 | Chơi nhiều khối, so khối vừa sinh ra với ô NEXT ngay trước đó | Khối mới luôn trùng khối đã hiện ở NEXT, kể cả hướng xoay. | BB: chơi 2.744 khối, không lần nào khối sinh ra khác với ô NEXT. Ở tốc độ 100 ms có một phần khối không kịp đọc ô NEXT để so. Ô NEXT không còn xoay theo khối đang rơi. | Pass |
| TC-703 | Quan sát ô NEXT qua nhiều lần đổi khối | Ô NEXT xoá sạch hình cũ, không sót ô, viền ô không lệch. | BB: mọi lần đọc được ô NEXT đều đúng 4 ô, không sót ô của hình cũ. Viền ô thẳng. | Pass |
| TC-704 | Nhấn R giữa ván, và Game Over → R | Sau khi chơi lại, ô NEXT vẫn hiện khối hợp lệ. | BB: sau khi bấm R giữa ván, khi Pause và sau Game Over, ô NEXT vẫn hiện khối hợp lệ. | Pass |

## FR-08: Hiệu ứng Game Over
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-801 | Xếp chồng tới đỉnh, quan sát lúc thua | Màn hình dừng lại, bàn chơi được lấp đầy từ dưới lên, chữ GAME OVER nhấp nháy, rồi chuyển sang màn kết quả. | BB và ảnh chụp: panel hiện GAME OVER, bàn chơi được lấp từ dưới lên, chữ GAME OVER nhấp nháy ở giữa, rồi hiện màn kết quả với đúng điểm. | Pass |
| TC-802 | Bấm R, W, A, S, D, Space trong lúc hiệu ứng chạy | Phím bị bỏ qua, màn kết quả vẫn hiện, không crash. | BB: bấm R, W, A, S, D, Space, R trong lúc hiệu ứng chạy: phím bị bỏ qua, màn kết quả vẫn hiện, tiến trình vẫn chạy. | Pass |

## NFR-01: OOP (chạy sau khi dev làm xong)
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-O01 | Đọc code | Có `class Blocks`, `virtual rotate()`, destructor ảo, và 7 lớp con kế thừa. | Có `class Blocks` với `virtual rotate()` và destructor ảo, 7 lớp con `BlockI/O/T/S/Z/J/L`. `BlockO` ghi đè `rotate()`. WB kiểm bằng `type_traits`: Pass. | Pass |
| TC-O02 | Chạy lại TC-501 đến TC-508 | Tất cả đạt, hành vi xoay của từng loại khối đúng. | TC-501 đến TC-507 đạt, **TC-508 không đạt**. | **Fail** |
| TC-O03 | Chơi 30 phút, theo dõi bộ nhớ | Không rò rỉ bộ nhớ (kiểm tra `new` và `delete`). | BB: bot chơi liên tục 30 phút, xoá 2.799 hàng, không crash. Bộ nhớ riêng 778 KB → 762 KB (cao nhất 831 KB, không tăng dần), số handle giữ ở 48. Đọc code: mỗi khối tạo bằng `new` đều được `delete` khi đổi khối, khi chơi lại và khi thoát. | Pass |

## NFR-02: Không nhấp nháy, không lệch
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-N01 | Chơi liên tục 5 lượt (Game Over → R) | Không ký tự lạ, không lệch viền. | BB: 5 lần Game Over → R: khung đủ, mép phải panel thẳng ở cột 63, không ký tự thừa. | Pass |
| TC-N02 | Điểm tăng từ 1 chữ số lên nhiều chữ số | Panel không sót chữ số cũ, viền phải không lệch. | BB: điểm tăng từ 0 lên 6000. Dòng Score không còn chữ số cũ, viền phải vẫn đúng cột. | Pass |
| TC-N03 | Quan sát khi khối di chuyển nhanh (giữ S, A, D) | Không nhấp nháy rõ rệt, không để lại vệt khối cũ. | BB: đọc màn hình 10 giây khi khối rơi và hơn 4.600 khung hình khi bot chơi: không có vệt khối cũ, không có khung hỏng. | Pass |
| TC-N04 | Quan sát khi xoá hàng | Không giật hình hay vỡ khung. | BB: 69 lần xoá hàng: không có khung nào vỡ hay có ký tự vẽ dở. | Pass |
| TC-N05 | Chuyển Start → Playing → Pause → Playing → Game Over → Restart | Màn hình chuyển sạch, không còn ký tự màn trước. | BB: Start → Playing → Pause → Playing → Game Over → Restart: màn hình cuối mỗi bước sạch. | Pass |
| TC-N06 | Con trỏ nhấp nháy | Con trỏ bị ẩn trong lúc chơi. | BB: `GetConsoleCursorInfo` trả `bVisible = 0` khi đang chơi. | Pass |

## Trạng thái game
| ID | Bước | Kết quả mong đợi | Kết quả thực tế | Pass/Fail |
|---|---|---|---|---|
| TC-S01 | Bấm Space khi đang chơi | Tạm dừng, khối không rơi. | BB: Status đổi thành PAUSED, màn hình không đổi trong 1,5 s (95 lần đọc). | Pass |
| TC-S02 | Bấm Space lần nữa | Tiếp tục từ đúng vị trí cũ. | BB: tiếp tục từ đúng vị trí cũ, rơi đều lại sau mỗi 507 và 505 ms. | Pass |
| TC-S03 | Bấm W, A, S, D lúc đang tạm dừng | Khối không di chuyển. | BB: bấm W, A, S, D khi đang tạm dừng, khối không đổi. | Pass |
| TC-S04 | Bấm C | Thoát chương trình, màn hình sạch. | BB: thoát với mã 0. Màn hình chỉ còn dòng "Cam on ban da choi Tetris 2026!". Bấm C ở màn Start, khi Pause và ở Game Over cũng vậy. | Pass |
| TC-S05 | Bấm phím ngoài danh sách, hoặc chữ hoa (Caps Lock) | Không crash. Ghi lại xem có nhận W, A, S, D chữ hoa không. | BB: W, A, S, D chữ hoa đều được nhận (xoay, trái 2, phải 4, xuống 3). Các phím x, 1, !, ?, / không gây crash. | Pass |
