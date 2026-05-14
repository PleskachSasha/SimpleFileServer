cmake_minimum_required(VERSION 3.22)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/src)
include_directories(${CMAKE_SOURCE_DIR}/src/Logger)
include_directories(${CMAKE_SOURCE_DIR}/src/Command)
include_directories(${CMAKE_SOURCE_DIR}/src/CommandHandler)
include_directories(${CMAKE_SOURCE_DIR}/src/FileService)
include_directories(${CMAKE_SOURCE_DIR}/src/ClientSession)
include_directories(${CMAKE_SOURCE_DIR}/src/TcpServer)

set(BOOST_ROOT        "${CMAKE_SOURCE_DIR}/lib/boost")
set(BOOST_INCLUDEDIR  "${BOOST_ROOT}")

find_package(Boost REQUIRED COMPONENTS system filesystem iostreams)

if(NOT Boost_FOUND)
    message(FATAL_ERROR "Could not find Boost")
endif()

include_directories(${Boost_INCLUDE_DIRS})

add_executable(FileServer 
    src/server.cpp
    src/Logger/Logger.cpp
    src/CommandHandler/CommandHandler.cpp
    src/FileService/FileService.cpp
    src/ClientSession/ClientSession.cpp
    src/TcpServer/TcpServer.cpp
)
add_executable(FileClient src/client.cpp)

target_link_libraries(FileServer PRIVATE Boost::system Boost::filesystem Boost::iostreams)
target_link_libraries(FileClient PRIVATE Boost::system Boost::filesystem Boost::iostreams)

set_target_properties(FileServer PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/server
)
set_target_properties(FileClient PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/client
)
add_custom_command(
    TARGET FileServer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
            ${CMAKE_SOURCE_DIR}/test.txt
            ${CMAKE_BINARY_DIR}/server/test.txt
    COMMENT "Copying test.txt to server folder"
)