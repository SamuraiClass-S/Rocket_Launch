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
#include "math/vector3.hpp"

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

        float pre_throttle = rocket_control.throttle();
        int32_t pre_curr_stage = rocket_control.current_stage();

        /*VectorVessel activate_next_stage = rocket_control.activate_next_stage();*/

        ///----- TELEMETRY ACQUISITION -----///
        std::cout << "========== PRELAUNCH CHECK ==========" << std::endl;
        std::cout << "Rocket_name: " << rocket_name << std::endl;
        std::cout << "SAS: " << is_sas << std::endl;
        std::cout << "Throttle: " << pre_throttle * 100 << "%" << std::endl;
        std::cout << "Curr_stage: " << pre_curr_stage << std::endl;

        std::cout << std::endl;
        std::cout << "============ CELESTIAL BODY ============ " << std::endl;
        std::cout << "Body_name: " << body_name << std::endl;
        std::cout << "Body_mass: " << body_mass << std::endl;

        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        std::cout << "========== COUNTDOWN ==========" << std::endl;
        for (int i = 4; i <= 1; i--)
        {
            std::cout << i << "..." << std::endl;
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        std::cout << "IGNITION..." << std::endl;
        rocket_control.set_throttle(1);
        rocket_control.activate_next_stage();

        ///----- TELEMETRY LOOP -----///
        for (int i = 0; i < 200; i++)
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
            print_vector(vector_normalize(inertial_vector));

            std::cout << "\n============ TELEMETRY VESSEL ============ " << std::endl;

            std::cout << "Throttle: " << throttle * 100 << "%" << std::endl;
            std::cout << "Curr_altitude: " << altitude << " m" << std::endl;
            std::cout << "Curr_stage: " << curr_stage << std::endl;

            std::cout << std::endl;
            std::cout << "--- INERTIAL VELOCITY DIRECTION ---" << std::endl;
            std::cout << "Rotating speed: " << rotating_speed << " m/s" << std::endl;
            std::cout << "Not rotating speed: " << inertial_speed << " m/s" << std::endl;

            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
    else
    {
        std::cout << "there is anything" << std::endl;
    }

    ///-----TELEMETRY OUTPUT-----///
    std::cout << "Connection established\n";

    std::cin.get();
}
