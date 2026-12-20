#include <iostream>
#include <exception>
#include <krpc.hpp>
#include <krpc/services/krpc.hpp>
#include <krpc/services/space_center.hpp>

#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <optional>
#include <tuple>
#include "math/math_utils.hpp"
#include "fsm/FlightPhase.hpp"
#include "control/pid_controller.hpp"

///-----TYPE ALIASES-----///
using Client = krpc::Connection;
using SpaceCenter = krpc::services::SpaceCenter;
using SpaceVessel = SpaceCenter::Vessel;
using OptionalVessel = std::optional<SpaceCenter::Vessel>;
using VectorVessel = std::vector<SpaceCenter::Vessel>;
using SpaceOrbit = SpaceCenter::Orbit;
using CelestialBody = SpaceCenter::CelestialBody;
using ReferenceFrame = SpaceCenter::ReferenceFrame;
using VelocityTuple = std::tuple<double, double, double>;
using SpaceControl = SpaceCenter::Control;
using SpaceFlight = SpaceCenter::Flight;

int main()
{
    ///-----CONNECTION-----///

    Client conn = krpc::connect("Launch", "127.0.0.1", 50000);
    SpaceCenter obj_client(conn);
    OptionalVessel vessel = obj_client.active_vessel();

    ///-----VESSEL INITIALIZATION-----///

    if (vessel.has_value())
    {
        std::cout << "there is an object" << std::endl;
        std::cout << std::endl;

        SpaceVessel rocket = vessel.value();
        std::string rocket_name = rocket.name();
        SpaceOrbit rocket_orbit = rocket.orbit();
        SpaceControl rocket_control = rocket.control();

        ///----- CELESTIAL BODY -----///

        CelestialBody celestial_body = rocket_orbit.body();
        std::string body_name = celestial_body.name();
        double body_mass = celestial_body.mass();

        ///----- REFERENCE FRAMES -----///

        ReferenceFrame body_reference = celestial_body.reference_frame();
        ReferenceFrame non_rotating_reference = celestial_body.non_rotating_reference_frame();

        ///----- IGNITION SETTINGS -----///
        bool init_sas = true;
        rocket_control.set_throttle(0);
        rocket_control.set_sas(init_sas);

        bool is_sas = rocket_control.sas();

        ///----- Orientation -----///

        SpaceFlight rocket_flight = rocket.flight();

        /*VectorVessel activate_next_stage = rocket_control.activate_next_stage();*/

        ///----- TELEMETRY ACQUISITION -----///
        std::cout << rocket_name << std::endl;
        std::cout << "SAS: " << is_sas << std::endl;

        std::cout << "========== COUNTDOWN ==========" << std::endl;
        for (int i = 3; i >= 1; i--)
        {
            std::cout << i << "..." << std::endl;
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        std::cout << "IGNITION..." << std::endl;
        rocket_control.set_throttle(1);
        rocket_control.activate_next_stage();

        FlightPhase current_phase = FlightPhase::VerticalAscent;

        ///----- FLIGHT CONFIGURATION -----///

        constexpr double turn_start_altitude = 1000; // meters
        constexpr double turn_end_altitude = 5000;   // meters

        constexpr double turn_start_pitch = 90; // degrees
        constexpr double turn_end_pitch = 70;   // degrees

        constexpr double turn_start_roll = 90; // degrees
        constexpr double turn_end_roll = 90;   // degrees

        constexpr double turn_start_heading = 0; // degrees
        constexpr double turn_end_heading = 0;   // degrees

        constexpr double turn_start_speed = 150; // m/s

        ///----- GUIDANCE CONTROL CONFIGURATION -----///

        double target_pitch = turn_start_pitch;
        double target_roll = turn_start_roll;
        double target_heading = turn_start_heading;

        ///----- PITCH CONTROLLER -----///

        constexpr double kp_pitch = 0.05;  // Proportional component coefficients
        constexpr double ki_pitch = 0.001; // integral component coefficients
        constexpr double kd_pitch = 0.01;  // differential component coefficient;

        double integral = 0.0;       // accumulation of errors
        double previous_error = 0.0; // previous error
        bool first_sample = true;    // First PID measurement

        ///----- ROLL CONTROLLER -----///

        constexpr double kp_roll = 0.01;  // Proportional component coefficients
        constexpr double ki_roll = 0.001; // integral component coefficients
        constexpr double kd_roll = 0.01;  // differential component coefficient;

        double integral_roll = 0.0;       // accumulation of errors
        double previous_roll_error = 0.0; // previous error
        bool first_roll_sample = true;    // First Roll_PID measurement

        ///----- HEADING CONTROLLER -----///

        constexpr double kp_heading = 0.01;  // Proportional component coefficients
        constexpr double ki_heading = 0.001; // integral component coefficients
        constexpr double kd_heading = 0.01;  // differential component coefficient;

        double integral_heading = 0.0;       // accumulation of errors
        double previous_heading_error = 0.0; // previous error
        bool first_heading_sample = true;    // First Heading_PID measurement

        ///----- TIME MEASUREMENT -----///

        double current_time;                    // Current simulation time (s)
        double previous_time = obj_client.ut(); // Previous simulation time (s)
        double dt;                              // Time interval (s)

        ///----- TELEMETRY LOOP -----///
        for (int i = 0; i < 700; i++)
        {

            float throttle = rocket_control.throttle();
            int32_t curr_stage = rocket_control.current_stage();
            double altitude = rocket_orbit.altitude();

            VelocityTuple rotating_velocity = rocket.velocity(body_reference);
            VelocityTuple non_rotating_velocity = rocket.velocity(non_rotating_reference);

            double x = std::get<0>(rotating_velocity);
            double y = std::get<1>(rotating_velocity);
            double z = std::get<2>(rotating_velocity);

            double inertial_x = std::get<0>(non_rotating_velocity);
            double inertial_y = std::get<1>(non_rotating_velocity);
            double inertial_z = std::get<2>(non_rotating_velocity);

            vector3 rotating_vector;
            vector3 inertial_vector;

            rotating_vector.x = x;
            rotating_vector.y = y;
            rotating_vector.z = z;

            inertial_vector.x = inertial_x;
            inertial_vector.y = inertial_y;
            inertial_vector.z = inertial_z;

            double rotating_speed = vector_magnitude(rotating_vector);
            double inertial_speed = vector_magnitude(inertial_vector);

            switch (current_phase)
            {
            case FlightPhase::VerticalAscent:
                if (altitude >= 1000 && rotating_speed >= 150)
                {
                    current_phase = FlightPhase::GravityTurn;
                    rocket_control.set_sas(false);

                    integral = 0;
                    first_sample = true;
                }
                break;

            case FlightPhase::GravityTurn:
                target_pitch = calculate_ascent_pitch(altitude);

                break;
            }

            // Real Time
            current_time = obj_client.ut();
            dt = current_time - previous_time;
            if (dt <= 0)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                continue;
            }
            previous_time = current_time;

            // PITCH_PID Calculating
            double actual_pitch = rocket_flight.pitch();
            double pitch_error = target_pitch - actual_pitch;

            if (first_sample)
            {
                previous_error = pitch_error;
                first_sample = false;
            }

            /// PITCH_PID

            double pitch_p = calculate_p(pitch_error, kp_pitch);
            double pitch_i = calculate_i(pitch_error, ki_pitch, dt, integral);
            double pitch_d = calculate_d(pitch_error, kd_pitch, dt, previous_error);
            double pitch_pid = calculate_pid(pitch_p, pitch_i, pitch_d);

            // ROLL_PID Calculating
            double actual_roll = rocket_flight.roll();
            double roll_error = calculate_angular_error(target_roll, actual_roll);

            if (first_roll_sample)
            {
                previous_roll_error = roll_error;
                first_roll_sample = false;
            }

            /// ROLL_PID
            double roll_p = calculate_p(roll_error, kp_roll);
            double roll_i = calculate_i(roll_error, ki_roll, dt, integral_roll);
            double roll_d = calculate_d(roll_error, kd_roll, dt, previous_roll_error);
            double roll_pid = calculate_pid(roll_p, 0.0, 0.0);

            double actual_thrust = rocket.thrust();

            // Testing PID
            if (current_phase == FlightPhase::GravityTurn)
            {
                rocket_control.set_pitch(pitch_pid);
                rocket_control.set_roll(roll_pid);
            }

            if (i % 5 == 0)
            {

                std::cout << "\x1b[2J\x1b[H";
                if (current_phase == FlightPhase::GravityTurn)
                {
                    std::cout << "FlightPhase: GravityTurn" << std::endl;
                }
                else
                {
                    std::cout << "FlightPhase: VerticalAscent" << std::endl;
                }

                std::cout << "\n============ TEST TELEMETRY  ============" << std::endl;
                std::cout << "Pitch PID: " << pitch_pid << std::endl;
                std::cout << "Real time: " << current_time << std::endl;
                std::cout << "Diffirence: " << dt << std::endl;

                std::cout << "Target pitch: " << target_pitch << std::endl;
                std::cout << "Actual pitch: " << actual_pitch << std::endl;
                std::cout << "Pitch error: " << pitch_error << std::endl;

                std::cout << "Roll PID: " << roll_pid << std::endl;
                std::cout << "Target roll: " << target_roll << std::endl;
                std::cout << "Actual roll: " << actual_roll << std::endl;
                std::cout << "Roll error: " << roll_error << std::endl;

                /*std::cout << "Target heading: " << target_heading << std::endl;
                std::cout << "Actual heading: " << actual_heading << std::endl;
                std::cout << "Heading error: " << heading_error << std::endl;*/

                std::cout << "Actual thrust: " << actual_thrust << " N" << std::endl;

                std::cout << "\n============ FLIGHT TELEMETRY  ============" << std::endl;
                std::cout << "ALTITUDE: " << rocket_orbit.altitude() / 1000 << " km" << std::endl;
                std::cout << "SURFACE SPEED: " << rotating_speed << " m/s" << std::endl;
                std::cout << "APOAPSIS: " << rocket_orbit.apoapsis_altitude() / 1000 << " km" << std::endl;
                std::cout << "PERIAPSIS: " << rocket_orbit.periapsis_altitude() / 1000 << " km" << std::endl;

                std::cout << "\n============ ATTITUDE CONTROL  ============" << std::endl;
                std::cout << "Target pitch: " << target_pitch << std::endl;
                std::cout << "Actual pitch: " << actual_pitch << std::endl;
                std::cout << "Pitch error: " << pitch_error << std::endl;
                std::cout << "Component_P: " << pitch_p << std::endl;
                std::cout << "Component_I: " << pitch_i << std::endl;
                std::cout << "Component_D: " << pitch_d << std::endl;
                std::cout << "part of integral: " << integral << std::endl;
                std::cout << "PID: " << pitch_pid << std::endl;

                std::cout << "Heading: " << rocket_flight.heading() << std::endl;

                std::cout << "\n============ PROPULSION  ============" << std::endl;
                std::cout << "Curr_stage: " << curr_stage << std::endl;
                std::cout << "Throttle: " << throttle * 100 << "%";
                // std::cout << "Liquid fuel: " << liquid_fuel; missed

                std::cout << "\n============ TECHNICAL TELEMETRY  ============" << std::endl;

                std::cout << "\n--- INERTIAL VELOCITY DIRECTION ---" << std::endl;
                print_vector(vector_normalize(inertial_vector));
                std::cout << "Rotating speed: " << rotating_speed << " m/s" << std::endl;
                std::cout << "Not rotating speed: " << inertial_speed << " m/s" << std::endl;

                std::cout << "\n============ MISSION TARGET  ============" << std::endl;
                std::cout << "Apoapsis: 200km" << std::endl;
                std::cout << "Periapsis: 200km\n\n\n"
                          << std::endl;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        rocket_control.set_pitch(0.0);
        rocket_control.set_roll(0.0);
        rocket_control.set_throttle(0.0);
        rocket_control.set_sas(true);
    }
    else
    {
        std::cout << "there is anything" << std::endl;
    }

    ///-----TELEMETRY OUTPUT-----///
    std::cout << "Connection established\n";

    std::cin.get();
}
