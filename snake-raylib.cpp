#include <raylib.h>

struct Snake_Cell
{
	int Col_Snake; // khi chạy rắn thay đổi toạ độ nên không dùng const, lưu rắn thành ô
	int Row_Snake;
	// Hướng đi của rắn, default 0 0 để đứng yên khi chưa nhấn phím wasd bắt đầu chơi 
	int dirCol = 0; // Hướng di chuyển của rắn, di chuyển bằng cách thay đổi toạ độ đầu rắn bằng cách + - 1 đơn vị trên trục Ox hay Oy 
	int dirRow = 0;
};

int main() {
	const int Cell_Size = 20; // kích thước ô
	const int Col = 60; // số cột
	const int Row = 34; // số hàng 
	const int Width = Col * Cell_Size;
	const int Height = Row * Cell_Size;
	Snake_Cell head;
	/* Truy về ô gần giữa.Với số chẵn sẽ là ô đầu của nửa sau (vd 10 / 2 = 5 = > chỉ số của ô thứ 6 (vẫn là 1 ô giữa vì số ô là chẵn sẽ ko có ô giữa tuyệt đối, 
	không cần - 1 cho chỉ số vì vẫn truy ra ô giữa (chỉ số 4 cho ô thứ 5). Số lẻ vì theo kiểu int sẽ làm tròn xuống.VD: 5 / 2 = 2.5 -> 2 => chỉ số của 
	ô giữa tuyệt đối. Chỉ số ô chạy từ 0 -> số ô - 1*/
	head.Col_Snake = Col / 2;
	head.Row_Snake = Row / 2;

	// Biến delta time => sau bao nhiêu giây rắn đi được bao nhiêu ô, chứ ko phải theo frame (như v fps cao rắn đi nhanh hơn fps thấp)
	double moveTimer = 0; // Thời gian 1 frame trôi qua
	double moveInterval = 0.3; // sau 0.3 giây rắn nhích

	InitWindow(Width, Height, "Snake - raylib"); // full screen nhưng sẽ bị che bởi thanh taskbar, mốt dùng ToggleFullscreen().
	SetTargetFPS(60); // set fps 60, lệnh thiết lập 1 lần

	while (!WindowShouldClose())
	{
		// Lệnh điều khiển, thay đổi vị trí dựa vào cộng trừ vô x, y. delta time  + bù trừ để tính tốc độ di chuyển là bao nhiêu ô / giây, ko phải trên frame để tránh fps cao thì đi nhanh
		if (IsKeyPressed(KEY_A) && head.dirCol != 1) {
			head.dirCol = -1;
			head.dirRow = 0;
		}
		if (IsKeyPressed(KEY_D) && head.dirCol != -1) {
			head.dirCol = 1;
			head.dirRow = 0;
		}
		if (IsKeyPressed(KEY_W) && head.dirRow != 1) {
			head.dirCol = 0;
			head.dirRow = -1;
		}
		if (IsKeyPressed(KEY_S) && head.dirRow != -1) {
			head.dirCol = 0;
			head.dirRow = 1;
		}
		// Vì IsKeyPressed() chỉ trả đúng duy nhất 1 frame, nên nếu lồng chung điều kiện trên thì nó sẽ cộng đúng 1 lần, rắn cx ko thể di chuyển do ko thoải điều kiện
		moveTimer += GetFrameTime(); //chưa đủ interval chưa nhích, cộng dồn lên cho đến khi đủ
		if (moveTimer >= moveInterval) {
			head.Col_Snake += head.dirCol; // >= thì nhích, sau đó trừ phần lố để cộng dồn cho lần sau, tránh tình trạng reset, rắn sẽ cứ hao hụt thêm thời gian -> đi chậm hơn 
			head.Row_Snake += head.dirRow;
			moveTimer -= moveInterval;
		}
		// Chặn rắn ra khỏi khung hình 
		if (head.Col_Snake < 0) head.Col_Snake = 0;
		if (head.Col_Snake >= Col) head.Col_Snake = Col - 1;
		if (head.Row_Snake < 0) head.Row_Snake = 0;
		if (head.Row_Snake >= Row) head.Row_Snake = Row - 1;

		BeginDrawing();
		ClearBackground(BLACK);
		for (int x = 0; x <= Width; x += Cell_Size) {
			DrawLine(x, 0, x, Height, DARKGRAY); // kẻ hàng dọc, cú pháp trong hàm x1, y1, x2, y2, màu
		}
		for (int y = 0; y <= Height; y += Cell_Size) {
			DrawLine(0, y, Width, y, DARKGRAY); //kẻ hàng ngang 
		}
		// Note kiến thức: Tọa độ của ô = chỉ số cột (bắt đầu từ 0) => tính bằng cột số bao nhiêu - 1, ví dụ cột thứ 4 có chỉ số là 3.

		// vẽ đầu rắn sau khi di chuyển
		DrawRectangle(head.Col_Snake * Cell_Size, head.Row_Snake * Cell_Size, Cell_Size, Cell_Size, GREEN);
		EndDrawing();
	}


	CloseWindow();
	return 0;
}