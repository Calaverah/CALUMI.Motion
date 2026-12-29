qt_add_executable(${PROJECT_NAME}
        main.cpp
)

if(WIN32 AND MSVC)
    target_sources(${PROJECT_NAME}
            PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/src/CALUMI.Motion.rc
            ${CMAKE_CURRENT_SOURCE_DIR}/src/resource.h
    )

    #    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    #            COMMAND ${CMAKE_COMMAND} -E copy_if_different
    #            $<TARGET_FILE:CALUMI.Animation>
    #            $<TARGET_FILE_DIR:CALUMI.Motion>
    #            COMMENT "Getting Animation DLL..."
    #    )
elseif(APPLE)

elseif(LINUX)

endif()

target_link_libraries(${PROJECT_NAME}
        PRIVATE
        Qt6::Quick
        ${PROJECT_NAME}.Core
        ${PROJECT_NAME}.UI
)

qt_import_qml_plugins(${PROJECT_NAME})

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(${PROJECT_NAME} PRIVATE DEBUG_BUILD)
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_definitions(${PROJECT_NAME} PRIVATE RELEASE_BUILD)
endif()