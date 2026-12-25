#include <raylib.h>
#include <vector>
#include <ctime>
#include <queue>
using namespace std;

enum Game_State {
	MENU,
	PLAYING,
	GAME_OVER
};

struct Direction {
	int col = 0;
	int row = 0;
};

struct Food {
	int Col_Food = 0;
	int Row_Food = 0;
	bool isBig = false;
	double timeLeft = 0;   // chỉ dùng cho mồi to
};

struct Snake_Cell
{
	int Col_Snake; // khi chạy rắn thay đổi toạ độ nên không dùng const, lưu rắn thành ô
	int Row_Snake;
};


// check food == snake cell
bool Is_On_Snake(int Col_Food, int Row_Food, const vector<Snake_Cell>& snake) {
	for (const auto& cell : snake) {
		if (Col_Food == cell.Col_Snake && Row_Food == cell.Row_Snake) return true;
	}
	return false;
}

void Spawn_Food(const vector<Snake_Cell>& snake, Food& food, int Col, int Row) {
	do {
		food.Col_Food = GetRandomValue(0, Col - 1); // random tọa độ cho food
		food.Row_Food = GetRandomValue(0, Row - 1);
	} while (Is_On_Snake(food.Col_Food, food.Row_Food, snake));
}

bool Collision (int Col, int Row, int check_Col_Snake, int check_Row_Snake) {
	return !(check_Col_Snake >= 0 && check_Col_Snake < Col && check_Row_Snake >= 0 && check_Row_Snake < Row);
}

void Initiate_Setup(vector<Snake_Cell>& snake, Food& food, int& dirCol, int& dirRow, double& moveTimer, int Col, int Row, int length, queue<Direction>& dirQueue) {
	snake.clear();
	dirQueue = queue<Direction>();
	int Head_Col_Snake = (Col / 2);
	int Head_Row_Snake = (Row / 2);
	for (int i = 0; i < length; i++) {
		Snake_Cell cell;
		cell.Col_Snake = Head_Col_Snake;
		cell.Row_Snake = Head_Row_Snake + i;
		snake.push_back(cell);
	}
	dirRow = 0;
	dirCol = 0;
	moveTimer = 0;
	Spawn_Food(snake, food, Col, Row);
}
int main() {
	const int Cell_Size = 20; // kích thước ô
	const int Col = 60; // số cột
	const int Row = 34; // số hàng 
	const int Width = Col * Cell_Size;
	const int Height = Row * Cell_Size;
	int dirCol = 0; // Hướng di chuyển của rắn, di chuyển bằng cách thay đổi toạ độ đầu rắn bằng cách + - 1 đơn vị trên trục Ox hay Oy 
	int dirRow = 0;
	const int Start_Length = 4; // chiều dài ban đầu 
	/* Truy về ô gần giữa.Với số chẵn sẽ là ô đầu của nửa sau (vd 10 / 2 = 5 = > chỉ số của ô thứ 6 (vẫn là 1 ô giữa vì số ô là chẵn sẽ ko có ô giữa tuyệt đối,
không cần - 1 cho chỉ số vì vẫn truy ra ô giữa (chỉ số 4 cho ô thứ 5). Số lẻ vì theo kiểu int sẽ làm tròn xuống.VD: 5 / 2 = 2.5 -> 2 => chỉ số của
ô giữa tuyệt đối. Chỉ số ô chạy từ 0 -> số ô - 1*/
	vector<Snake_Cell> snake; // snake[0] sẽ là đầu, khởi tạo vector snake kiểu dữ liệu Snake_Cell;	
	Food food;	
	// Biến delta time => sau bao nhiêu giây rắn đi được bao nhiêu ô, chứ ko phải theo frame (như v fps cao rắn đi nhanh hơn fps thấp)
	double moveTimer = 0; // Thời gian 1 frame trôi qua
	double moveInterval = 0.3; // sau 0.1 giây rắn nhích

	InitWindow(Width, Height, "Snake - raylib"); // full screen nhưng sẽ bị che bởi thanh taskbar, mốt dùng ToggleFullscreen().
	SetTargetFPS(60); // set fps 60, lệnh thiết lập 1 lần
	SetRandomSeed((unsigned int)time(NULL));
	queue<Direction> dirQueue; // Hàng đợi phím 
	Initiate_Setup(snake, food, dirCol, dirRow, moveTimer, Col, Row, Start_Length, dirQueue);
	Game_State state = MENU;

	
	while (!WindowShouldClose())
	{
		switch (state) {
		case MENU: {
			if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_A) || IsKeyPressed(KEY_W)) state = PLAYING;
			if (IsKeyPressed(KEY_A) && dirCol != 1) {
				dirCol = -1;
				dirRow = 0;
			}
			if (IsKeyPressed(KEY_D) && dirCol != -1) {
				dirCol = 1;
				dirRow = 0;
			}
			if (IsKeyPressed(KEY_W) && dirRow != 1) {
				dirCol = 0;
				dirRow = -1;
			}
			break;
		}
		case PLAYING: {
			Direction ref; // hướng tham chiếu, để so với hướng cần chuyển lúc sau 
			if (dirQueue.empty()) { // rỗng thì lấy hướng hiện tại đang chạy
				ref.col = dirCol;
				ref.row = dirRow;
			}
			else { // so với hướng cuối cùng được cho vào hàng đợi, ngăn  không bị bẻ ngược đầu 180 độ khi lúc sau push hướng mới vào 
				ref = dirQueue.back();
			}
			
			if (IsKeyPressed(KEY_A) && ref.col != 1 && dirQueue.size() < 2) { //so với hướng tham chiếu, thoả thì push 
				Direction d;
				d.col = -1;
				d.row = 0;
				dirQueue.push(d);
			}
			if (IsKeyPressed(KEY_D) && ref.col != -1 && dirQueue.size() < 2) {
				Direction d;
				d.col = 1;
				d.row = 0;
				dirQueue.push(d);
			}
			if (IsKeyPressed(KEY_W) && ref.row != 1 && dirQueue.size() < 2) {
				Direction d;
				d.col = 0;
				d.row = -1;
				dirQueue.push(d);
			}
			if (IsKeyPressed(KEY_S) && ref.row != -1 && dirQueue.size() < 2) {
				Direction d;
				d.col = 0;
				d.row = 1;
				dirQueue.push(d);
			}
			moveTimer += GetFrameTime(); //chưa đủ interval chưa nhích, cộng dồn lên cho đến khi đủ
			if (moveTimer >= moveInterval) {
				if (!dirQueue.empty()) { // rút hướng ra khỏi hàng đợi để di chuyển, chỉ rút 1 hướng 1 lần lặp nên ngăn chuyện tự quay ra cắn thân 	
					dirCol = dirQueue.front().col;
					dirRow = dirQueue.front().row;
					dirQueue.pop();
				}
				// Vì IsKeyPressed() chỉ trả đúng duy nhất 1 frame, nên nếu lồng chung điều kiện trên thì nó sẽ cộng đúng 1 lần, rắn cx ko thể di chuyển do ko thoả điều kiện
				int check_Col_Snake = snake[0].Col_Snake + dirCol;
				int check_Row_Snake = snake[0].Row_Snake + dirRow;
				// Kiểm tra va chạm
				if (!Collision(Col, Row, check_Col_Snake, check_Row_Snake) && !Is_On_Snake(check_Col_Snake, check_Row_Snake, snake)) {
					// >= thì nhích, sau đó trừ phần lố để cộng dồn cho lần sau, tránh tình trạng reset, rắn sẽ cứ hao hụt thêm thời gian -> đi chậm hơn 
					Snake_Cell New_Cell;
					New_Cell.Col_Snake = check_Col_Snake;
					New_Cell.Row_Snake = check_Row_Snake;
					snake.insert(snake.begin(), New_Cell); // chèn đầu mới sau khi check vào ngay phần tử đầu tiên luôn 
					bool ate = (New_Cell.Col_Snake == food.Col_Food && New_Cell.Row_Snake == food.Row_Food);
					if (!ate) {
						snake.pop_back(); // gạt phần đuôi ra trước khi vẽ
					}
					else {
						Spawn_Food(snake, food, Col, Row);
					}
				}
				else state = GAME_OVER;
				moveTimer -= moveInterval;
			}
			break;		
		}

		case GAME_OVER: {
			if (IsKeyPressed(KEY_ENTER)) {
				state = MENU;
				Initiate_Setup(snake, food, dirCol, dirRow, moveTimer, Col, Row, Start_Length, dirQueue);
			}
			break;
		}
		}
		BeginDrawing();
		ClearBackground(BLACK);
		DrawText(TextFormat("Score: %d", (int)snake.size() - Start_Length), 10, 10, 20, WHITE); // Chưa có mồi to nên tạm thời điểm = len 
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
		if (state != MENU) {
			DrawRectangle(food.Col_Food * Cell_Size, food.Row_Food * Cell_Size, Cell_Size, Cell_Size, RED); // vẽ mồi 
		}
		if (state == GAME_OVER) {
			DrawText(TextFormat("GAME OVER - Score: %d", (int)snake.size() - Start_Length), Width / 2 - 200, Height / 2, 40, RED); // Chưa có mồi to nên tạm thời điểm = len - 4
		}
		EndDrawing();	
	}
	CloseWindow();
	return 0;	
}