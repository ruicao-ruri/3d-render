#include <stdio.h>
#include <SDL.h>
#include <stdbool.h>
#include <stdint.h>
#include"display.h"

SDL_Window* window = NULL;
SDL_Renderer* renderer = NULL;
uint32_t* color_buffer = NULL;
SDL_Texture* color_buffer_texture = NULL;

int window_width = 800;
int window_height = 600;



bool init_window() {
	if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
		printf("SDL could not initialize!\n", SDL_GetError());
		return false;
	}

	//
	SDL_DisplayMode display_mode;
	SDL_GetCurrentDisplayMode(0, &display_mode);
	window_height = display_mode.h;
	window_width = display_mode.w;

	//create window
	window = SDL_CreateWindow(
		NULL,
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		window_width,
		window_height,
		SDL_WINDOW_BORDERLESS
	);
	if (!window) {
		printf("Window could not be created!\n", SDL_GetError());
		return false;
	}
	renderer = SDL_CreateRenderer(window, -1, 0);
	if (!renderer) {
		printf("Renderer could not be created!\n", SDL_GetError());
		return false;
	}
	//SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN);

	return true;
}

void swap(int* a, int* b) {
	int s = *a;
	*a = *b;
	*b = s;
}
void swap_float(float* a, float* b) {
	float s = *a;
	*a = *b;
	*b = s;
}




void draw_pixel(int x, int y, uint32_t color) {
	if (x >= 0 && x < window_width && y >= 0 && y < window_height) {
		color_buffer[y * window_width + x] = color;
	}
}

void draw_grid() {
	int grid_size = 10;
	for (int y = 0; y < window_height; y += grid_size) {
		for (int x = 0; x < window_width; x += grid_size) {

			color_buffer[y * window_width + x] = 0xFF333333;

		}
	}
}
void draw_rect(int posx, int posy, int rect_width, int rect_height, uint32_t color) {
	for (int i = 0; i < rect_width; i++) {
		for (int j = 0; j < rect_height; j++) {
			int x = posx + i;
			int y = posy + j;
			//color_buffer[(window_width * y) + x] = color;
			draw_pixel(x, y, color);
		}
	}
}
void draw_LineH(int x0, int y0, int x1, int y1, uint32_t color)
{
	if (x0 > x1) {
		swap(&x0, &x1);
		swap(&y0, &y1);
	}

	int dx = x1 - x0;
	int dy = y1 - y0;
	int dir = dy < 0 ? -1 : 1;
	dy *= dir;
	int p = 2 * dy - dx;
	int y = y0;
	for (int x = x0;x < x1;x++) {
		draw_rect(x, y, 3, 3, color);
		if (p > 0) {
			y+= dir;
			p = p - 2 * dx;
		
		}
		p += 2 * dy;
	}

}
void draw_LineV(int x0, int y0, int x1, int y1, uint32_t color)
{
	if (y0 > y1) {
		swap(&x0, &x1);
		swap(&y0, &y1);
	}

	int dx = x1 - x0;
	int dy = y1 - y0;

	int dir = dx < 0 ? -1 : 1;
	dx *= dir;
	int p = 2 * dx - dy;
	int x = x0;
	for (int y = y0;y < y1;y++) {
		draw_rect(x, y, 3, 3, color);
		if (p > 0) {
			x += dir;
			p = p - 2 * dy;

		}
		p += 2 * dx;

	}

}
void draw_Line(int x0, int y0, int x1, int y1, uint32_t color) {
	if (abs(x1 - x0) > abs(y1 - y0)) {
		draw_LineH(x0, y0, x1, y1, color);
	}
	else {
		draw_LineV(x0, y0, x1, y1, color);
	}
}

/*void draw_line(int x0, int y0, int x1, int y1, uint32_t color) {
	int dx = abs(x1 - x0);
	int dy = abs(y1 - y0);
	int sx = x0 < x1 ? 1 : -1;
	int sy = y0 < y1 ? 1 : -1;
	int err = dx - dy;
	int x = x0;
	int y = y0;
	while (true) {
		draw_rect(x, y, 3, 3, 0xFFFF0000);
		if (x == x1 && y == y1) {
			break;
		}
		int e2 = 2 * err;
		if (e2 > -dy) {
			err -= dy;
			x += sx;
		}
		if (e2 < dx) {
			err += dx;
			y += sy;
		}
			
	}
		*/


void draw_triangle(int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color) {
	draw_Line(x0, y0, x1, y1, color);
	draw_Line(x1, y1, x2, y2, color);
	draw_Line(x2, y2, x0, y0, color);
}

void render_color_buffer() {
	SDL_UpdateTexture(
		color_buffer_texture,
		NULL,
		color_buffer,
		(int)(window_width * sizeof(uint32_t))
	);
	SDL_RenderCopy(renderer, color_buffer_texture, NULL, NULL);
}

void clear_color_buffer(uint32_t color) {
	for (int y = 0; y < window_height; y++) {
		for (int x = 0; x < window_width; x++) {
			color_buffer[y * window_width + x] = color;
		}
	}
}

void destroy() {
	free(color_buffer);
	SDL_DestroyTexture(color_buffer_texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}
