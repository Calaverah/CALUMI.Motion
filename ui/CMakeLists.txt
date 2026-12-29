qt_add_qml_module(${PROJECT_NAME}.UI
        URI "CALUMI.Motion.UI"
        VERSION 1.0
        RESOURCE_PREFIX "/qt/qml"
        QML_FILES
            Main.qml
        DEPENDENCIES
            TARGET ${PROJECT_NAME}.Core
)

target_link_libraries(${PROJECT_NAME}.UI
    PRIVATE
        ${PROJECT_NAME}.Core
        Qt6::Quick
)