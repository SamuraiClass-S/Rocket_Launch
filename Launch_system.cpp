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
#include <cmath>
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
using SpaceVectorStages = std::vector<SpaceCenter::Stage>;
using SpaceStage = SpaceCenter::Stage;
using SpaceResources = SpaceCenter::Resources;
using SpaceResource = SpaceCenter::Resource;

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
        ReferenceFrame surface_reference = rocket.surface_reference_frame();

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
        double circularization_burn_time = -1.0;

        bool burn_started = false;

        ///----- FLIGHT CONFIGURATION -----///

        constexpr double turn_start_pitch = 90;   // degrees
        constexpr double turn_start_roll = 0;     // degrees
        constexpr double turn_start_heading = 90; // degrees

        // ----- MISSION CONFIGURATION -----

        constexpr double target_apoapsis = 200000;  // Target goal
        constexpr double target_periapsis = 200000; // Target goal
        constexpr double preparation_time = 60.0;   // Preparation time before apoapsis
        constexpr double orbit_tolerance = 5000.0;  // meters
        constexpr double burn_start_delay = 1.5;    // seconds

        // ----- CELESTIAL BODY PARAMETERS -----

        double body_mu = celestial_body.gravitational_parameter();
        double body_radius = celestial_body.equatorial_radius();

        // ----- ORBITAL CALCULATIONS -----

        const double target_orbit_radius = body_radius + target_apoapsis;

        // v_circ = sqrt(mu / r)
        const double circular_velocity = std::sqrt(body_mu / target_orbit_radius);

        ///----- GUIDANCE CONTROL CONFIGURATION -----///

        double target_pitch = turn_start_pitch;
        double target_roll = turn_start_roll;
        double target_heading = turn_start_heading;

        ///----- PITCH CONTROLLER -----///

        constexpr double kp_pitch = 0.05;  // Proportional component coefficients
        constexpr double ki_pitch = 0.001; // integral component coefficients
        constexpr double kd_pitch = 0.01;  // differential component coefficient;

        double integral_pitch = 0.0;       // accumulation of errors
        double previous_pitch_error = 0.0; // previous error
        bool first_pitch_sample = true;    // First Pitch_PID measurement

        ///----- ROLL CONTROLLER -----///

        constexpr double kp_roll = 0.01; // Proportional component coefficients
        constexpr double ki_roll = 0.0;  // integral component coefficients
        constexpr double kd_roll = 0.01; // differential component coefficient;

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

        int32_t last_staged_from = -1; // last stage

        ///----- TELEMETRY LOOP -----///
        for (int i = 0; i < 3000; i++)
        {

            // ----- FLIGHT TELEMETRY -----
            double altitude = rocket_orbit.altitude();
            const double apoapsis_altitude = rocket_orbit.apoapsis_altitude();
            const double periapsis_altitude = rocket_orbit.periapsis_altitude();

            double time_to_apoapsis = rocket_orbit.time_to_apoapsis();
            double time_to_periapsis = rocket_orbit.time_to_periapsis();

            VelocityTuple rotating_velocity = rocket.velocity(body_reference);
            VelocityTuple non_rotating_velocity = rocket.velocity(non_rotating_reference);

            VelocityTuple local_prograde = obj_client.transform_direction(
                non_rotating_velocity,
                non_rotating_reference,
                surface_reference);

            const double up = std::get<0>(local_prograde);
            const double north = std::get<1>(local_prograde);
            const double east = std::get<2>(local_prograde);

            double horizontal_velocity = std::sqrt(pow(north, 2) + std::pow(east, 2));
            double prograde_pitch = radian_to_degree(std::atan2(up, horizontal_velocity));
            double prograde_heading = radian_to_degree(std::atan2(east, north));

            if (prograde_heading < 0)
            {
                prograde_heading += 360;
            }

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

            // Delta v_est = v_circ - v_actual
            double speed_deficit = circular_velocity - inertial_speed;

            int32_t current_stage = rocket_control.current_stage();

            // ========== BURN PLANNING ==========

            // ----- Initial state -----

            double remaining_delta_v = speed_deficit;
            double planned_burn_time = -1; // aculumative of burn time

            if (current_phase == FlightPhase::Coasting && rocket.delta_v_ready() && remaining_delta_v > 0)
            {
                planned_burn_time = 0.0;

                // ----- Multi-stage burn calculation -----

                for (int32_t stage_number = current_stage; stage_number >= 1; --stage_number)
                {
                    // Stage data
                    SpaceStage stage = rocket.stage_at(stage_number);

                    double stage_delta_v = stage.delta_v();
                    double stage_burn_time = stage.burn_time();

                    // Data validation
                    if (stage_delta_v <= 0.0)
                    {
                        continue;
                    }

                    // Full stage burn
                    if (remaining_delta_v > stage_delta_v)
                    {
                        remaining_delta_v = remaining_delta_v - stage_delta_v;
                        planned_burn_time += stage_burn_time;
                    }
                    // Partial stage burn
                    else
                    {
                        planned_burn_time += stage_burn_time * (remaining_delta_v / stage_delta_v);
                        remaining_delta_v = 0;
                        break;
                    }
                }
            }

            // ----- Burn plan validation -----

            if (remaining_delta_v > 0)
            {
                planned_burn_time = -1;
            }

            // ========== END OF BURN PLANNING ==========

            ///----- FINITE STATE MACHINE  -----///

            switch (current_phase)
            {
            case FlightPhase::VerticalAscent:
                if (altitude >= 1000 && rotating_speed >= 150)
                {
                    current_phase = FlightPhase::GravityTurn;
                    rocket_control.set_sas(false);

                    integral_pitch = 0;
                    first_pitch_sample = true;

                    integral_roll = 0;
                    first_roll_sample = true;

                    integral_heading = 0;
                    first_heading_sample = true;
                }
                break;

            case FlightPhase::GravityTurn:

                target_pitch = calculate_ascent_pitch(altitude);
                rocket_control.set_sas(false);
                rocket_control.set_rcs(true);

                if (apoapsis_altitude >= target_apoapsis)
                {
                    rocket_control.set_throttle(0);
                    rocket_control.set_pitch(0);
                    rocket_control.set_roll(0);
                    rocket_control.set_yaw(0);

                    integral_pitch = 0.0;
                    first_pitch_sample = true;

                    integral_roll = 0.0;
                    first_roll_sample = true;

                    integral_heading = 0.0;
                    first_heading_sample = true;

                    current_phase = FlightPhase::Coasting;
                }

                break;

            case FlightPhase::Coasting:

                if (planned_burn_time > 0 &&
                    time_to_apoapsis <= planned_burn_time / 2.0 + preparation_time)
                {

                    circularization_burn_time = planned_burn_time;

                    current_phase = FlightPhase::Circularization;
                    target_pitch = prograde_pitch;
                    target_heading = prograde_heading;
                }

                break;

            case FlightPhase::Circularization:

                target_pitch = prograde_pitch;
                target_heading = prograde_heading;

                if (!burn_started && circularization_burn_time > 0 && time_to_apoapsis <= circularization_burn_time / 2 - burn_start_delay)
                {
                    rocket_control.set_throttle(1);
                    burn_started = true;
                }

                if (burn_started && periapsis_altitude >= target_periapsis - orbit_tolerance)
                {
                    rocket_control.set_throttle(0.0f);
                    rocket_control.set_pitch(0.0f);
                    rocket_control.set_roll(0.0f);
                    rocket_control.set_yaw(0.0f);

                    current_phase = FlightPhase::OrbitReached;
                }

                break;

            case FlightPhase::OrbitReached:

                const double apoapsis_error = std::abs(target_apoapsis - apoapsis_altitude);
                const double periapsis_error = std::abs(target_periapsis - periapsis_altitude);

                if (apoapsis_error <= orbit_tolerance && periapsis_error <= orbit_tolerance)
                {
                    std::cout << "WE ARE IN ORBIT" << std::endl;
                }
                else
                {
                    std::cout << "targets wasnt be reached" << std::endl;
                }

                break;
            }

            // ========== FINITE STATE MACHINE ==========

            // Real Time
            current_time = obj_client.ut();
            dt = current_time - previous_time;
            if (dt <= 0)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                continue;
            }
            previous_time = current_time;

            const bool pid_enabled = (current_phase == FlightPhase::GravityTurn || current_phase == FlightPhase::Circularization);

            // PITCH_PID Calculating

            // TELEMETRY
            double actual_pitch = rocket_flight.pitch();
            double pitch_error = target_pitch - actual_pitch;

            // DEFAULT OUTPUT
            double pitch_p = 0.0;
            double pitch_i = 0.0;
            double pitch_d = 0.0;
            double pitch_pid = 0.0;

            if (pid_enabled)
            {
                if (first_pitch_sample)
                {
                    previous_pitch_error = pitch_error;
                    first_pitch_sample = false;
                }

                pitch_p = calculate_p(pitch_error, kp_pitch);
                pitch_i = calculate_i(pitch_error, ki_pitch, dt, integral_pitch);
                pitch_d = calculate_d(pitch_error, kd_pitch, dt, previous_pitch_error);

                pitch_pid = calculate_pid(pitch_p, pitch_i, pitch_d);
            }

            // ROLL_PID Calculating

            // TELEMETRY
            double actual_roll = rocket_flight.roll();
            double roll_error = calculate_angular_error(target_roll, actual_roll);

            // DEFAULT OUTPUT
            double roll_p = 0.0;
            double roll_i = 0.0;
            double roll_d = 0.0;
            double roll_pid = 0.0;

            if (pid_enabled)
            {
                if (first_roll_sample)
                {
                    previous_roll_error = roll_error;
                    first_roll_sample = false;
                }

                roll_p = calculate_p(roll_error, kp_roll);
                roll_i = calculate_i(roll_error, ki_roll, dt, integral_roll);
                roll_d = calculate_d(roll_error, kd_roll, dt, previous_roll_error);
                roll_pid = calculate_pid(roll_p, roll_i, roll_d);
            }

            // HEADING_PID Calculating

            // TELEMETRY
            double actual_heading = rocket_flight.heading();
            double heading_error = calculate_angular_error(target_heading, actual_heading);

            // DEFAULT OUTPUT
            double heading_p = 0.0;
            double heading_i = 0.0;
            double heading_d = 0.0;
            double heading_pid = 0.0;

            if (pid_enabled)
            {
                if (first_heading_sample)
                {
                    previous_heading_error = heading_error;
                    first_heading_sample = false;
                }

                heading_p = calculate_p(heading_error, kp_heading);
                heading_i = calculate_i(heading_error, ki_heading, dt, integral_heading);
                heading_d = calculate_d(heading_error, kd_heading, dt, previous_heading_error);
                heading_pid = calculate_pid(heading_p, heading_i, heading_d);
            }

            // Testing PID
            if (pid_enabled)
            {
                rocket_control.set_pitch(pitch_pid);

                bool roll_enabled = std::abs(actual_pitch) <= 80.0;
                bool heading_enabled = roll_enabled; //&& std::abs(roll_error) <= 5.0;

                if (roll_enabled)
                {
                    rocket_control.set_roll(roll_pid);
                }
                else
                {
                    rocket_control.set_roll(0.0);
                    integral_roll = 0.0;
                    first_roll_sample = true;
                }

                if (heading_enabled)
                {
                    rocket_control.set_yaw(heading_pid);
                }
                else
                {
                    rocket_control.set_yaw(0.0);
                    integral_heading = 0.0;
                    first_heading_sample = true;
                }
            }

            // ----- PROPULSION TELEMETRY -----

            float throttle = rocket_control.throttle();
            double actual_thrust = rocket.thrust();

            bool thrust_requested = false;
            bool thrust_produced = false;

            if (throttle > 0.0f)
            {
                thrust_requested = true;
            }

            if (actual_thrust > 0.0f)
            {
                thrust_produced = true;
            }

            const bool is_thrust_missing = thrust_requested && !thrust_produced;
            const bool staging_allowed = (current_phase == FlightPhase::GravityTurn) || (current_phase == FlightPhase::Circularization);

            const bool has_next_propulsive_stage = (current_stage == 2 || current_stage == 3);
            const bool can_read_stage_resources = current_stage >= 1 && current_stage <= 3;

            float liquid_fuel = 0.0f;
            float oxidizer = 0.0f;
            bool propellant_depleted = false;

            if (can_read_stage_resources)
            {
                SpaceStage stages = rocket.decouple_stage_at(current_stage - 1);

                SpaceResources resources = stages.resources(false);

                liquid_fuel = resources.amount("LiquidFuel");
                oxidizer = resources.amount("Oxidizer");

                bool has_liquid_fuel = false;
                bool has_oxidizer = false;

                if (liquid_fuel > 0.0f)
                {
                    has_liquid_fuel = true;
                }
                if (oxidizer > 0.0f)
                {
                    has_oxidizer = true;
                }

                const bool has_propellant = has_liquid_fuel && has_oxidizer;
                propellant_depleted = !has_propellant;
            }

            float available_thrust = rocket.available_thrust();
            float current_mass = rocket.mass();

            double available_acceleration = 0;
            double estimated_burn_time = -1;

            if (current_mass > 0.0 && available_thrust > 0.0)
            {
                // a = F / m
                available_acceleration = available_thrust / current_mass;

                if (speed_deficit > 0)
                {
                    // t_burn = Delta v_est / a
                    estimated_burn_time = speed_deficit / available_acceleration;
                }
            }

            // ----- STAGING DECISION -----

            const bool staging_required = is_thrust_missing && staging_allowed && propellant_depleted && has_next_propulsive_stage;

            if (staging_required && current_stage != last_staged_from)
            {
                rocket_control.activate_next_stage();

                last_staged_from = current_stage;
                std::cout << "Stage activation command sent" << std::endl;
            }
            if (i % 5 == 0)
            {

                /// std::cout << "\x1b[2J\x1b[H";
                if (current_phase == FlightPhase::GravityTurn)
                {
                    std::cout << "FlightPhase: GravityTurn" << std::endl;
                }
                else if (current_phase == FlightPhase::Coasting)
                {
                    std::cout << "FlightPhase: Coasting" << std::endl;
                }
                else if (current_phase == FlightPhase::Circularization)
                {
                    std::cout << "FlightPhase: Circularization" << std::endl;
                }
                else if (current_phase == FlightPhase::OrbitReached)
                {
                    std::cout << "FlightPhase: OrbitReached" << std::endl;
                }
                else
                {
                    std::cout << "FlightPhase: VerticalAscent" << std::endl;
                }

                std::cout << "PID enabled: " << pid_enabled << std::endl;

                std::cout << "\n============ LOCAL PROGRADE ============" << std::endl;

                std::cout << "Up: " << std::get<0>(local_prograde) << std::endl;
                std::cout << "North: " << std::get<1>(local_prograde) << std::endl;
                std::cout << "East: " << std::get<2>(local_prograde) << std::endl;
                std::cout << "Horizontal Velocity: " << horizontal_velocity << std::endl;
                std::cout << "Prograde Pitch: " << prograde_pitch << std::endl;
                std::cout << "Prograde Heading: " << prograde_heading << std::endl;

                std::cout << "\n============ TEST TELEMETRY  ============" << std::endl;

                std::cout << "Real time: " << current_time << std::endl;
                std::cout << "Difference between iterations: " << dt << std::endl;

                std::cout << "Pitch PID: " << pitch_pid << std::endl;
                std::cout << "Target pitch: " << target_pitch << std::endl;
                std::cout << "Actual pitch: " << actual_pitch << std::endl;
                std::cout << "Pitch error: " << pitch_error << std::endl;
                std::cout << "part of integral_pitch: " << integral_pitch << std::endl;

                std::cout << "Roll PID: " << roll_pid << std::endl;
                std::cout << "Target roll: " << target_roll << std::endl;
                std::cout << "Actual roll: " << actual_roll << std::endl;
                std::cout << "Roll error: " << roll_error << std::endl;
                std::cout << "part of integral_roll: " << integral_roll << std::endl;

                std::cout << "Heading PID: " << heading_pid << std::endl;
                std::cout << "Target heading: " << target_heading << std::endl;
                std::cout << "Actual heading: " << actual_heading << std::endl;
                std::cout << "Heading error: " << heading_error << std::endl;
                std::cout << "part of integral_heading: " << integral_heading << std::endl;

                ///----- AUTOMATION STAGING STAGES  -----///

                std::cout << "\n============ STAGE TELEMETRY  ============" << std::endl;

                std::cout << "Stage: " << current_stage << std::endl;

                if (can_read_stage_resources)
                {
                    std::cout << "LiquidFuel: " << liquid_fuel << std::endl;
                    std::cout << "Oxidizer: " << oxidizer << std::endl;
                }
                else
                {
                    std::cout << "Stage resources: Not available" << std::endl;
                }

                std::cout << "Throttle: " << throttle * 100 << "%" << std::endl;
                std::cout << "Actual thrust: " << actual_thrust / 1000 << " KN" << std::endl;
                std::cout << "Current mass: " << current_mass << " kg" << std::endl;
                std::cout << "Available thrust: " << available_thrust << " N" << std::endl;
                std::cout << "Available acceleration: " << available_acceleration << " m/s^2" << std::endl;
                std::cout << "Estimated burn time: " << estimated_burn_time << " s" << std::endl;

                if (current_phase == FlightPhase::Coasting)
                {
                    std::cout << "\n============ BURN PLANNING ============" << std::endl;

                    const bool delta_v_ready = rocket.delta_v_ready();

                    std::cout << "Delta-v ready" << delta_v_ready << std::endl;

                    if (delta_v_ready)
                    {

                        std::cout << "Available delta-v: " << rocket.delta_v()
                                  << " m/s" << std::endl;

                        for (SpaceStage &stage : rocket.stages())
                        {
                            std::cout << "Stage: " << stage.number() << std::endl;
                            std::cout << "Delta-v: " << stage.delta_v() << " m/s" << std::endl;
                            std::cout << "Burn time: " << stage.burn_time() << " s" << std::endl;
                        }
                    }
                }
                std::cout << "Planned burn time: " << planned_burn_time << " s" << std::endl;

                std::cout << "\n============ FLIGHT TELEMETRY  ============" << std::endl;
                std::cout << "ALTITUDE: " << altitude / 1000 << " km" << std::endl;
                std::cout << "SURFACE SPEED: " << rotating_speed << " m/s" << std::endl;
                std::cout << "APOAPSIS: " << apoapsis_altitude / 1000 << " km" << std::endl;
                std::cout << "PERIAPSIS: " << periapsis_altitude / 1000 << " km" << std::endl;
                std::cout << "Time to apoapsis: " << time_to_apoapsis << " s" << std::endl;
                std::cout << "Time to periapsis: " << time_to_periapsis << " s" << std::endl;
                std::cout << "Speed deficit: " << speed_deficit << " m/s" << std::endl;
                std::cout << "Circular Velocity: " << circular_velocity << " m/s" << std::endl;

                std::cout
                    << "\n============ TECHNICAL TELEMETRY  ============" << std::endl;

                std::cout << "\n--- INERTIAL VELOCITY DIRECTION ---" << std::endl;
                print_vector(vector_normalize(inertial_vector));
                std::cout << "Rotating speed: " << rotating_speed << " m/s" << std::endl;
                std::cout << "Not rotating speed: " << inertial_speed << " m/s" << std::endl;

                std::cout << "\n============ MISSION TARGET  ============" << std::endl;
                std::cout << "Apoapsis: " << target_apoapsis << std::endl;
                std::cout << "Periapsis:" << target_periapsis << std::endl;
                std::cout << std::endl;
                std::cout << std::endl;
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
