#pragma once

double calculate_p(double error, double kp);

double calculate_i(double error, double ki,
                   double dt, double &integral);

double calculate_d(double error, double kd,
                   double dt, double &previous_error);

double calculate_pid(double p, double i, double d);