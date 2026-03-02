cmake_minimum_required(VERSION 3.16)

project(esp32_ph_controller)

set(EXTRA_COMPONENT_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/components)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

project_start(esp32_ph_controller)
