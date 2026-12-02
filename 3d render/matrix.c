#include <stdio.h>
#include <math.h>
#include "matrix.h"
#include "camera.h"
//先应用B在应用A
Matrix4_t matrix4_multiply_matrix4(Matrix4_t a, Matrix4_t b) {
	Matrix4_t c;
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			c.m[i][j] = 0;
			for (int k = 0; k < 4; k++) {
				c.m[i][j] += a.m[i][k] * b.m[k][j];
			}
		}
	}
	return c;
}
Vector4_t matrix4_multiply_vector4(Matrix4_t m, Vector4_t v)
{
	Vector4_t r;
	r.x = m.m[0][0] * v.x + m.m[0][1] * v.y + m.m[0][2] * v.z + m.m[0][3] * v.w;
	r.y = m.m[1][0] * v.x + m.m[1][1] * v.y + m.m[1][2] * v.z + m.m[1][3] * v.w;
	r.z = m.m[2][0] * v.x + m.m[2][1] * v.y + m.m[2][2] * v.z + m.m[2][3] * v.w;
	r.w = m.m[3][0] * v.x + m.m[3][1] * v.y + m.m[3][2] * v.z + m.m[3][3] * v.w;
	return r;
}


Matrix4_t matrix4_scale(float sx, float sy, float sz) {
	Matrix4_t scale_matrix = {
		.m = {
			{sx, 0, 0, 0},
			{0, sy, 0, 0},
			{0, 0, sz, 0},
			{0, 0, 0, 1 }
		}
	};
	return scale_matrix;
}

Matrix4_t matrix4_rotate(float anglex, float angley, float anglez) {
	Matrix4_t rotation_x = matrix4_rotate_x(anglex);
	Matrix4_t rotation_y = matrix4_rotate_y(angley);
	Matrix4_t rotation_z = matrix4_rotate_z(anglez);
	//先应用Z再应用Y再应用X
	return matrix4_multiply_matrix4(rotation_x, matrix4_multiply_matrix4(rotation_y, rotation_z));
}
Matrix4_t matrix4_rotate_x(float angle) {
	Matrix4_t rotation_matrix = {
		.m = {
			{1, 0, 0, 0},
			{0, cos(angle), -sin(angle), 0},
			{0, sin(angle), cos(angle), 0},
			{0, 0, 0, 1}
		}
	};
	return rotation_matrix;
}
Matrix4_t matrix4_rotate_y(float angle) {
	Matrix4_t rotation_matrix = {
		.m = {
			{cos(angle), 0, sin(angle), 0},
			{0, 1, 0, 0},
			{-sin(angle), 0, cos(angle), 0},
			{0, 0, 0, 1}
		}
	};
	return rotation_matrix;
}
Matrix4_t matrix4_rotate_z(float angle) {
	Matrix4_t rotation_matrix = {
		.m = {
			{cos(angle), -sin(angle), 0, 0},
			{sin(angle), cos(angle), 0, 0},
			{0, 0, 1, 0},
			{0, 0, 0, 1}
		}
	};
	return rotation_matrix;
}

Matrix4_t matrix4_translate(float tx, float ty, float tz) {
	Matrix4_t translation_matrix = {
		.m = {
			{1, 0, 0, tx},
			{0, 1, 0, ty},
			{0, 0, 1, tz},
			{0, 0, 0, 1}
		}
	};
	return translation_matrix;
}

Matrix4_t matrix4_view(Camera_t camera) {
	Matrix4_t view_T_matrix = {
		.m = {
			{1,0,0,-camera.position.x},
			{ 0,1,0,-camera.position.y },
			{ 0,0,1,-camera.position.z },
			{ 0,0,0,1 }
		}
	};
	
	Vector3_t right = Vector3_cross(camera.direction, camera.up);
	Matrix4_t view_R_matrix = {
		.m = {
			{right.x,right.y,right.z,0},
			{ camera.up.x,camera.up.y,camera.up.z,0 },
			{-camera.direction.x,-camera.direction.y,-camera.direction.z,0},
			{0,0,0,1}
		}
	};

	return matrix4_multiply_matrix4(view_R_matrix, view_T_matrix);
}

Matrix4_t matrix4_perspective(float fov, float aspect_ratio, float near_plane, float far_plane) {
	Matrix4_t perspective_matrix = {
		.m = {
			{1 / (aspect_ratio * tan(fov / 2)), 0, 0, 0},
			{0, 1 / tan(fov / 2), 0, 0},
			{0, 0, -(far_plane + near_plane) / (far_plane - near_plane), -(2 * far_plane * near_plane) / (far_plane - near_plane)},
			{0, 0, -1, 0}
		}
	};
	return perspective_matrix;
}
Matrix4_t viewport_matrix(int width, int height) {
	Matrix4_t viewport_matrix = {
		.m = {
			{width / 2.0f, 0, 0, width / 2.0f},
			{0, -height / 2.0f, 0, height / 2.0f},
			{0, 0, 1, 0},
			{0, 0, 0, 1}
		}
	};
	return viewport_matrix;
}