cmake_minimum_required(VERSION 3.21)

if(POLICY CMP0207)
    cmake_policy(SET CMP0207 NEW)
endif()

#set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Release>:Release>")
#set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# project name
project(Texterfasser VERSION 0.1)

set(CMAKE_CXX_STANDARD 17)

set(X_VCPKG_APPLOCAL_DEPS_INSTALL ON)
include($ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake)

#specify sources to be all files in src
file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
file(GLOB_RECURSE MY_UI_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/resources/ui/*.ui)
file(GLOB_RECURSE MY_HEADERS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/include/*.h)

set(CMAKE_AUTOMOC ON)
set(CMAKE_PROJECT_NAME Texterfasser)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/resources/ui")


# let cmake locate the required Qt6 packages
find_package(Qt6 COMPONENTS Core Gui Widgets REQUIRED)




#specify the executable project
add_executable(Texterfasser ${MY_SOURCES} ${MY_UI_SOURCES} ${MY_HEADERS})


#define the RESOURCES_PATH macro to find resources easily when using CMAKE, (comment when sending to others)
if (${CMAKE_BUILD_TYPE} STREQUAL "Debug") 
    target_compile_definitions(Texterfasser PRIVATE RESOURCES_PATH="${CMAKE_CURRENT_SOURCE_DIR}/resources")
    target_compile_definitions(Texterfasser PRIVATE TESSDATA_PATH="${CMAKE_CURRENT_SOURCE_DIR}/resources/tessdata")

else()
    target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC RESOURCES_PATH="./resources/*")
    target_compile_definitions(Texterfasser PRIVATE TESSDATA_PATH="./resources/tessdata/")
endif()


#target_compile_definitions(Texterfasser PRIVATE RESOURCES_PATH="${CMAKE_CURRENT_SOURCE_DIR}/resources/*")

#same thing as above but for usage without CMAKE, (uncomment when needed)






find_package(leptonica)
find_package(Tesseract)


target_include_directories(Texterfasser PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_include_directories(Texterfasser PRIVATE "$ENV{VCPKG_ROOT}")


target_link_libraries(Texterfasser PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)
target_link_libraries(Texterfasser PRIVATE leptonica)
target_link_libraries(Texterfasser PRIVATE Tesseract::libtesseract)



#install area



install(TARGETS Texterfasser
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_BINDIR}
    
)

install(FILES ./resources/tessdata/eng.traineddata DESTINATION ${CMAKE_INSTALL_BINDIR}/resources/tessdata)





qt_generate_deploy_app_script(
    TARGET Texterfasser
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)

install(SCRIPT ${deploy_script})

# Configure CPack for ZIP
set(CPACK_GENERATOR "ZIP")
set(CPACk_SOURCE_GENERATOR "ZIP")
include(CPack)