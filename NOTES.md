# Ghi chú học lập trình game (C++ / raylib)

## 1. Cài đặt môi trường
- Cài raylib bằng vcpkg:
  ```
  .\bootstrap-vcpkg.bat
  .\vcpkg integrate install
  .\vcpkg install raylib:x64-windows
  ```
- **Vì sao phải có `.\`?** PowerShell không tự chạy file ở thư mục hiện tại, nên phải chỉ rõ.
- Visual Studio phải build ở **x64** vì đã cài `raylib:x64-windows`.
- IntelliSense có thể báo lỗi `cannot open raylib.h` dù build vẫn chạy: đổi bộ lọc Error List sang *Build Only* để xem lỗi thật.

## 2. Khung chương trình raylib
```cpp
InitWindow(w, h, "title");
SetTargetFPS(60);
while (!WindowShouldClose()) {   // game loop
    BeginDrawing();
    ClearBackground(BLACK);
    // vẽ ở đây
    EndDrawing();
}
CloseWindow();
```
- **Game loop**: mỗi vòng là 1 frame. Vòng lặp tự quay ~60 lần/giây, **không phụ thuộc phím bấm**; phím chỉ quyết định kết quả các câu `if` trong mỗi vòng.
- **Thứ tự trong vòng lặp**: input → cập nhật → chặn/va chạm → **vẽ (cuối cùng)**. Vẽ sau cùng để người chơi chỉ thấy trạng thái đã xử lý xong. (Nếu vẽ trước khi chặn viền, hình sẽ lẹm ra ngoài đúng bằng 1 bước di chuyển.)
- Thứ vẽ sau sẽ **đè lên** thứ vẽ trước (nền → lưới → rắn).

## 3. Hệ tọa độ
- Gốc (0, 0) ở **góc trên trái**; x tăng sang phải, **y tăng đi xuống**.
- Đơn vị là pixel.
- `DrawRectangle(x, y, rộng, cao, màu)`: (x, y) là **góc trên trái** của hình, không phải tâm.
- Căn giữa: `x = screenWidth / 2 - size / 2`.
- **Không gõ cứng số**: dùng biến/hằng số để đổi kích thước cửa sổ mà mọi thứ tự khớp.

## 4. C++ cơ bản đã gặp
- `const`: giá trị không đổi sau khi khai báo. Bảo vệ khỏi sửa nhầm, code dễ đọc, thay cho "số ma thuật".
- `struct`: gom dữ liệu liên quan, truy cập từng biến bằng dấu `.` (ví dụ `head.Col_Snake`).
- Chia `int` cắt phần lẻ: `5 / 2 = 2`.
- `switch` hợp với **một biến** có nhiều giá trị rời rạc (ví dụ trạng thái game). Không hợp để kiểm tra nhiều phím độc lập, vì `switch` chỉ chọn một nhánh mà ta cần nhiều `if` độc lập (đi chéo = giữ 2 phím).
- Biến khai báo trong `for` chỉ sống trong vòng `for` đó.
- `struct` và `class` gần như giống nhau (khác mặc định public/private). Bắt đầu bằng `struct`, khi có nhiều hàm xoay quanh cùng dữ liệu thì refactor thành `class`.

## 5. Cách máy chạy code
- Chạy từng dòng **từ trên xuống**, hết vòng thì quay lại đầu.
- Máy không nhớ "ý định", chỉ biết giá trị biến **tại thời điểm đọc tới dòng đó**.
- Muốn một giá trị ảnh hưởng đoạn nào thì phải gán **trước** đoạn đó (như chỉnh lửa trước khi nấu).
- `IsKeyDown(k)`: true ở **mọi frame** khi đang giữ. `IsKeyPressed(k)`: true **đúng 1 frame** khi vừa nhấn.

## 6. FPS và delta time
- Nếu mỗi frame cộng cố định `speed`, thì tốc độ thực = `speed × FPS`. Đổi FPS là đổi tốc độ, máy yếu chạy chậm, máy mạnh chạy nhanh.
- Giải pháp: `GetFrameTime()` trả số giây của frame vừa rồi; để `speed` tính theo pixel/giây rồi nhân với nó.
- Snake dùng **bộ đếm giờ**: cộng dồn `GetFrameTime()`, đủ `moveInterval` thì tiến 1 ô rồi trừ lại.

## 7. Quyết định thiết kế: lưu vị trí theo Ô, không theo Pixel
**Quyết định:** đầu rắn (và thân, mồi) lưu bằng chỉ số ô `(col, row)`. Chỉ khi vẽ mới đổi sang pixel: `x = col * Cell_Size`.

**Vì sao:**
1. **So sánh chính xác.** Ăn mồi chỉ là `head.col == food.col && head.row == food.row`. Nếu lưu pixel, rắn và mồi có thể lệch vài pixel và không bao giờ "trùng" đúng, phải viết thêm logic khoảng cách rất rối.
2. **Di chuyển đơn giản.** Rắn Nokia nhảy từng ô: tiến 1 ô là `col += 1`, không phải `x += Cell_Size`.
3. **Tách logic khỏi hiển thị.** Luật game chạy trên lưới; pixel chỉ là chuyện vẽ. Đổi `Cell_Size` (zoom to/nhỏ) thì logic không phải sửa.
4. **Dễ kiểm tra biên.** Hợp lệ khi `0 <= Col_Snake < Col` và `0 <= Row_Snake < Row`. Không cần nhớ kích thước pixel.

**Lỗi đã gặp:** lúc đầu gán `x_Snake = (Col/2 - 1) * Cell_Size`, tức lưu pixel trong biến "ô". Vẽ vẫn đúng nhưng sẽ rối khi di chuyển và so sánh. Sửa: biến chỉ lưu chỉ số ô, phép nhân đặt trong `DrawRectangle`.

**Chỉ số ô:**
- Chạy từ `0` đến `Col - 1` (không phải `Col`). Ô `(Col, Row)` nằm ngoài cửa sổ.
- Kiểm tra: `(0, 0)` = góc trên trái; `(Col-1, Row-1)` = góc dưới phải.
- Số cột chẵn thì không có ô giữa tuyệt đối; `Col / 2` chọn ô ngay sau tâm.

## 8. Vẽ lưới
- Đường dọc: `DrawLine(x, 0, x, Height, màu)`, `x` chạy từ 0 đến `Width`, bước `Cell_Size`.
- Đường ngang: `DrawLine(0, y, Width, y, màu)`, `y` chạy từ 0 đến `Height`.
- Mẹo nhớ: đường chạy theo hướng nào thì dùng kích thước của hướng đó (dọc = `Height`, ngang = `Width`).
- Dùng `<=` để có đường ở mép phải/dưới. Lưới chỉ để nhìn, không ảnh hưởng logic.
- Cửa sổ tính từ `Cell_Size × Col/Row` nên luôn vừa khít lưới. 96x54 ô 20px = 1920x1080 bị taskbar che; tạm dùng 60x34.

## 9. Git
- `git init` phải đứng **đúng thư mục project** (lỗi Permission denied là do đứng ở System32).
- `.gitignore`: `.vs/`, `x64/`, `Debug/`, `Release/`, `*.user`
- Quy trình mỗi bước nhỏ: `git add .` → `git commit -m "..."` → `git push`
- Message commit ngắn, đúng việc vừa làm.
- Lỗi 403 khi push: Windows lưu sai tài khoản GitHub. Xóa `git:https://github.com` trong Credential Manager rồi đăng nhập lại.

## 10. Cách học (nguyên tắc)
- Học tới đâu làm tới đó, ~20% học / 80% code.
- Làm game nhỏ và **hoàn thành**, không sa đà dự án to.
- Tự viết, tự suy luận trước, bí mới hỏi.
- Làm xong Snake mới làm Pong.

## 11. Tiến độ Snake
- [x] Cửa sổ, hằng số lưới
- [x] Vẽ lưới
- [x] Đầu rắn lưu theo ô, vẽ ở giữa
- [x] Di chuyển bằng bộ đếm giờ + đổi hướng bằng phím
- [X] Thân rắn (`std::vector<Snake_Cell>`)
- [X] Mồi và ăn mồi
- [ ] Thua cuộc (đụng tường, đụng thân)
- [ ] Điểm số, Game Over, chơi lại (`enum GameState` + `switch`)
- [ ] Hàng đợi phím
- [ ] Mồi to 

## NOTE:
- Truy về ô gần giữa: Với số chẵn sẽ là ô đầu của nửa sau (vd 10 / 2 = 5 = > chỉ số của ô thứ 6 => vẫn là 1 ô giữa vì số ô là chẵn sẽ ko có ô giữa tuyệt đối), không cần - 1 cho chỉ số vì vẫn truy ra ô giữa (chỉ số 4 cho ô thứ 5). Số lẻ vì theo kiểu int sẽ làm tròn xuống.VD: 5 / 2 = 2.5 -> 2 => chỉ số của ô giữa tuyệt đối. Chỉ số ô chạy từ 0 -> số ô - 1.
- Tọa độ của ô = chỉ số cột (bắt đầu từ 0) => tính bằng cột số bao nhiêu - 1, ví dụ cột thứ 4 có chỉ số là 3. 

## 12. Cho rắn di chuyển (bộ đếm giờ)
**Ý tưởng:** rắn nhảy từng ô, cứ `moveInterval` giây tiến 1 ô, không tiến theo frame.

```cpp
moveTimer += GetFrameTime();            // mọi frame, ngoài khối phím
if (moveTimer >= moveInterval) {
    head.Col_Snake += head.dirCol;
    head.Row_Snake += head.dirRow;
    moveTimer -= moveInterval;          // TRỪ, không gán về 0
}
```

- **Đồng hồ cát:** `moveTimer` tăng dần bằng thời gian thật của frame; đầy mốc thì rắn bước.
- **Trừ thay vì gán 0:** giữ phần dư để nhịp trung bình không bị chậm dần.
- **Độ lệch tối đa ~1 frame** (16ms ở 60 FPS), mắt không thấy. Rắn tiến ngay trong frame đồng hồ vượt mốc.
- **Hướng đi:** lưu bằng 2 số `dirCol`, `dirRow` ∈ {-1, 0, 1}. Phải (1,0), trái (-1,0), lên (0,-1), xuống (0,1). Tiến chỉ cần cộng cả hai, một chỗ duy nhất.
- **Phím chỉ đổi hướng**, dùng `IsKeyPressed`. Chặn quay đầu: nhận Trái khi `dirCol != 1`, Phải khi `dirCol != -1`, Lên khi `dirRow != 1`, Xuống khi `dirRow != -1`.

**Lỗi đã gặp:**
1. Đặt bộ đếm giờ **trong** khối `if (IsKeyPressed...)`: phím chỉ `true` 1 frame nên đồng hồ chỉ cộng 1 lần, rắn đứng yên. Bài học: đồng hồ và việc tiến phải chạy **mọi frame**, ngoài khối phím.
2. Khối W/S chỉ cộng cột mà quên hàng. Bài học: gom phần tiến vào một chỗ, cộng cả hai.
3. Cộng `GetFrameTime()` 2 lần/frame, rắn nhanh gấp đôi. Bài học: mỗi frame chỉ cộng đồng hồ một lần.
4. `SetTargetFPS` đặt trong vòng lặp. Bài học: lệnh thiết lập một lần thì đặt sau `InitWindow`.

**Còn lại (biết trước):** rắn chưa bị chặn biên; bấm 2 phím nhanh trong 1 nhịp có thể quay đầu 180° (cần hàng đợi phím).

### Cập nhật: chặn biên và sửa bộ đếm giờ
- Chặn biên tạm thời bằng clamp sau khi tiến:
  ```cpp
  if (head.Col_Snake < 0) head.Col_Snake = 0;
  if (head.Col_Snake >= Col) head.Col_Snake = Col - 1;
  ```
  (Chỉ số hợp lệ `0..Col-1`.) Sau này đổi thành Game Over khi chạm biên.
- **Lỗi nhẹ:** cấu trúc `if (timer < interval) timer += dt; else {tiến}` làm frame tiến không được cộng dt, mỗi bước chậm thêm 1 frame. Cách đúng: **cộng mọi frame**, rồi `if (timer >= interval)`.

### Lỗi quay đầu 180° và hàng đợi phím
- `else if` chỉ chặn được **hai phím trong cùng một frame**, không chặn được lỗi này.
- **Nguyên nhân thật:** hai phím nằm ở hai frame khác nhau trong cùng một nhịp tiến. Kiểm tra quay đầu dựa trên hướng *vừa gán*, không phải hướng rắn *thực sự đang đi*.
- **Cách giải quyết:** hàng đợi phím (FIFO, `std::queue`). Bấm phím thì đẩy vào hàng đợi; mỗi lần rắn tiến thì lấy ra **một** hướng. Kiểm tra quay đầu so với hướng cuối trong hàng đợi (rỗng thì so với hướng đang đi). Giới hạn ~2 phần tử.
- Việc cần làm sau: cài đặt hàng đợi khi làm thân rắn; tách `dirCol`/`dirRow` ra khỏi `Snake_Cell`.

- [x] Di chuyển bằng bộ đếm giờ + đổi hướng bằng phím
- [x] Chặn biên tạm thời (sẽ đổi thành Game Over)
- [ ] Hàng đợi phím chống quay đầu 180° // Mục tiêu buổi sau

## 13. Thân rắn bằng std::vector
**Ý tưởng:** thân là `vector<Snake_Cell>`, `snake[0]` là đầu. Mỗi lần tiến: thêm ô đầu mới ở vị trí 0 (`insert`), bỏ ô đuôi (`pop_back`). Thân "trườn" theo mà không phải dịch từng đốt. Bỏ `pop_back` = rắn dài ra (dùng cho ăn mồi).

**Quyết định thiết kế:**
- Đầu = `[0]`: đọc tự nhiên, `pop_back` xóa đuôi nhanh; `insert` ở đầu phải dịch phần tử nhưng rắn vài trăm đốt thì không đáng kể.
- Hướng đi (`dirCol`, `dirRow`) thuộc về **cả con rắn**, không phải từng ô → tách khỏi `Snake_Cell`.
- Vẽ thân: `for (const auto& cell : snake)`.

## 14. `auto`, `&`, `const`
- `auto x`: copy từng phần tử, sửa không ảnh hưởng gốc.
- `auto& x`: tham chiếu, là tên thứ hai của phần tử gốc, sửa được gốc, không copy.
- `const auto& x`: tham chiếu chỉ đọc. Mặc định cho vòng lặp chỉ đọc.

## 15. Lỗi đã gặp (buổi thân rắn)
1. **Khởi tạo vector trong vòng `while`:** rắn bị đặt lại 60 lần/giây nên đứng yên. Bài học: thiết lập một lần thì đặt ngoài vòng lặp.
2. **Rắn dài ra khi chưa chơi:** hướng (0,0), khối tiến vẫn chạy, `insert` thêm ô chồng lên đầu mà `pop_back` bị chặn. Bài học: gốc vấn đề là khối di chuyển không nên chạy khi chưa bắt đầu (`if (isStarted) moveTimer += ...`), đừng chỉ vá triệu chứng.
3. **Thụt một ô ở viền:** `Collision` đã kẹp vị trí rồi, bên ngoài lại trừ hướng lần nữa → sửa 2 lần. Bài học: một hàm hoặc kiểm tra, hoặc sửa, đừng làm cả hai; nên kiểm tra trước, di chuyển sau.
4. **Khối `insert`/`pop_back` vẫn chạy khi đụng tường:** chèn trùng ô, rắn ngắn dần. Bài học: nếu không tiến được thì bỏ qua cả khối.

## Trạng thái hiện tại (dán đầu chat AI mới)
- Có: lưới, rắn nhiều đốt (vector, đầu = `[0]`), di chuyển bằng bộ đếm giờ, `isStarted`, chặn biên tạm.
- Đang làm: đổi sang "kiểm tra trước, di chuyển sau"; sau đó Game Over thay cho chặn.
- Chưa: mồi và ăn mồi (bỏ `pop_back`), đụng thân, hàng đợi phím (`std::queue`), điểm số, `enum GameState`.
- Lỗi biết trước: bấm 2 phím nhanh trong 1 nhịp có thể quay đầu 180°.
// mới nhất (21/11/26): đã có chặn biên đúng; đang làm mồi, đụng thân, Game Over!

## 16. Mồi và ăn mồi
- Mồi: `struct Food` (cột, hàng, isBig, timeLeft). Chưa cần kế thừa, hai loại mồi chỉ khác thông số.
- **Tạo mồi một lần** (đầu game + lúc vừa ăn), không tạo mỗi frame.
- `Spawn_Food`: `do { random } while (Is_On_Snake(...))` — random ít nhất 1 lần, trúng thân thì random lại.
- Ăn mồi: `ate = đầu mới trùng ô mồi`. Ăn thì **bỏ `pop_back`** (rắn dài thêm 1) và spawn mồi mới.
- Nguyên tắc: hàm **hỏi** (trả bool, không đổi dữ liệu) tách khỏi hàm **làm** (đổi dữ liệu).
- `GetRandomValue` chỉ gọi **sau `InitWindow`**; `SetRandomSeed(time(NULL))` để mỗi lần chạy ra khác nhau.
- Độ phức tạp kiểm tra mồi trùng thân: O(n) mỗi lần thử, chỉ chạy khi ăn mồi, đủ nhanh. Tối ưu sau khi game xong và đo được chậm.
- `Vector2` (float) để dành cho Pong; Snake giữ `int` theo ô.
- O(n) mỗi lần thử, chỉ chạy khi ăn mồi, đủ nhanh; nếu cần thì dùng mảng occupied O(1).

## 17. Lỗi đã gặp (mồi)
1. Random mồi trong vòng `while`: mồi nhảy loạn. Bài học: thiết lập một lần thì đặt ngoài vòng lặp.
2. Hàm dùng trước khi khai báo (`CheckPos`): C++ đọc từ trên xuống.
3. Biến `ate` mang nghĩa ngược điều kiện. Bài học: đổi tên biến thì phải đổi cả biểu thức.
4. Cảnh báo uninitialized: cho giá trị mặc định cho member của struct.

## 18. Rút gọn hàm bool
- `if (cond) return false; else return true;` → `return !cond;`
- De Morgan: `!(a && b)` = `!a || !b`. `Collision` viết thẳng điều kiện ra ngoài lưới bằng `||`.

## NOTES: SAU 18 BƯỚC TRÊN VẪN CÓ VẤN ĐỀ: đầu đi vào ô đuôi (khi không ăn mồi) sẽ bị tính là đụng thân dù về lý thuyết hợp lệ, vì đuôi chưa bị pop_back lúc kiểm tra!!!
## Khi thua, moveTimer không còn tăng, nhưng khối if (moveTimer >= moveInterval) vẫn có thể chạy thêm một lần ở frame ngay sau khi thua nếu đồng hồ còn dư, chặn quay đầu 180 độ khi bấm nhanh 2 phím vẫn chưa xong
## isStarted phải reset khi chơi lại, game over được rồi nhưng chưa có chơi lại, queue phím 


## 19. Đụng thân, Game Over, điểm số
- Thua khi đầu mới **ra ngoài lưới** hoặc **trùng thân**: `Collision(...) || Is_On_Snake(...)`.
- **Kiểm tra trước, di chuyển sau**: kiểm tra TRƯỚC `insert`. Nếu kiểm tra sau, đầu mới đã nằm trong vector nên luôn trùng chính nó.
- Điểm tạm = `snake.size() - Start_Length`. Số 4 gõ cứng nhiều chỗ → dùng `const int Start_Length = 4;`.
- `DrawText(chữ, x, y, cỡ, màu)`; `TextFormat("Score: %d", n)` ghép chuỗi với số (`%d` int, `%f` float, `%.2f`, `%s`). `MeasureText(chữ, cỡ)` để căn giữa chữ.

## 20. enum GameState và switch
- `enum Game_State { MENU, PLAYING, GAME_OVER };` thay cho các biến bool `isStarted`, `isGameOver`. Một biến duy nhất → không có trạng thái vô lý ("đã bắt đầu và đã thua cùng lúc").
- Mỗi trạng thái quyết định phím nào và logic nào chạy.
- **`case` chỉ là nhãn để nhảy vào, không phải khối bị chặn bởi điều kiện.** Thiếu `break;` thì chạy tràn xuống case dưới. Mỗi `case` đều kết thúc bằng `break;`. Dấu `{ }` chỉ giới hạn phạm vi biến.
- Phần vẽ chạy mọi trạng thái nên đặt **ngoài** `switch`. Chỉ có **một cặp** `BeginDrawing`/`EndDrawing` mỗi frame.

## 21. Reset game
- Gom khởi tạo thành hàm `Initiate_Setup(...)`, gọi **hai lần**: trước vòng `while` và khi bấm Enter ở `GAME_OVER`.
- Vector cũ phải `clear()` rồi dựng lại; `Spawn_Food` gọi **sau** khi dựng rắn để mồi không trúng thân.
- **Reset một lần, không mỗi frame**: `GAME_OVER` chạy 60 lần/giây. Gọi reset kèm đổi `state` sang `MENU` thì `case GAME_OVER` không chạy nữa, nên reset chỉ chạy đúng một lần. Gọi thẳng mỗi frame → mồi nhảy loạn, rắn bị kéo về chỗ cũ.
- Biến **cục bộ trùng tên** (vd `vector snake` khai báo lại trong `case`) che biến ngoài, sửa bản sao rồi bị hủy, biến thật không đổi. Dùng tham chiếu `&` để hàm sửa trực tiếp biến gốc (`vector<Snake_Cell>& snake`, `int& dirCol`).
- Quyết định thiết kế: giữ nguyên hiện trường khi thua (để biết thua vì đâu); ẩn mồi ở MENU dù đã random sẵn.

## 22. Lỗi đã gặp (GameState)
1. Khai báo lại `vector snake` trong `case MENU`: sửa bản sao, rắn thật không đổi.
2. Thiếu `break;` → case chạy tràn.
3. `EndDrawing;` thiếu `()` → không gọi gì; `BeginDrawing` gọi 2 lần/frame.
4. Vẽ mồi khi `state == PLAYING` → mồi mất lúc thua. Bài học: nghĩ điều kiện theo ý muốn ("mọi trạng thái trừ MENU" = `!= MENU`).

## 23. Tổ chức code
- Hàm **hỏi** (trả bool, không đổi dữ liệu) tách khỏi hàm **làm**.
- `else if` chỉ chặn 2 phím trong *cùng frame*; lỗi quay đầu 180° nằm ở các frame khác nhau.
- Đo trước khi tối ưu; `Vector2` (float) để dành cho Pong, Snake giữ `int` theo ô.
- File nháp `draft_code.txt` nằm trong `.gitignore`; commit trước khi refactor lớn để có lưới an toàn (`git restore`).

## Trạng thái hiện tại (dán đầu chat mới)
- Có: lưới, rắn vector, di chuyển bằng bộ đếm giờ, ăn mồi, đụng tường/thân = Game Over, điểm, GameState (MENU/PLAYING/GAME_OVER), reset bằng Enter.
- Đang làm: sửa 2 lỗi nhỏ (mồi biến mất khi thua, `EndDrawing`), rồi hàng đợi phím chống quay đầu 180°.
- Chưa: đầu đi vào ô đuôi (tính oan là đụng thân), mồi to đếm lùi, tách file/class, README + GIF + Releases.

## 24. Hàng đợi phím (chống quay đầu 180°)
- **Gốc lỗi:** kiểm tra quay đầu dựa trên hướng *vừa bấm*, không phải hướng rắn *thực sự đi*; hai phím nhanh trong một nhịp lọt qua.
- **Cách sửa:** phím chỉ **xếp hàng**, hướng thực chỉ đổi đúng lúc rắn tiến.
  - Bấm phím: so với `ref` (cuối hàng, hàng rỗng thì so hướng đang đi); hợp lệ và `size() < 2` thì `push`.
  - Rắn tiến: nếu hàng không rỗng, lấy `front()` gán vào hướng rồi `pop()`.
- `std::queue`: `push`, `front`, `back`, `pop` (không trả giá trị), `empty`, `size`. Không có `clear()` → gán queue rỗng.
- Giới hạn 2: người chơi hiếm bấm quá 2 phím/nhịp, và phím khớp với điều đang thấy.
- **Thứ tự quan trọng:** lấy hướng ra khỏi hàng *trước*, rồi mới tính ô đầu mới; ngược lại mỗi cú rẽ trễ một nhịp.
- Reset phải xóa hàng đợi, nếu không phím cũ sót sang ván mới.
- Lỗi đã gặp: tính `check_Col/Row_Snake` trước khi lấy hướng; quên truyền hàng đợi vào hàm reset.