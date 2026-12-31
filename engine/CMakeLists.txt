include(FetchContent)

file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
if(WIN32)
    list(FILTER ENGINE_SOURCES EXCLUDE REGEX "/platform/linux/")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    list(FILTER ENGINE_SOURCES EXCLUDE REGEX "/platform/windows/")
else()
    message(FATAL_ERROR "Unsupported platform")
endif()
add_library(engine STATIC ${ENGINE_SOURCES})

# Imgui setup
FetchContent_Declare(imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.90.4
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(imgui)
set(IMGUI_DIR ${imgui_SOURCE_DIR})
file(GLOB IMGUI_SOURCES ${IMGUI_DIR}/*.cpp)
if(WIN32)
    list(APPEND IMGUI_SOURCES
        "${IMGUI_DIR}/backends/imgui_impl_win32.cpp"
        "${IMGUI_DIR}/backends/imgui_impl_dx11.cpp"
    )
endif()
add_library(imgui STATIC ${IMGUI_SOURCES})
if(WIN32)
    target_link_libraries(imgui PRIVATE
        d3d11 d3dcompiler dxgi dwmapi
    )
endif()
target_include_directories(imgui PUBLIC
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

# Spdlog setup
FetchContent_Declare(spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.16.0
)
FetchContent_MakeAvailable(spdlog)

# Engine setup
target_include_directories(engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_compile_definitions(engine
    PUBLIC
    $<$<CONFIG:Debug>:ENGINE_DEBUG=1>
    $<$<CONFIG:RelWithDebInfo>:ENGINE_DEVELOPMENT=1>
    $<$<CONFIG:Release>:ENGINE_SHIP=1>
)
target_link_libraries(engine
    PUBLIC spdlog::spdlog
    PRIVATE imgui
)
target_precompile_headers(engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/pch.h)
if(WIN32)
    target_compile_definitions(engine PUBLIC
        WIN32_LEAN_AND_MEAN # Reduces the size of the Win32 header files by excluding some of the less used APIs
        NOMINMAX # Avoid defining min and max macros by Windows that conflict with the C++ standard library
        ENGINE_PLATFORM_WINDOWS=1
    )
    target_link_libraries(engine PRIVATE
        d3d11
        d3dcompiler
        dxgi
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_compile_definitions(engine PUBLIC
        ENGINE_PLATFORM_LINUX=1
    )
endif()