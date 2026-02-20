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
find_package(Qt6 COMPONENTS Widgets OpenGL Svg REQUIRED)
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


set(MACOSX_BUNDLE_ICON_FILE Qiew.icns)
set(MACOSX_BUNDLE_BUNDLE_NAME Qiew)
set(MACOSX_BUNDLE_GUI_IDENTIFIER org.qiew.viewer)
set(MACOSX_BUNDLE_LONG_VERSION_STRING "Qiew VRML/Inventor Viewer")
set(MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}")
set(MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}")
set(MACOSX_BUNDLE_COPYRIGHT "Copyright Martin Wojtczyk")

set(APP_ICON_MACOS "${CMAKE_CURRENT_SOURCE_DIR}/Resources/Macintosh/Qiew.icns")
if(EXISTS "${APP_ICON_MACOS}")
	set_source_files_properties(${APP_ICON_MACOS} PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
	list(APPEND SOURCES ${APP_ICON_MACOS})
endif()


set(MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Resources/Macintosh/Qiew-Info.plist")

add_executable(Qiew MACOSX_BUNDLE
	${SOURCES}
	${HEADERS}
	${UI_HEADERS}
)

if(EXISTS "${MACOSX_BUNDLE_INFO_PLIST}")
	set_target_properties(Qiew PROPERTIES MACOSX_BUNDLE_INFO_PLIST "${MACOSX_BUNDLE_INFO_PLIST}")
endif()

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
	Qt6::Svg
)

target_include_directories(Qiew PRIVATE
	${CMAKE_CURRENT_BINARY_DIR}
	${CMAKE_CURRENT_BINARY_DIR}/..
)

# Linux-specific install and desktop integration
if(UNIX AND NOT APPLE)
	# Install the binary
	install(TARGETS Qiew RUNTIME DESTINATION bin)

	# Install the desktop entry
	install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Resources/Linux/Qiew.desktop DESTINATION share/applications)

	# Install the icon if it exists
	if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Resources/Linux/Qiew.png")
		install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/Resources/Linux/Qiew.png DESTINATION share/pixmaps)
	endif()
endif()

# Windows-specific install and resource integration
if(WIN32)
	# Add Windows resource file if it exists
	set(WIN_RC "${CMAKE_CURRENT_SOURCE_DIR}/Resources/Windows/Qiew.rc")
	if(EXISTS "${WIN_RC}")
		target_sources(Qiew PRIVATE ${WIN_RC})
	endif()

	# Set application icon if .ico exists
	set(WIN_ICO "${CMAKE_CURRENT_SOURCE_DIR}/Resources/Windows/Qiew.ico")
	if(EXISTS "${WIN_ICO}")
		# No direct CMake property for .ico, but .rc will reference it
		install(FILES ${WIN_ICO} DESTINATION .)
	endif()

	# Install the executable
	install(TARGETS Qiew RUNTIME DESTINATION bin)
endif()