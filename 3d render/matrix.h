#ifndef MATRIX_H
#define MATRIX_H
#include "vector.h"
#include "camera.h"

typedef struct {
	float m[4][4];

} Matrix4_t;

Matrix4_t matrix4_multiply_matrix4(Matrix4_t a, Matrix4_t b);
Vector4_t matrix4_multiply_vector4(Matrix4_t m, Vector4_t v);



Matrix4_t matrix4_scale(float sx, float sy, float sz);
Matrix4_t matrix4_rotate(float anglex, float angley, float anglez);
Matrix4_t matrix4_rotate_x(float angle);
Matrix4_t matrix4_rotate_y(float angle);
Matrix4_t matrix4_rotate_z(float angle);
Matrix4_t matrix4_translate(float tx, float ty, float tz);

Matrix4_t matrix4_view(Camera_t camera);

Matrix4_t matrix4_perspective(float fov, float aspect_ratio, float near_plane, float far_plane);

Matrix4_t viewport_matrix(int width, int height);


#endif