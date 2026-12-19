cmake_minimum_required(VERSION 3.15) # Оновлюємо базову версію, бо kRPC 0.6.0 вимагає мінімум 3.15

project(Rocket_Launch)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# 2. Підключаємо нову папку
add_subdirectory("libs/krpc")



# 3. Наш головний файл
add_executable(Rocket_Launch
    Launch_system.cpp
    math/math_utils.cpp
    control/pid_controller.cpp
    
)


# Мы приказываем компилятору считать папку include главной базой
target_link_libraries(Rocket_Launch PRIVATE krpc::krpc)

# 4. Лінкуємо все разом. 
# Зверни увагу: kRPC тепер сам передасть нам шляхи до ASIO і Protobuf, 
# тому нам більше не треба писати target_include_directories та find_package!

if(WIN32)
    target_link_libraries(Rocket_Launch PRIVATE ws2_32)
endif()