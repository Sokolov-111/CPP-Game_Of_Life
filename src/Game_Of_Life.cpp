#include <SDL.h> // Для работы с графикой
#include <vector> // Для работы с массивами
#include <iostream> // Работа с вводом и выводом
#include <thread> // Задержка между кадрами
#include <chrono> // Для работы с временем
#include <string> // Для работы со строками
#include <windows.h> // Для работы с системными ресурсами

using namespace std; // Языковое простарноство std

int gridWidth = 0; // Ширина окна
int gridHeight = 0; // Высота окна
int timer = 0; // Задрежка перед обновлением, мс
int boxSize = 0; // Размер одной клетки

bool isRun = true; // Идет ли игра
bool isPause = true; // На паузе

int countAliveNeigh(const vector<vector<bool>>& alGrid, int x, int y) { // Подсчет живых соседей
	int count = 0;
	for (int dy = -1; dy <= 1; dy++) {
		for (int dx = -1; dx <= 1; dx++) {
			if (dx != 0 || dy != 0) {
				if (x + dx >= 0 &&
					x + dx < gridWidth &&
					y + dy >= 0 &&
					y + dy < gridHeight)
				{
					count += alGrid[y + dy][x + dx];
				}
			}
		}
	}

	return count;
}

// обновление игрового поля
// По правилу - если живая клетка иммет 2-3 соседа - оживает 
// Если мертвая и рядом 3 соседа - оживает
void update(vector<vector<bool>>& grid) { 
	vector<vector<bool>>& nextGr = grid;
	for (int y = 0; y < gridHeight; y++) {
		for (int x = 0; x < gridWidth; x++) {
			int n = countAliveNeigh(grid, x, y);
			nextGr[y][x] = (grid[y][x] && (n == 2 || n == 3)) || (!grid[y][x] && n == 3);
		}
	}
	grid = nextGr;
}


int main(int argc, char* argv[]) {
	// Считывание настроек из config.ini файла
	char buffer[128]; // буффер из 128 байт
	GetPrivateProfileStringA(
		"Settings", // Из какого контейнера
		"width", // Значение под каким ключем
		"50", // Если значения под ключем нет - запишется 50
		buffer, // Куда записать полученное зн-е
		sizeof(buffer), // Ограничение для записи
		"./config.ini"); // Из какого файла считать
	gridWidth = stoi(buffer);

	GetPrivateProfileStringA("Settings", "height", "50", buffer, sizeof(buffer), "./config.ini");
	gridHeight = stoi(buffer);

	GetPrivateProfileStringA("Settings", "timer", "50", buffer, sizeof(buffer), "./config.ini");
	timer = stoi(buffer);
	
	GetPrivateProfileStringA("Settings", "boxSize", "10", buffer, sizeof(buffer), "./config.ini");
	boxSize = stoi(buffer);

	int windowWidht = gridWidth * boxSize;
	int windowHeight = gridHeight * boxSize;

	// Создать окно и рендер
	SDL_Init(SDL_INIT_VIDEO);
	SDL_Window* window = SDL_CreateWindow("Game Of Life",
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		windowWidht,
		windowHeight,
		SDL_WINDOW_SHOWN);

	SDL_Renderer* render = SDL_CreateRenderer(
		window,
		-1,
		SDL_RENDERER_ACCELERATED);


	// Массив с 'мертвыми' клетками
	vector<vector<bool>> grid(gridHeight, vector<bool>(gridWidth, false));

	// Считывание ивентов
	SDL_Event e;

	// Игровой цикл
	while (isRun) {
		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_QUIT) isRun = false; // Если нажата кнопка ВЫХОД
			else if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_SPACE) isPause = !isPause; // При нажатии пробела пауза-продолжить
			else if (e.type == SDL_MOUSEBUTTONDOWN) {
				int x = e.button.x / boxSize;
				int y = e.button.y / boxSize;

				if (x >= 0 &&
					x < gridWidth &&
					y > 0 &&
					y < gridHeight) {
					if (e.button.button == SDL_BUTTON_LEFT) { // при нажатии левой кн.мыши - оживить клетку
						grid[y][x] = true;
					}
					else if (e.button.button == SDL_BUTTON_RIGHT) { // при нажатии правой кн.мыши - убить клетку
						grid[y][x] = false;grid[y][x] = false;
					}
				}
			}
		}

		// Обновление карты
		if (!isPause) {
			update(grid);
		}

		// Очистка фона
		SDL_SetRenderDrawColor(render, 128, 128, 128,1);
		SDL_RenderClear(render);

		// Цвет для живых клеток
		SDL_SetRenderDrawColor(render, 255, 165, 0, 1);

		// Отображение клеток
		for (int y = 0; y < gridHeight; y++) {
			for (int x = 0; x < gridWidth; x++) {
				if (grid[y][x]) {
					SDL_Rect box = { x * boxSize, y * boxSize, boxSize, boxSize };
					SDL_RenderFillRect(render, &box);
				}
			}
		}

		// Отрисовка сетки
		SDL_SetRenderDrawColor(render, 0, 0, 0, 1);

		for (int x = 0; x <= gridWidth; x++) {
			int xpos = x * boxSize;
			SDL_RenderDrawLine(render, xpos, 0, xpos, windowHeight);
		}

		for (int y = 0; y <= gridHeight; y++) { 
			int ypos = y * boxSize;
			SDL_RenderDrawLine(render, 0, ypos, windowWidht, ypos);
		}

		// вывод кадров
		SDL_RenderPresent(render);

		// Задержка между кадрами
		this_thread::sleep_for(chrono::milliseconds(timer));
	}

	// Удаление ресурсов
	SDL_DestroyRenderer(render);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}