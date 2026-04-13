# Standard routine
cmake_minimum_required(VERSION 3.16)
project(eeg_proj)


set(AUI_VERSION 3abfecb9)
# Use AUI.Boot
file(
        DOWNLOAD
        https://raw.githubusercontent.com/aui-framework/aui/${AUI_VERSION}/aui.boot.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/aui.boot.cmake)
include(${CMAKE_CURRENT_BINARY_DIR}/aui.boot.cmake)

# import AUI
auib_import(AUI https://github.com/aui-framework/aui
        VERSION ${AUI_VERSION}
        COMPONENTS core views)

aui_executable(eeg_proj)

target_sources(eeg_proj PRIVATE third_party/CppLinuxSerial/SerialPort.cpp)
target_include_directories(eeg_proj PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/third_party)

# Link required libs
aui_link(eeg_proj PRIVATE aui::core aui::views -lfftw3 -lm)

aui_enable_tests()
