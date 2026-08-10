#include <iostream>
#include <exception>
#include <krpc.hpp>
#include <krpc/services/krpc.hpp>
#include <krpc/services/space_center.hpp>

#include <string>
#include <vector>
#include <thread>
#include <chrono>

///-----ABBREVIATION-----///
using Client = krpc::Client;
using SpaceCenter = krpc::services::SpaceCenter;
using SpaceVessel = SpaceCenter::Vessel;
using SpaceStage = SpaceCenter::Stage;
using SpaceControl = SpaceCenter::Control;
using SpaceAutoPilot = SpaceCenter::AutoPilot;
using ResourceVector = std::vector<SpaceCenter::Resource>;
using SpaceResources = SpaceCenter::Resources;
using SpaceResource = SpaceCenter::Resource;
using SpaceFlight = SpaceCenter::Flight;

///-----FUNCTIONS-----///

// Separate stage
void activate_stage(SpaceControl &control)
{
    auto next_stage = control.activate_next_stage();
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

void print_telemetry(const std::string &vessel_name, double altitude, float liquid_fuel, float electric_charge, ResourceVector &stage_resources, const std::vector<std::string> &fuel_names)
{
    system("cls");

    ///----- TELEMETRY OUTPUT :D-----///
    std::cout << "============ TELEMETRY VESSEL ============ " << std::endl;

    std::cout << "Name vessel: " << vessel_name << std::endl;
    std::cout << "Altitude: " << altitude << std::endl;
    std::cout << "-----------------------" << std::endl;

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

///-----MAIN-----///
int main()
{
    setlocale(LC_ALL, "ukr");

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

    std::vector<std::string> fuel_name = info_resources.names();

    ///-----INITIAL SETTINGS-----///

    info_control.set_throttle(1.0);
    activate_stage(info_control);

    ///-----GENERAL WHILE----///

    while (true)
    {
        // Data gathering
        float liquid_fuel = info_resources.amount("LiquidFuel");
        float electric_charge = info_resources.amount("ElectricCharge");
        double altitude = info_flight.mean_altitude();
        int32_t crnt_stage_num = info_control.current_stage();

        ResourceVector stage_resource = get_stage_resource(vessel, crnt_stage_num);

        print_telemetry(vessel_name, altitude, liquid_fuel, electric_charge, stage_resource, fuel_name);

        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }
}