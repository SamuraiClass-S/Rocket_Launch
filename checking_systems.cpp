#include <iostream>
#include <exception>
#include <krpc.hpp>
#include <krpc/services/krpc.hpp>
#include <krpc/services/space_center.hpp>

#include <string>
#include <vector>
#include <thread>
#include <chrono>
int main() {
    setlocale(LC_ALL,"ukr");


    /*Client conn = connect();*/
    auto conn = krpc::connect("Launch", "127.0.0.1", 50000, 50001);
     
    krpc::services::SpaceCenter obj_client (&conn);
    auto vessel = obj_client.active_vessel();
    std::string name = vessel.name();

    while (true)
    {
        system("cls");
   
        //OBJECTS

        auto info_resources = vessel.resources();
        auto info_flight = vessel.flight();

        std::vector<std::string> fuel_name = info_resources.names();
        float fuel_amount = info_resources.amount("LiquidFuel");

        double altitude = info_flight.mean_altitude();
        
        

        //TELEMETRY OUTPUT :D
        std::cout <<"============TELEMETRY VESSEL============ "<<std::endl;
        std::cout <<"Name vessel: "<< name << std::endl;
        std::cout <<"Altitude: "<< altitude << std::endl;
        for (auto &one_name : fuel_name){
            std::cout <<"fuel_name: "<< one_name << std::endl;
        }
        std::cout <<"Liquid_amount: "<< fuel_amount << std::endl;

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    

}