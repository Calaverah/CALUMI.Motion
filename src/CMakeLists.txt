qt_add_library(${PROJECT_NAME}.Core STATIC)

qt_add_qml_module(${PROJECT_NAME}.Core
        URI "CALUMI.Motion.Core"
        VERSION 1.0
        RESOURCE_PREFIX "/qt/qml"
)

#target_include_directories(${PROJECT_NAME}.Core
#    PUBLIC
#        src
#)

target_link_libraries(${PROJECT_NAME}.Core
        PUBLIC
        Qt6::Core
        Qt6::Qml
        Qt6::Quick
        Qt6::QuickControls2
)

target_include_directories(${PROJECT_NAME}.Core
    PUBLIC
        node
        util
        graph
        interface
)

add_subdirectory(node)
add_subdirectory(util)
add_subdirectory(graph)
add_subdirectory(interface)