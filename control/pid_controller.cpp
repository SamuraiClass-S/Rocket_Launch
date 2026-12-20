#include "pid_controller.hpp"
#include <stdexcept>

double calculate_p(double error, double kp)
{
    return kp * error;
}

double calculate_i(double error, double ki,
                   double dt, double &integral)
{

    integral += error * dt;

    if (integral > 25)
    {
        integral = 25;
    }
    else if (integral < -25)
    {
        integral = -25;
    }

    return ki * integral;
}

double calculate_d(double error, double kd,
                   double dt, double &previous_error)
{
    if (dt <= 0)
    {
        throw std::domain_error("Invalid time interval");
    }

    double d = kd * ((error - previous_error) / dt);
    previous_error = error;
    return d;
}

double calculate_pid(double p, double i, double d)
{
    double pid = p + i + d;
    if (pid < -1)
    {
        pid = -1;
    }
    if (pid > 1)
    {
        pid = 1;
    }

    return pid;
}