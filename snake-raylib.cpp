#include <raylib.h>
#include <vector>
using namespace std;

struct Snake_Cell
{
	int Col_Snake; // khi chạy rắn thay đổi toạ độ nên không dùng const, lưu rắn thành ô
	int Row_Snake;
	// Hướng đi của rắn, default 0 0 để đứng yên khi chưa nhấn phím wasd bắt đầu chơi 
};

bool Collision(int Col, int Row, int check_Col_Snake, int check_Row_Snake) {
	if (check_Col_Snake >= 0 && check_Col_Snake < Col && check_Row_Snake >= 0 && check_Row_Snake < Row) return false;
	else return true;

}
int main() {
	const int Cell_Size = 20; // kích thước ô
	const int Col = 60; // số cột
	const int Row = 34; // số hàng 
	const int Width = Col * Cell_Size;
	const int Height = Row * Cell_Size;
	int dirCol = 0; // Hướng di chuyển của rắn, di chuyển bằng cách thay đổi toạ độ đầu rắn bằng cách + - 1 đơn vị trên trục Ox hay Oy 
	int dirRow = 0;
	bool isStarted = false; // cho trạng thái game là false, ko lệnh nào thực thi cho đến khi nó đổi thành true (chặn dùng S ngay mới đầu vào)

	/* Truy về ô gần giữa.Với số chẵn sẽ là ô đầu của nửa sau (vd 10 / 2 = 5 = > chỉ số của ô thứ 6 (vẫn là 1 ô giữa vì số ô là chẵn sẽ ko có ô giữa tuyệt đối,
không cần - 1 cho chỉ số vì vẫn truy ra ô giữa (chỉ số 4 cho ô thứ 5). Số lẻ vì theo kiểu int sẽ làm tròn xuống.VD: 5 / 2 = 2.5 -> 2 => chỉ số của
ô giữa tuyệt đối. Chỉ số ô chạy từ 0 -> số ô - 1*/
	vector<Snake_Cell> snake; // snake[0] sẽ là đầu, khởi tạo vector snake kiểu dữ liệu Snake_Cell;
	int Head_Col_Snake = (Col / 2);
	int Head_Row_Snake = (Row / 2);
	for (int i = 0; i < 4; i++) {
		Snake_Cell cell;
		cell.Col_Snake = Head_Col_Snake;
		cell.Row_Snake = Head_Row_Snake + i;
		snake.push_back(cell);
	}
	
	// Biến delta time => sau bao nhiêu giây rắn đi được bao nhiêu ô, chứ ko phải theo frame (như v fps cao rắn đi nhanh hơn fps thấp)
	double moveTimer = 0; // Thời gian 1 frame trôi qua
	double moveInterval = 0.1; // sau 0.1 giây rắn nhích

	InitWindow(Width, Height, "Snake - raylib"); // full screen nhưng sẽ bị che bởi thanh taskbar, mốt dùng ToggleFullscreen().
	SetTargetFPS(60); // set fps 60, lệnh thiết lập 1 lần


	while (!WindowShouldClose())
	{
		// Lệnh điều khiển, thay đổi vị trí dựa vào cộng trừ vô x, y. delta time  + bù trừ để tính tốc độ di chuyển là bao nhiêu ô / giây, ko phải trên frame để tránh fps cao thì đi nhanh
		if (IsKeyPressed(KEY_A) && dirCol != 1) {
			dirCol = -1;
			dirRow = 0;
			isStarted = true; // chuyển sang true để cho phép phím S có thể bật 
		}
		if (IsKeyPressed(KEY_D) && dirCol != -1) {
			dirCol = 1;
			dirRow = 0;
			isStarted = true;
		}
		if (IsKeyPressed(KEY_W) && dirRow != 1) {
			dirCol = 0;
			dirRow = -1;
			isStarted = true;
		}
		if (isStarted) {
			if (IsKeyPressed(KEY_S) && dirRow != -1) {
				dirCol = 0;
				dirRow = 1;
			}
		}
	
		if(isStarted) moveTimer += GetFrameTime(); //chưa đủ interval chưa nhích, cộng dồn lên cho đến khi đủ
		// Vì IsKeyPressed() chỉ trả đúng duy nhất 1 frame, nên nếu lồng chung điều kiện trên thì nó sẽ cộng đúng 1 lần, rắn cx ko thể di chuyển do ko thoả điều kiện
		int check_Col_Snake = snake[0].Col_Snake + dirCol;
		int check_Row_Snake = snake[0].Row_Snake + dirRow;
		
		if (moveTimer >= moveInterval) {
			// Chặn rắn ra khỏi khung hình
			if (!Collision(Col, Row, check_Col_Snake, check_Row_Snake)) {
				// >= thì nhích, sau đó trừ phần lố để cộng dồn cho lần sau, tránh tình trạng reset, rắn sẽ cứ hao hụt thêm thời gian -> đi chậm hơn 
				Snake_Cell New_Cell;
				New_Cell.Col_Snake = check_Col_Snake; 
				New_Cell.Row_Snake = check_Row_Snake;
				snake.insert(snake.begin(), New_Cell); // chèn đầu mới sau khi check vào ngay phần tử đầu tiên luôn 
				snake.pop_back(); // gạt phần đuôi ra trước khi vẽ, mốt xử lý ăn mồi sau, chèn isStarted vào phòng rắn tự mất thân khi chưa chơi (đã chèn ở moveTimer)
			}
			moveTimer -= moveInterval; // nếu ko hàm hàm này sẽ chạy ngay từ lúc mở trang, moveTimer sẽ bị trừ đi tới âm vô cùng 
		}


		BeginDrawing();
		ClearBackground(BLACK);
		DrawText(TextFormat("len: %d", (int)snake.size()), 10, 10, 20, WHITE); // testing 
		DrawText(TextFormat("head: (%d, %d)", snake[0].Col_Snake, snake[0].Row_Snake), 10, 35, 20, WHITE);
		// Vẽ lưới 
		for (int x = 0; x <= Width; x += Cell_Size) {
			DrawLine(x, 0, x, Height, DARKGRAY); // kẻ hàng dọc, cú pháp trong hàm x1, y1, x2, y2, màu
		}
		for (int y = 0; y <= Height; y += Cell_Size) {
			DrawLine(0, y, Width, y, DARKGRAY); //kẻ hàng ngang 
		}
		// Note kiến thức: Tọa độ của ô = chỉ số cột (bắt đầu từ 0) => tính bằng cột số bao nhiêu - 1, ví dụ cột thứ 4 có chỉ số là 3.

		for (const auto& cell : snake) {
			DrawRectangle(cell.Col_Snake * Cell_Size, cell.Row_Snake * Cell_Size, Cell_Size, Cell_Size, GREEN);
		}
		EndDrawing();
	}


	CloseWindow();
	return 0;
}