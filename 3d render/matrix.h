#ifndef MATRIX_H
#define MATRIX_H
#include "vector.h"



typedef struct matrix4_t {
	float m[4][4];
} matrix4_t;

matrix4_t matrix_rotation_x(float angle);
matrix4_t matrix_rotation_y(float angle);
matrix4_t matrix_rotation_z(float angle);

matrix4_t matrix_multiply_matrix(matrix4_t a, matrix4_t b);

Vector4_t matrix_multiply_vector(matrix4_t matrix, Vector4_t v);



matrix4_t matrix_translation(float x, float y, float z);
// direction 是观察方向，up 是上方向参考。
matrix4_t matrix_view(Vector3_t position, Vector3_t direction, Vector3_t up);
// fov_y 为弧度，near/far 为正距离。
matrix4_t matrix_perspective(float fov_y, float aspect, float near_distance, float far_distance);
// 返回 0 表示线段不可见。
int clip_line(Vector4_t* a, Vector4_t* b);

#endif // !defined(MATRIX_H)



