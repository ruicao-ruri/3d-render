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

//Add function to manipulate vectors


#endif 

