#include <stdio.h>
#include <SDL.h>
#include <stdbool.h>
#include <stdint.h>
#include "display.h"
#include "vector.h"
#include "mesh.h"
#include "camera.h"
#include "triangle.h"
#include "matrix.h"
#include "reasterizer.h"
//#include "vector.c"
triangle_t triangles_to_render[M_MESH_FACES];

Camera_t main_camera = {
	.position = {.x = 0, .y = 0, .z = 5 },
	.direction = {.x = 0, .y = 0, .z = -1 },
	.up = {.x = 0, .y = 1, .z = 0 }
};
float fov_y = 1.0471975512f;
float near_distance = 0.1f;
float far_distance = 100.0f;

//Vector3_t camera_position = { .x = 0,.y = 0,.z = -5 };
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
Vector2_t project(Vector4_t clip) {
	float ndc_x = clip.x / clip.w;
	float ndc_y = clip.y / clip.w;
	Vector2_t view_transform = {
		(ndc_x + 1) * 0.5f * (window_width-1),
		(1-ndc_y) * 0.5f* (window_height-1)
	};
	return view_transform;
}

void update() {
	//while (!SDL_TICKS_PASSED(SDL_GetTicks(), previous_frame_time + FRAME_TARGET_TIME));
	int time_to_wait = FRAME_TARGET_TIME - (SDL_GetTicks() - previous_frame_time);
	if (time_to_wait > 0 && time_to_wait < FRAME_TARGET_TIME) {
		SDL_Delay(time_to_wait);
	}
	previous_frame_time = SDL_GetTicks();

	rotation.x += 0.005f;
	rotation.y += 0.005f;
	rotation.z += 0.005f;
	Matrix4_t scale_matrix = matrix4_scale(1, 1, 1);
	Matrix4_t rotation_matrix = matrix4_rotate(rotation.x, rotation.y, rotation.z);
	Matrix4_t translate_matrix = matrix4_translate(0, 0, 0);
	Matrix4_t model_matrix = matrix4_multiply_matrix4(translate_matrix, matrix4_multiply_matrix4(rotation_matrix, scale_matrix));
	Matrix4_t view_matrix = matrix4_view(main_camera);
	Matrix4_t perspective_matrix = matrix4_perspective(fov_y, (float)window_width / (float)window_height, near_distance, far_distance);
	Matrix4_t mvp_matrix = matrix4_multiply_matrix4(perspective_matrix, matrix4_multiply_matrix4(view_matrix, model_matrix));



	for (int i = 0;i < M_MESH_FACES;i++) {
		face_t face = mesh_faces[i];

		Vector3_t face_vertices[3] = {
			mesh_vertices[face.a],
			mesh_vertices[face.b],
			mesh_vertices[face.c]
		};
		triangle_t projected_triangle;
		for (int j = 0; j < 3; j++) {
			Vector3_t vertex = face_vertices[j];
			Vector4_t vertex4 = {
				.x = vertex.x, 
				.y = vertex.y, 
				.z = vertex.z, 
				.w = 1.0f 
			};
			vertex4 = matrix4_multiply_vector4(mvp_matrix, vertex4);//vertex=(xc, yc, zc, wc) in clip space
			triangles_to_render[i].points[j] = project(vertex4);
			 // Apply camera translation along the z-axis




			/*rotated_vertex = vector3_rotate_x(rotated_vertex, rotation.x);
			rotated_vertex = vector3_rotate_y(rotated_vertex, rotation.y);
			rotated_vertex = vector3_rotate_z(rotated_vertex, rotation.z);*/

			//rotated_vertex.z -= main_camera.position.z;

			
			


			
		}
		

		 

	}
}

void render() {
	clear_color_buffer(0xFF000000);
	
	// Draw the projected points
	for (int i = 0; i < M_MESH_FACES; i++) {
		triangle_t triangle = triangles_to_render[i];
		Vector2_t a = triangle.points[0];
		Vector2_t b = triangle.points[1];
		Vector2_t c = triangle.points[2];
		Vector2_t ab = { b.x - a.x, b.y - a.y };
		Vector2_t ac = { c.x - a.x, c.y - a.y };
		// Screen-space Y points down, so front faces have negative signed area.
		if (cross(ab, ac) >= 0.0f) {
			continue;
		}
	

		// The rasterizer's edge tests expect positive signed area.
	
		

		//draw_rect(a.x, a.y, 3, 3, 0xFFFFFF00);
		//draw_rect(b.x, b.y, 3, 3, 0xFFFFFF00);
		//draw_rect(c.x, c.y, 3, 3, 0xFFFFFF00);
		
		
		draw_triangle(
			a.x, a.y,
			b.x, b.y,
			c.x, c.y,
			0xFFFF0000);
		DrawTriangle(triangle);
		//draw_Line(window_width/2,window_height/2, window_width / 2-100, window_height / 2-50,0xFFFFFF00);
		
		

		                                                                                                                                                                                                                                                                                                                                                     
	}


	render_color_buffer();
	
	SDL_RenderPresent(renderer);
}
int main(int argc, char* argv[]) {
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