#include <iostream>
#include <exception>
#include <krpc.hpp>
#include <krpc/services/krpc.hpp>
#include <krpc/services/space_center.hpp>

#include <string>
#include <vector>
#include <thread>
#include <chrono>

///-----FUNCTIONS-----///

// Separate stage
void stage(krpc::services::SpaceCenter::Control &control)
{
    auto next_stage = control.activate_next_stage();
};

///-----MAIN-----///
int main()
{
    setlocale(LC_ALL, "ukr");

    ///-----CONNECTION-----///
    // Client conn = connect();
    auto conn = krpc::connect("Launch", "127.0.0.1", 50000, 50001);

    // Creating obj "obj_client"
    krpc::services::SpaceCenter obj_client(&conn);
    auto vessel = obj_client.active_vessel();

    ///-----VARIABLE-----///

    // Creating variable SpaceCenter Resource all_resources_stage
    std::vector<krpc::services::SpaceCenter::Resource> all_resources_stage;

    // Vessel's objects
    std::string name = vessel.name();
    auto info_flight = vessel.flight();
    auto info_resources = vessel.resources();
    auto info_control = vessel.control();

    //----FLAGS----//

    ///-----INITIAL SETTINGS-----///

    // set throttle
    info_control.set_throttle(1.0);

    // shooting first stage
    stage(info_control);

    ///-----GENERAL WHILE----///

    while (true)
    {
        system("cls");

        // NameFuel
        std::vector<std::string> fuel_name = info_resources.names();
        float LiquidFuel = info_resources.amount("LiquidFuel");
        float ElectricCharge = info_resources.amount("ElectricCharge");

        // Altitude
        double altitude = info_flight.mean_altitude();
        if (LiquidFuel = 0.1f)
        {
            stage(info_control);
            std::cout << "[System]: Stage on 15km succefully is separated!" << std::endl;
        }

        int32_t crnt_stage_num = info_control.current_stage();

        try
        {
            auto crnt_stage_obj = vessel.stage_at(crnt_stage_num);
            auto stage_resources_obj = crnt_stage_obj.resources();
            all_resources_stage = stage_resources_obj.all();
        }
        catch (const std::exception &e)
        {
            all_resources_stage.clear();
            std::cout << "[Warning]: No decouple stage found for index " << crnt_stage_num << std::endl;
        }

        std::cout << "[Stage of engines]: Launch engines..." << std::endl;
        for (auto &resource : all_resources_stage)
        {
            std::string name = resource.name();
            float amount = resource.amount();
            float density = resource.density();

            std::cout << "Kind of resource: " << name << std::endl;
            std::cout << "Amount          : " << amount << std::endl;
            std::cout << "Density         : " << density << std::endl;
            std::cout << "-----------------------" << std::endl;
        }

        // TELEMETRY OUTPUT :D
        std::cout << "============TELEMETRY VESSEL============ " << std::endl;
        std::cout << "Name vessel: " << name << std::endl;
        std::cout << "Altitude: " << altitude << std::endl;

        for (auto &one_name : fuel_name)
        {
            std::cout << "fuel_name: " << one_name << std::endl;
        }
        std::cout << "General_Liquid_amount: " << LiquidFuel << std::endl;
        std::cout << "General_ElectricCharge: " << ElectricCharge << std::endl;

        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }
}