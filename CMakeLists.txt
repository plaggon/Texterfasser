cmake_minimum_required(VERSION 3.20)

#set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Release>:Release>")
#set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# project name
project(Texterfasser VERSION 0.1)

set(CMAKE_CXX_STANDARD 17)

#specify sources to be all files in src
file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
file(GLOB_RECURSE MY_UI_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/resources/ui/*.ui)
file(GLOB_RECURSE MY_HEADERS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/include/*.h)

set(CMAKE_AUTOMOC ON)
set(CMAKE_PROJECT_NAME Texterfasser)
<<<<<<< HEAD
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/resources/ui")
=======
>>>>>>> 1f84a43f82a6d11e479f6a2be67e1930307cd526

#specify the executable project
add_executable(Texterfasser ${MY_SOURCES} ${MY_UI_SOURCES} ${MY_HEADERS})


#define the RESOURCES_PATH macro to find resources easily when using CMAKE, (comment when sending to others)
<<<<<<< HEAD
target_compile_definitions(Texterfasser PRIVATE RESOURCES_PATH="${CMAKE_CURRENT_SOURCE_DIR}/resources")
target_compile_definitions(Texterfasser PRIVATE TESSDATA_PATH="${CMAKE_CURRENT_SOURCE_DIR}/resources/tessdata")
=======
target_compile_definitions(Texterfasser PRIVATE RESOURCES_PATH="${CMAKE_CURRENT_SOURCE_DIR}/resources/*")
>>>>>>> 1f84a43f82a6d11e479f6a2be67e1930307cd526

#same thing as above but for usage without CMAKE, (uncomment when needed)
#target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC RESOURCES_PATH="./resources/*")
#target_compile_definitions(Texterfasser PRIVATE TESSDATA_PATH="./resources/tessdata/")

# let cmake locate the required Qt6 packages
find_package(Qt6 COMPONENTS Core Gui Widgets REQUIRED)

include($ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake)

find_package(leptonica)
find_package(Tesseract)


target_include_directories(Texterfasser PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_include_directories(Texterfasser PRIVATE "$ENV{VCPKG_ROOT}")


target_link_libraries(Texterfasser PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)
target_link_libraries(Texterfasser PRIVATE leptonica)
target_link_libraries(Texterfasser PRIVATE Tesseract::libtesseract)


