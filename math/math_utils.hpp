#pragma once
#include "vector3.hpp"

double degree_to_radian(double degree);
double radian_to_degree(double radian);

vector3 vector_add(vector3 a, vector3 b);
vector3 vector_subtract(vector3 a, vector3 b);
void print_vector(vector3 vector);
double vector_magnitude(vector3 vector);
vector3 vector_normalize(vector3 vector);
