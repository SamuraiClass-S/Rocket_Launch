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

double calculate_target_pitch(double curr_alt, double start_alt,
                              double end_alt, double start_pitch, double end_pitch) // Line interpolation
{

    double k = 0;

    if (end_alt <= start_alt)
    {
        throw std::domain_error("Invalid altitude range");
    }

    k = (curr_alt - start_alt) / (end_alt - start_alt);
    if (k <= 0)
    {
        k = 0;
    }
    else if (k >= 1)
    {
        k = 1;
    }

    return start_pitch + k * (end_pitch - start_pitch);
}

void print_vector(vector3 vector)
{
    std::cout << "Direction: " << vector.x << " , " << vector.y << " , " << vector.z << std::endl;
}

double calculate_ascent_pitch(double altitude)
{
    if (altitude <= 1000)
    {
        return 90;
    }
    else if (altitude <= 5000)
    {
        return calculate_target_pitch(altitude, 1000, 5000, 90, 70);
    }
    else if (altitude <= 20000)
    {
        return calculate_target_pitch(altitude, 5000, 20000, 70, 45);
    }

    return 45;
}

double calculate_angular_error(double target, double actual)
{
    double error = target - actual;

    if (error >= 180)
    {
        error = error - 360;
    }
    else if (error <= -180)
    {
        error = error + 360;
    }
    return error;
}