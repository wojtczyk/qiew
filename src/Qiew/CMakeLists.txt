################################################################################
# CMakeLists.txt
#
# Created on: Jan 25, 2011
# Copyright Martin Wojtczyk <martin.wojtczyk@gmail.com>
################################################################################

# Modern CMake for Qt6, SoQt, and Coin3D

cmake_minimum_required(VERSION 3.16)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 COMPONENTS Widgets OpenGL REQUIRED)
find_package(Coin3D REQUIRED)
find_package(SoQt REQUIRED)

set(SOURCES
	Application.cpp
	main.cpp
	MainWindowCtrl.cpp
)

set(HEADERS
	Application.h
	main.h
	MainWindowCtrl.h
)

set(UIS
	MainWindow.ui
)

qt6_wrap_ui(UI_HEADERS ${UIS})

add_executable(Qiew
	${SOURCES}
	${HEADERS}
	${UI_HEADERS}
)

# Use variables if imported targets are not available
if(TARGET SoQt::SoQt)
	target_link_libraries(Qiew PRIVATE SoQt::SoQt)
else()
	target_link_libraries(Qiew PRIVATE ${SOQT_LIBRARIES})
	target_include_directories(Qiew PRIVATE ${SOQT_INCLUDE_DIRS})
endif()

if(COIN3D_LIBRARIES)
	target_link_libraries(Qiew PRIVATE ${COIN3D_LIBRARIES})
endif()
if(COIN3D_INCLUDE_DIRS)
	target_include_directories(Qiew PRIVATE ${COIN3D_INCLUDE_DIRS})
endif()

target_link_libraries(Qiew PRIVATE
	Qt6::Widgets
	Qt6::OpenGL
)

target_include_directories(Qiew PRIVATE
	${CMAKE_CURRENT_BINARY_DIR}
	${CMAKE_CURRENT_BINARY_DIR}/..
)