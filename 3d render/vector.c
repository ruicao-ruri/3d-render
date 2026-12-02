#include "vector.h"
#include<math.h>
Vector3_t vector3_rotate_x(Vector3_t v, float angle) 
{
	Vector3_t rotated_vector = {
		.x = v.x,
		.y = v.y * cos(angle) - v.z * sin(angle),
		.z = v.y * sin(angle) + v.z * cos(angle)
	};
	return rotated_vector;

}
Vector3_t vector3_rotate_y(Vector3_t v, float angle) 
{
	Vector3_t rotated_vector = {
	.x = v.x * cos(angle) - v.z * sin(angle),
	.y = v.y,
	.z = v.x * sin(angle) + v.z * cos(angle)
	};
	return rotated_vector;
}
Vector3_t vector3_rotate_z(Vector3_t v, float angle)
	{
		Vector3_t rotated_vector = {
	.x = v.x * cos(angle) - v.y * sin(angle),
	.y = v.x * sin(angle) + v.y * cos(angle),
	.z = v.z
		};
	return rotated_vector;
	}

float vector3_dot_vector3(Vector3_t v1, Vector3_t v2) {
	
	return  v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}
float cross(Vector2_t a, Vector2_t b) {
	return a.x * b.y - a.y * b.x;
}
Vector3_t Vector3_cross(Vector3_t a, Vector3_t b) {
	return (Vector3_t) {
			a.y* b.z - a.z * b.y,   // x
			a.z* b.x - a.x * b.z,   // y
			a.x* b.y - a.y * b.x    // z
	};
}
// Function to add two 2D vectors and 3D vectors


