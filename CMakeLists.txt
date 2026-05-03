cmake_minimum_required(VERSION 3.16)

project(Advanced-Load-Balancer-Simulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt 6 components
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Charts Concurrent Gui Network)

# Source files organization
set(CORE_SOURCES
    src/Core/LoadBalancer.cpp
    src/Core/SystemMonitor.cpp
)

set(STRATEGY_SOURCES
    src/Strategies/RoundRobinStrategy.cpp
    src/Strategies/WeightedLeastConnectionStrategy.cpp
    src/Strategies/IPHashStrategy.cpp
)

set(NETWORK_SOURCES
    src/Network/VirtualServer.cpp
    src/Network/VirtualServerFactory.cpp
)

set(UI_SOURCES
    src/UI/MainWindow.cpp
    src/UI/NetworkTopologyView.cpp
    src/UI/ServerMetricsChart.cpp
)

set(PROJECT_SOURCES
    src/main.cpp
    ${CORE_SOURCES}
    ${STRATEGY_SOURCES}
    ${NETWORK_SOURCES}
    ${UI_SOURCES}
)

# In Qt 6, qt_add_executable is preferred. 
# We remove MANUAL_FINALIZATION to let Qt handle the entry point automatically.
qt_add_executable(Advanced-Load-Balancer-Simulator
    ${PROJECT_SOURCES}
    resources/resources.qrc
)

# Include directories
target_include_directories(Advanced-Load-Balancer-Simulator PRIVATE src)

# Link libraries
target_link_libraries(Advanced-Load-Balancer-Simulator PRIVATE 
    Qt6::Core
    Qt6::Widgets 
    Qt6::Charts 
    Qt6::Concurrent 
    Qt6::Gui 
    Qt6::Network
)

# On Windows, this ensures we don't open a console window
set_target_properties(Advanced-Load-Balancer-Simulator PROPERTIES
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS Advanced-Load-Balancer-Simulator
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
