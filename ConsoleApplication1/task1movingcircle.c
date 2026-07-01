#include <stdio.h>
#include "raylib.h"
#define WIDTH 1200
#define HEIGHT 800

struct Ball{
	int x;
	int y;
	int dx;
	int dy;
	int radius;
	Color color;

};

int main() {

	struct Ball balls[80];
	int ballcount=0;
	InitWindow(WIDTH, HEIGHT, "circle");

	/*
	int x = WIDTH/2;
	int y = HEIGHT/2;
	int dx = 0;
	int dy = 0;
	*/
	SetTargetFPS(70);
	bool isDragging = false;
	int ballIndex = -1;

	while (!WindowShouldClose()) {

		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			bool clickedonball = false;
			for (int i = 0; i < ballcount;i++) {
				if (CheckCollisionPointCircle(GetMousePosition(), (Vector2) { (float)balls[i].x, (float)balls[i].y }, (float)balls[i].radius)) {
					isDragging = true;
					ballIndex = i;
					clickedonball = true;
					break;
				}
			}
			if (clickedonball == false) {
				balls[ballcount].x = GetMousePosition().x;
				balls[ballcount].y = GetMousePosition().y;
				balls[ballcount].radius = GetRandomValue(15, 40);
				balls[ballcount].dx = 1;
				balls[ballcount].dy = 1;
				balls[ballcount].color.r = GetRandomValue(0, 255);
				balls[ballcount].color.g = GetRandomValue(0, 255);
				balls[ballcount].color.b = GetRandomValue(0, 255);
				balls[ballcount].color.a = 255;
				ballcount++;
			}

		}
		if (isDragging && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
			balls[ballIndex].x = GetMousePosition().x;
			balls[ballIndex].y = GetMousePosition().y;
		}
		if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
			isDragging = false;
			ballIndex = -1;
		}
		for (int i = 0; i < ballcount; i++) {
			if (isDragging && i == ballIndex) continue;
			balls[i].x += 3 * balls[i].dx;
			balls[i].y += 3 * balls[i].dy;
			if (balls[i].x + balls[i].radius >= WIDTH || balls[i].x - balls[i].radius <= 0) {
				balls[i].dx *= -1;
			}
			if (balls[i].y + balls[i].radius >= HEIGHT || balls[i].y - balls[i].radius <= 0) {
				balls[i].dy *= -1;
			}
		}
	
		BeginDrawing();
		ClearBackground(BLACK);
		for (int i = 0; i < ballcount; i++) {
			DrawCircle(balls[i].x, balls[i].y,balls[i].radius, balls[i].color);
		}
         
		/*
		DrawCircle(x, y, 30, YELLOW);
		
		int key = GetKeyPressed();
		
		switch (key){

		case KEY_UP:
			dy = -1;
			break;
		case KEY_DOWN:
			dy = 1; 
			break;
		case KEY_LEFT:
			dx = -1;
		
			break;
		case KEY_RIGHT:
			dx = 1;
			break;
		default:
			break;
		}
		x = x + 5 * dx;
		y = y + 5 * dy;

		if (x + 30 >= WIDTH || x - 30 <= 0) {
			dx *= -1;
		}
		if (y + 30 >= HEIGHT || y - 30 <= 0) {
			dy *= -1;
		}
		*/
		EndDrawing();
		}
	return 0;
}