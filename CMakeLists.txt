cmake_minimum_required(VERSION 3.10)

project(SmartHomeSecurity)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(smart_home 
    main.cpp 
    queuea.cpp 
    SmartHomeNetwork.cpp
)
