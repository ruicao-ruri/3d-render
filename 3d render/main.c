#include <stdio.h>
#include <SDL.h>
#include <stdbool.h>
#include <stdint.h>
#include "display.h"
#include "vector.h"
#include "mesh.h"
#include "triangle.h"
#include "matrix.h"

// 保存变换后的裁剪空间坐标。
Vector4_t triangles_to_render[M_MESH_FACES][3];

// 相机位置、观察方向和上方向。
Vector3_t camera_position = { .x = 0,.y = 0,.z = 5 };
Vector3_t camera_direction = { .x = 0,.y = 0,.z = -1 };
Vector3_t camera_up = { .x = 0,.y = 1,.z = 0 };
Vector3_t rotation = { .x = 0,.y = 0,.z = 0 };


float fov_y = 1.0471975512f; // 垂直视野角 60 度，单位为弧度
float near_distance = 0.1f;
float far_distance = 100.0f;
 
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
// 透视除法，并转换为屏幕坐标。
Vector2_t project(Vector4_t clip)
{
    float ndc_x = clip.x / clip.w;
    float ndc_y = clip.y / clip.w;
    Vector2_t screen = {
        (ndc_x + 1.0f) * 0.5f * (window_width - 1),
        (1.0f - ndc_y) * 0.5f * (window_height - 1)
    };
    return screen;
}


void update() {
	// 控制帧率。
	int time_to_wait = FRAME_TARGET_TIME - (SDL_GetTicks() - previous_frame_time);
	if (time_to_wait > 0 && time_to_wait < FRAME_TARGET_TIME) {
		SDL_Delay(time_to_wait);
	}
	previous_frame_time = SDL_GetTicks();

	rotation.x += 0.01f;
	rotation.y += 0.01f;
	rotation.z += 0.01f;
	matrix4_t rotation_matrix_x = matrix_rotation_x(rotation.x);
	// 取负角度以保持原来的旋转方向。
	matrix4_t rotation_matrix_y = matrix_rotation_y(-rotation.y);
	matrix4_t rotation_matrix_z = matrix_rotation_z(rotation.z);

    // M：模型旋转，依次绕 x、y、z 轴。
    matrix4_t model_rotation = matrix_multiply_matrix(
        rotation_matrix_z,
        matrix_multiply_matrix(rotation_matrix_y, rotation_matrix_x));

    // V：将世界坐标转换到相机坐标。
    matrix4_t view = matrix_view(camera_position, camera_direction, camera_up);
    // P：透视投影，设置视野和近远平面。
    matrix4_t projection = matrix_perspective(
        fov_y, (float)window_width / (float)window_height,
        near_distance, far_distance);
    // 合并变换：MVP = P * V * M。
    matrix4_t mvp = matrix_multiply_matrix(
        projection, matrix_multiply_matrix(view, model_rotation));


	for (int i = 0;i < M_MESH_FACES;i++) {
		face_t face = mesh_faces[i];

		Vector3_t face_vertices[3] = {
			mesh_vertices[face.a],
			mesh_vertices[face.b],
			mesh_vertices[face.c]
		};
		for (int j = 0; j < 3; j++) {
            Vector4_t vertex = {
                face_vertices[j].x, face_vertices[j].y, face_vertices[j].z, 1.0f
            };
            // 变换并保存当前顶点。
            triangles_to_render[i][j] = matrix_multiply_vector(mvp, vertex);
        }

		 

	}
}

void render() {
    clear_color_buffer(0xFF000000);
    for (int i = 0; i < M_MESH_FACES; i++) {
        for (int edge = 0; edge < 3; edge++) {
            Vector4_t a = triangles_to_render[i][edge];
			Vector4_t b = triangles_to_render[i][(edge + 1) % 3];// 获取三角形的边
            // 只绘制视野内的部分。
            if (!clip_line(&a, &b)) continue;
            Vector2_t pa = project(a);
            Vector2_t pb = project(b);
            draw_Line((int)pa.x, (int)pa.y, (int)pb.x, (int)pb.y, 0xFF00FF00);
        }
    }
/*    for (int i = 0; i < M_MESH_FACES; i++) {
        for (int j = 0; j < 3; j++) {
            Vector4_t a = triangles_to_render[i][j];
            Vector4_t b = a;
            // 只绘制视野内的部分。
            if (!clip_line(&a, &b)) continue;
            Vector2_t point = project(a);
            draw_rect((int)point.x, (int)point.y, 3, 3, 0xFFFFFF00);
        }
    }*/
    render_color_buffer();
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