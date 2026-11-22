#include <stdio.h>
#include "matrix.h"
#include <math.h>

matrix4_t matrix_rotation_x(float angle) {
	matrix4_t rotation_matrix = {
		.m = {
			{1, 0, 0, 0},
			{0, cos(angle), -sin(angle), 0},
			{0, sin(angle), cos(angle), 0},
			{0, 0, 0, 1}
		}
	};
	return rotation_matrix;
}
matrix4_t matrix_rotation_y(float angle) {
	matrix4_t rotation_matrix = {
		.m = {
			{cos(angle), 0, sin(angle), 0},
			{0, 1, 0, 0},
			{-sin(angle), 0, cos(angle), 0},
			{0, 0, 0, 1}
		}
	};
	return rotation_matrix;
}

matrix4_t matrix_rotation_z(float angle) {
	matrix4_t rotation_matrix = {
		.m = {
			{cos(angle), -sin(angle), 0, 0},
			{sin(angle), cos(angle), 0, 0},
			{0, 0, 1, 0},
			{0, 0, 0, 1}
		}
	};
	return rotation_matrix;
}

Vector4_t matrix_multiply_vector(matrix4_t matrix, Vector4_t v)
{
	Vector4_t result;

	result.x = matrix.m[0][0] * v.x
		+ matrix.m[0][1] * v.y
		+ matrix.m[0][2] * v.z
		+ matrix.m[0][3] * v.w;

	result.y = matrix.m[1][0] * v.x
		+ matrix.m[1][1] * v.y
		+ matrix.m[1][2] * v.z
		+ matrix.m[1][3] * v.w;

	result.z = matrix.m[2][0] * v.x
		+ matrix.m[2][1] * v.y
		+ matrix.m[2][2] * v.z
		+ matrix.m[2][3] * v.w;

	result.w = matrix.m[3][0] * v.x
		+ matrix.m[3][1] * v.y
		+ matrix.m[3][2] * v.z
		+ matrix.m[3][3] * v.w;

	return result;
}




// 矩阵相乘：a * b 表示先应用 b，再应用 a。
matrix4_t matrix_multiply_matrix(matrix4_t a, matrix4_t b)
{
    matrix4_t result = {0};
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            for (int k = 0; k < 4; k++) {
                result.m[row][col] += a.m[row][k] * b.m[k][col];
            }
        }
    }
    return result;
}
// 创建平移矩阵。
matrix4_t matrix_translation(float x, float y, float z)
{
    matrix4_t m = { .m = {
        {1,0,0,x}, {0,1,0,y}, {0,0,1,z}, {0,0,0,1}
    }};
    return m;
}

// 创建透视矩阵：朝 -z，近远距离为正，NDC 深度为 [-1,1]。
matrix4_t matrix_perspective(float fov_y, float aspect,
                             float near_distance, float far_distance)
{
    float s = 1.0f / tanf(fov_y * 0.5f);
    float n = near_distance;
    float f = far_distance;
    matrix4_t p = { .m = {
        {s / aspect, 0, 0, 0},
        {0, s, 0, 0},
        {0, 0, -(f+n)/(f-n), -2.0f*f*n/(f-n)},
        {0, 0, -1, 0}
    }};
    return p;
}

// 判断点是否在裁剪平面内，非负表示内部。
static float clip_distance(Vector4_t p, int plane)
{
    switch (plane) {
    case 0: return p.w + p.x;
    case 1: return p.w - p.x;
    case 2: return p.w + p.y;
    case 3: return p.w - p.y;
    case 4: return p.w + p.z; // 近平面
    default: return p.w - p.z; // 远平面
    }
}

// 裁剪线段，保留视野内的部分。
int clip_line(Vector4_t* a, Vector4_t* b)
{
    for (int plane = 0; plane < 6; plane++) {
        float da = clip_distance(*a, plane);
        float db = clip_distance(*b, plane);
        if (da < 0 && db < 0) return 0;
        if ((da < 0) != (db < 0)) {
            // 求线段与裁剪平面的交点。
            float t = da / (da - db);
            Vector4_t hit = {
                a->x + t * (b->x - a->x),
                a->y + t * (b->y - a->y),
                a->z + t * (b->z - a->z),
                a->w + t * (b->w - a->w)
            };
            if (da < 0) *a = hit; else *b = hit;
        }
    }
    return a->w > 0.0f && b->w > 0.0f;
}

static float camera_dot(Vector3_t a, Vector3_t b)
{
    return a.x*b.x + a.y*b.y + a.z*b.z;
}

static Vector3_t camera_cross(Vector3_t a, Vector3_t b)
{
    Vector3_t result = {
        a.y*b.z - a.z*b.y,
        a.z*b.x - a.x*b.z,
        a.x*b.y - a.y*b.x
    };
    return result;
}

static Vector3_t camera_normalize(Vector3_t v)
{
    float length = sqrtf(camera_dot(v, v));
    Vector3_t result = {v.x/length, v.y/length, v.z/length};
    return result;
}

// 将世界坐标转换到相机坐标，相机前方对应 -z。
matrix4_t matrix_view(Vector3_t position, Vector3_t direction, Vector3_t up)
{
    // 零方向默认朝 -z，零上方向默认朝 +y。
    if (camera_dot(direction, direction) < 1e-12f)
        direction = (Vector3_t){0, 0, -1};
    if (camera_dot(up, up) < 1e-12f)
        up = (Vector3_t){0, 1, 0};
    direction = camera_normalize(direction);
    up = camera_normalize(up);

    Vector3_t backward = {-direction.x, -direction.y, -direction.z};
    Vector3_t right = camera_cross(up, backward);
    // 上方向与观察方向平行时，选择备用上方向。
    if (camera_dot(right, right) < 1e-12f) {
        up = fabsf(backward.y) < 0.9f
            ? (Vector3_t){0, 1, 0} : (Vector3_t){1, 0, 0};
        right = camera_cross(up, backward);
    }
    right = camera_normalize(right);
    Vector3_t camera_up = camera_cross(backward, right);

    // 三个单位轴放在行中：右 -> +x，上 -> +y，后 -> +z。
    matrix4_t rotation = { .m = {
        {right.x, right.y, right.z, 0},
        {camera_up.x, camera_up.y, camera_up.z, 0},
        {backward.x, backward.y, backward.z, 0},
        {0, 0, 0, 1}
    }};
    // V = R * T：先减去相机位置，再转换到相机的坐标轴。
    matrix4_t translation = matrix_translation(-position.x, -position.y, -position.z);
    return matrix_multiply_matrix(rotation, translation);
}