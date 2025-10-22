cmake_minimum_required(VERSION 4.0)
project(NetworkDataLoader)

set(CMAKE_CXX_STANDARD 14)

add_executable(NetworkDataLoader main.cpp
        network/CurlDataLoader.cpp
        network/CurlDataLoader.h
        logic/JsonListParser.cpp
        logic/JsonListParser.h
        logic/User.h
        logic/User.cpp
        logic/Listeners.h
        ui/UsersViewModel.cpp
        ui/UsersViewModel.h
        logic/Deserializable.h)

find_package (CURL)
if (CURL_FOUND)
    include_directories(${CURL_INCLUDE_DIRS})
    target_link_libraries(NetworkDataLoader ${CURL_LIBRARIES})
else()
    MESSAGE(FATAL_ERROR "LibCurl is not found in your system.")
endif (CURL_FOUND)

find_package(JsonCpp REQUIRED)
target_link_libraries(NetworkDataLoader jsoncpp_lib)

