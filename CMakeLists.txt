cmake_minimum_required(VERSION 3.25)

project(EXFTXUI)

add_library(exftxui STATIC)
add_library(exftxui::exftxui ALIAS exftxui)

add_subdirectory(thirdparty)
target_compile_features(exftxui PRIVATE cxx_std_20)
target_link_libraries(exftxui PUBLIC ftxui::ftxui)
target_include_directories(exftxui PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include)

add_subdirectory(src)
