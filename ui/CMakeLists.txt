file(GLOB_RECURSE UI_SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_executable(ui ${UI_SOURCES})

target_link_libraries(ui PRIVATE engine)