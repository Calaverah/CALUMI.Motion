target_sources(${PROJECT_NAME}.Core
    PUBLIC
        INode.h
        PortList.h
        NodeType.h
    PRIVATE
        INode.cpp
        PortList.cpp
)

target_include_directories(${PROJECT_NAME}.Core
    PUBLIC
        general
        sf1
        sen
)

add_subdirectory(general)
add_subdirectory(sf1)
add_subdirectory(sen)
