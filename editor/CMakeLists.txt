file(GLOB_RECURSE UI_SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_executable(editor WIN32 ${UI_SOURCES})

target_precompile_headers(editor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/pch.h)
target_link_libraries(editor PRIVATE engine)