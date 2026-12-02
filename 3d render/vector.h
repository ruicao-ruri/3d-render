#include <stdio.h>
#ifndef VECTOE_H
#define VECTOE_H

typedef struct {
	float x;
	float y;
} Vector2_t;

typedef struct {
	float x;
	float y;
	float z;
} Vector3_t;

typedef struct {
	float x;
	float y;
	float z;
	float w;
} Vector4_t;


Vector3_t vector3_rotate_x(Vector3_t v, float angle);
Vector3_t vector3_rotate_y(Vector3_t v, float angle);
Vector3_t vector3_rotate_z(Vector3_t v, float angle);

float vector3_dot_vector3(Vector3_t v1, Vector3_t v2);
float cross(Vector2_t a, Vector2_t b);
Vector3_t Vector3_cross(Vector3_t a, Vector3_t b);
//Add function to manipulate vectors




#endif 

