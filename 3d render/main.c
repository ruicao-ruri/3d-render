#include <stdio.h>
#include <SDL.h>
#include <stdbool.h>
#include <stdint.h>
#include "display.h"
#include "vector.h"
#include "mesh.h"
//#include "vector.c"

triangle_t triangles_to_render[M_MESH_FACES];

Vector3_t camera_position = { .x = 0,.y = 0,.z = -5 };
Vector3_t rotation = { .x = 0,.y = 0,.z = 0 };


int fov_factor = 500; // Adjust this value to change the field of view
 
bool isrunning = false;
int previous_frame_time = 0;

void setup() {
	color_buffer = (uint32_t*)malloc(sizeof(uint32_t) * window_width * window_height);

	color_buffer_texture = SDL_CreateTexture(
		renderer, 
		SDL_PIXELFORMAT_ARGB8888,
		SDL_TEXTUREACCESS_STREAMING,
		window_width,
		window_height
	);
	//start loading my vectors
	

}




void process_input() {
	SDL_Event event;
	SDL_PollEvent(&event);
	switch (event.type) {
		case SDL_QUIT:
			isrunning = false;
			break;
		case SDL_KEYDOWN:
			if (event.key.keysym.sym == SDLK_ESCAPE) {
				isrunning = false;
			}
	
			break;
	}
}
// Function to project a 3D point onto a 2D plane
Vector2_t project(Vector3_t point) {
	Vector2_t projected_point;
	projected_point.x =(fov_factor* point.x)/point.z ;
	projected_point.y =(fov_factor* point.y)/point.z ;
	return projected_point;
}

void update() {
	//while (!SDL_TICKS_PASSED(SDL_GetTicks(), previous_frame_time + FRAME_TARGET_TIME));
	int time_to_wait = FRAME_TARGET_TIME - (SDL_GetTicks() - previous_frame_time);
	if (time_to_wait > 0 && time_to_wait < FRAME_TARGET_TIME) {
		SDL_Delay(time_to_wait);
	}
	previous_frame_time = SDL_GetTicks();

	rotation.x += 0.005;
	rotation.y += 0.005;
	rotation.z += 0.005;
	 
	for (int i = 0;i < M_MESH_FACES;i++) {
		face_t face = mesh_faces[i];

		Vector3_t face_vertices[3] = {
			mesh_vertices[face.a],
			mesh_vertices[face.b],
			mesh_vertices[face.c]
		};
		triangle_t projected_triangle;
		for (int j = 0; j < 3; j++) {
			Vector3_t rotated_vertex = face_vertices[j];
			 // Apply camera translation along the z-axis
			
			rotated_vertex = vector3_rotate_x(rotated_vertex, rotation.x);
			rotated_vertex = vector3_rotate_y(rotated_vertex, rotation.y);
			rotated_vertex = vector3_rotate_z(rotated_vertex, rotation.z);

			rotated_vertex.z -= camera_position.z;

			Vector2_t projected_vertex = project(rotated_vertex);

			
			projected_vertex.x +=  (window_width / 2),
			projected_vertex.y += (window_height / 2),


			projected_triangle.points[j] = projected_vertex;

		}
		triangles_to_render[i] = projected_triangle;

		 

	}
}

void render() {
	// Draw the projected points
	for (int i = 0; i < M_MESH_FACES; i++) {
		triangle_t triangle = triangles_to_render[i];
		
		draw_rect(triangle.points[0].x, triangle.points[0].y, 3, 3, 0xFFFFFF00);
		draw_rect(triangle.points[1].x, triangle.points[1].y, 3, 3, 0xFFFFFF00);
		draw_rect(triangle.points[2].x, triangle.points[2].y, 3, 3, 0xFFFFFF00);
		
		
		draw_triangle(
			triangle.points[0].x, triangle.points[0].y,
			triangle.points[1].x, triangle.points[1].y,
			triangle.points[2].x, triangle.points[2].y,
			0xFFFF0000);
		draw_Line(window_width/2,window_height/2, window_width / 2-100, window_height / 2-50,0xFFFFFF00);
		
		                                                                                                                                                                                                                                                                                                                                                                                        SDL_RenderPresent(renderer);
	}


	render_color_buffer();
	clear_color_buffer(0xFF000000);
	SDL_RenderPresent(renderer);
}
int main() {
	isrunning = init_window();
	setup();
	
	

	while (isrunning) {

		process_input();
		update();
		render();
		
	}
	destroy();
	return 0;
}