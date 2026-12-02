#include "reasterizer.h"
#include <stdbool.h>
#include "vector.h"
#include "display.h"

Vector4_t Out_Triangle_rect(triangle_t t) {
	float min_x = t.points[0].x;
	float max_x = t.points[0].x;
	float min_y = t.points[0].y;
	float max_y = t.points[0].y;
	for (int i = 1; i < 3; i++) {
		if (t.points[i].x < min_x) {
			min_x = t.points[i].x;
		}
		if (t.points[i].x > max_x) {
			max_x = t.points[i].x;
		}
		if (t.points[i].y < min_y) {
			min_y = t.points[i].y;
		}
		if (t.points[i].y > max_y) {
			max_y = t.points[i].y;
		}
	}
	Vector4_t rect = { min_x, min_y, max_x, max_y };
	return rect;
}

static float Edge(Vector2_t a, Vector2_t b, Vector2_t p) {
	float dx = b.x - a.x;
	float dy = b.y - a.y;
	return dx * (p.y - a.y) - dy * (p.x - a.x);
}
static bool Covers_Edge(Vector2_t a, Vector2_t b, Vector2_t p) {
	float value = Edge(a, b, p);
	float dx = b.x - a.x;
	float dy = b.y - a.y;

	// Determine if the edge is a top-left edge
	bool top_left = dy > 0.0f || (dy == 0.0f && dx > 0.0f);
	return value < 0.0f || (value == 0.0f && top_left);
}

static bool Inside_Triangle(triangle_t t, Vector2_t p) {
	Vector2_t a = t.points[0];
	Vector2_t b = t.points[1];
	Vector2_t c = t.points[2];

	return Covers_Edge(a, b, p)
		&& Covers_Edge(b, c, p)
		&& Covers_Edge(c, a, p);
}

void DrawTriangle(triangle_t t, int width,int height) {
	Vector4_t Outrect_Triangle = Out_Triangle_rect(t);
	for (int x = Outrect_Triangle.x; x < Outrect_Triangle.z; ++x) {
		for (int y = Outrect_Triangle.y; y < Outrect_Triangle.w; ++y) {
			Vector2_t p = { x + 0.5f,y + 0.5f };
			if (Inside_Triangle(t, p)) {
				draw_rect(p.x, p.y, 1, 1, 0xFFFFFFFF);
			}
		}
	}



}

 