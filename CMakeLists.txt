cmake_minimum_required(VERSION 3.26)

project(CALUMI.Motion VERSION 0.2.0.0 LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(QT_QML_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/qml")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

# Informing Model where to look for syntax highlighting / autocomplete
list(APPEND QML_IMPORT_PATH
        "${QT_QML_OUTPUT_DIRECTORY}"
        "${CMAKE_BINARY_DIR}/.qt"
)
list(REMOVE_DUPLICATES QML_IMPORT_PATH)
set(QML_IMPORT_PATH "${QML_IMPORT_PATH}" CACHE STRING "QML Import Paths" FORCE)

find_package(Qt6 REQUIRED COMPONENTS
        Core
        Quick
        QuickControls2
        Test
)

set(CMAKE_AUTORCC ON)

qt_standard_project_setup(REQUIRES 6.10)

add_subdirectory(src)
add_subdirectory(ui)
add_subdirectory(app)

