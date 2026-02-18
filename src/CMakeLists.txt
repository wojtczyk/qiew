################################################################################
# CMakeLists.txt
#
# Created on: Jan 24, 2010
# Copyright Martin Wojtczyk <martin.wojtczyk@gmail.com>
################################################################################
project(src)


# Generate config.h from config.h.in
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/config.h.in ${CMAKE_CURRENT_BINARY_DIR}/config.h)

# Add Qiew application subdirectory
add_subdirectory(Qiew)

