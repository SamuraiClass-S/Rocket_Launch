#include <iostream>
#include <exception>
#include <krpc.hpp>
#include <krpc/services/krpc.hpp>
#include <krpc/services/space_center.hpp>

#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include "math/math_utils.hpp"
#include "control/pid_controller.hpp"

///-----ABBREVIATION-----///
using Client = krpc::Connection;
using SpaceCenter = krpc::services::SpaceCenter;
using SpaceVessel = SpaceCenter::Vessel;
using SpaceStage = SpaceCenter::Stage;
using StageVector = std::vector<SpaceCenter::Vessel>;
using SpaceControl = SpaceCenter::Control;
using SpaceAutoPilot = SpaceCenter::AutoPilot;
using ResourceVector = std::vector<SpaceCenter::Resource>;
using SpaceResources = SpaceCenter::Resources;
using SpaceResource = SpaceCenter::Resource;
using SpaceFlight = SpaceCenter::Flight;
using OptionalVessel = std::optional<SpaceCenter::Vessel>;

///-----MATH_FUNCTIONS-----///

///-----FUNCTIONS-----///

// Separate stage
void activate_stage(SpaceControl &control)
{
    StageVector next_stage = control.activate_next_stage();
}

// Retrieving stage details from Vessel

ResourceVector get_stage_resource(SpaceVessel &vessel, int32_t stage_num)
{
    try
    {
        SpaceStage current_stage = vessel.stage_at(stage_num);
        return current_stage.resources().all();
    }
    catch (const std::exception &e)
    {
        // if there are no resources we'll return {}
        return {};
    }
}

// PrintTelemetry

void print_telemetry(const std::string &vessel_name,
                     double altitude, float liquid_fuel, float electric_charge, ResourceVector &stage_resources,
                     const std::vector<std::string> &fuel_names, float pitch, float heading, float roll)
{
    system("cls");

    ///----- TELEMETRY OUTPUT :D-----///
    std::cout << "============ TELEMETRY VESSEL ============ " << std::endl;

    std::cout << "Name vessel: " << vessel_name << std::endl;
    std::cout << "Altitude: " << altitude << std::endl;

    std::cout << "-----------------------" << std::endl;

    std::cout << "============ DIRECTION ============ " << std::endl;
    std::cout << "Pitch: " << pitch << std::endl;
    std::cout << "Heading: " << heading << std::endl;
    std::cout << "Roll: " << roll << std::endl;
    /*std::cout << "Calc_pitch: " << calc_pitch << std::endl;*/

    std::cout << "============ Vessel Resource ============ " << std::endl;

    for (const std::string &name : fuel_names)
    {
        std::cout << "fuel_name: " << name << std::endl;
    }

    std::cout << "General_Liquid_amount: " << liquid_fuel << std::endl;
    std::cout << "General_ElectricCharge: " << electric_charge << std::endl;

    std::cout << "============ Current Stage Resource ============ " << std::endl;

    if (!stage_resources.empty())
    {
        for (SpaceResource &resource : stage_resources)
        {
            std::cout << "Kind of resource: " << resource.name() << std::endl;
            std::cout << "Amount          : " << resource.amount() << std::endl;
            std::cout << "Density         : " << resource.density() << std::endl;
            std::cout << "-----------------------" << std::endl;
        }
    }
    else
    {
        std::cout << "No resources for this stage" << std::endl;
    }
}

float calculate_pitch_by_altitude(float heading, double current_alt, float start_alt, float final_alt, float shape)
{
    return heading * pow(1 - (current_alt - start_alt) / (final_alt - start_alt), shape);
}

int main()
{

    Client conn = krpc::connect("Launch", "127.0.0.1", 50000);
    SpaceCenter obj_client(conn);
    OptionalVessel vessel = obj_client.active_vessel();

    std::cout << "Connection established\n";
    std::cin.get();
}

///-----MAIN-----///
/*
int dont_touch () {

    ///-----CONNECTION-----///
    Client conn = krpc::connect("Launch", "127.0.0.1", 50000, 50001);
    SpaceCenter obj_client(&conn);
    SpaceVessel vessel = obj_client.active_vessel();

    ///-----VARIABLE & OBJECTS-----///

    // Vessel's objects
    std::string vessel_name = vessel.name();
    SpaceFlight info_flight = vessel.flight();
    SpaceResources info_resources = vessel.resources();
    SpaceControl info_control = vessel.control();
    SpaceAutoPilot info_autopilot = vessel.auto_pilot();

    float heading = 0;
    float start_alt = 0;
    float final_alt = 0;
    float shape = 0;

    // Resources's objects
    std::vector<std::string> fuel_name = info_resources.names();

    // Flags
    bool stage_40km_reached = false;
    bool stage_20km_reached = false;
    bool stage_15km_reached = false;
    bool stage_10km_reached = false;
    bool stage_5km_reached = false;
    bool stage_2km_reached = false;
    bool auto_pilot_set_status = true;

    ///-----INITIAL SETTINGS-----///

    info_control.set_throttle(1.0);
    info_autopilot.set_target_pitch(90);

    /*
        std::cout << "Please set the initial parameters" << std::endl;
        std::cout << "Heading: " << std::endl;
        std::cin >> heading;
        std::cout << "Start altitude: " << std::endl;
        std::cin >> start_alt;
        std::cout << "Final altitude: " << std::endl;
        std::cin >> final_alt;
        std::cout << "Shape: " << std::endl;
        std::cin >> shape;
    */
/*
    activate_stage(info_control);

    ///-----GENERAL WHILE----///

    while (true)
    {
        // Data gathering
        float liquid_fuel = info_resources.amount("LiquidFuel");
        float electric_charge = info_resources.amount("ElectricCharge");
        double altitude = info_flight.mean_altitude();
        int32_t crnt_stage_num = info_control.current_stage();

        float pitch = info_flight.pitch();
        float heading = info_flight.heading();
        float roll = info_flight.roll();

        ResourceVector stage_resource = get_stage_resource(vessel, crnt_stage_num);
        // кустарно но да ладно це полигон братиш

        info_autopilot.set_engaged(auto_pilot_set_status);
        bool auto_pilot_status = info_autopilot.engaged();

        float calc_pitch = calculate_pitch_by_altitude(heading, altitude, start_alt, final_alt, shape);

        print_telemetry(vessel_name, altitude, liquid_fuel, electric_charge, stage_resource, fuel_name, pitch, heading, roll);

        info_autopilot.target_pitch();
        if (altitude >= 2000 && !stage_2km_reached == true)
        {
            info_autopilot.set_target_pitch(80);
            info_autopilot.set_target_heading(90);
            stage_2km_reached = true;
        }

        if (altitude >= 5000 && !stage_5km_reached == true)
        {
            info_autopilot.set_target_pitch(60);
            info_autopilot.set_target_heading(90);
            stage_5km_reached = true;
            activate_stage(info_control);
        }

        if (altitude >= 10000 && !stage_10km_reached == true)
        {
            info_autopilot.set_target_pitch(50);
            info_autopilot.set_target_heading(90);
            stage_10km_reached = true;
        }
        if (altitude >= 15000 && !stage_15km_reached == true)
        {
            info_autopilot.set_target_pitch(45);
            info_autopilot.set_target_heading(90);
            stage_15km_reached = true;
        }
        if (altitude >= 20000 && !stage_20km_reached == true)
        {
            info_autopilot.set_target_pitch(30);
            info_autopilot.set_target_heading(90);
            stage_20km_reached = true;
        }

        if (altitude >= 40000 && !stage_40km_reached == true)
        {
            activate_stage(info_control);
            stage_40km_reached = true;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}*/

/*
int main()
{
    setlocale(LC_ALL, "ukr");

    std::cout << degree_to_radian(30) << std::endl;
    std::cout << radian_to_degree(3.14) << std::endl;

    vector3 vector_1{3, 4, 0};
    vector3 vector_2{-5, 0, 0};
    vector3 vector_3{};
    vector3 vector_4{};
    vector3 vector_5{};

    try
    {
        vector3 res_1 = vector_normalize(vector_1);
        vector3 res_2 = vector_normalize(vector_2);
        vector3 res_3 = vector_normalize(vector_2);

        print_vector(res_1);
        print_vector(res_2);
        print_vector(res_3);
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }
}*/