#include <vector>
#include <iostream>
#include <cmath>
#include <stdexcept>

#include "math_utils.hpp"
#include "vector3.hpp"

double degree_to_radian(double degree)
{
    constexpr double pi = 3.14159265358979323846;
    return degree * (pi / 180);
}

double radian_to_degree(double radian)
{
    constexpr double pi = 3.14159265358979323846;
    return radian * (180 / pi);
}

vector3 vector_add(vector3 a, vector3 b)
{
    vector3 result;

    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;

    return result;
}

vector3 vector_subtract(vector3 a, vector3 b)
{
    vector3 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;
    return result;
}

double vector_magnitude(vector3 vector)
{
    double sum = std::pow(vector.x, 2) + std::pow(vector.y, 2) + std::pow(vector.z, 2);
    double result = sqrt(sum);
    return result;
}

vector3 vector_normalize(vector3 vector)
{
    double static_magnitude = vector_magnitude(vector);

    if (static_magnitude == 0)
    {
        throw std::domain_error("Division by zero");
    }

    vector.x = vector.x / static_magnitude;
    vector.y = vector.y / static_magnitude;
    vector.z = vector.z / static_magnitude;
    return vector;
}

void print_vector(vector3 vector)
{
    std::cout << "Direction: " << vector.x << " , " << vector.y << " , " << vector.z << std::endl;
}
