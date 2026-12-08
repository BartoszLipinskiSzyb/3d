# Almost all CMake files should start with this
# You should always specify a range with the newest
# and oldest tested versions of CMake. This will ensure
# you pick up the best policies.
cmake_minimum_required(VERSION 3.1...3.29)

# This is your project statement. You should always list languages;
# Listing the version is nice here since it sets lots of useful variables
project(
    MyCmake
  VERSION 1.0
  LANGUAGES C)

add_compile_definitions(RELEASE)

# If you set any CMAKE_ variables, that can go here.
# (But usually don't do this, except maybe for C++ standard)

# Find packages go here.

# You should usually split this into folders, but this is a simple example

# This is a "default" library, and will match the *** variable setting.
# Other common choices are STATIC, SHARED, and MODULE
# Including header files here helps IDEs but is not required.
# Output libname matches target name, with the usual extensions on your system
add_library(linked_list lib/linked_list.c lib/linked_list.h)
add_library(ringbuf lib/ringbuf.c lib/ringbuf.h)
add_library(matrix lib/matrix.c lib/matrix.h)

# Your-external "mylib", add GLOBAL if the imported library is located in directories above the current.
add_library( RayLib SHARED IMPORTED )
# You can define two import-locations: one for debug and one for release.
set_target_properties( RayLib PROPERTIES IMPORTED_LOCATION /usr/local/lib/libraylib.so )

# Link each target with other targets or add options, etc.

# Adding something we can run - Output name matches target name
add_executable(3d src/main.c)

# Make sure you link your targets with this command. It can also link libraries and
# even flags, so linking a target that does not exist will not give a configure-time error.
target_link_libraries(3d PRIVATE linked_list ringbuf matrix RayLib m)

if ( UNIX )
set( CMAKE_CXX_FLAGS_DEBUG_INIT "-fstack-protector" )
elseif( WIN32 )
set( CMAKE_CXX_FLAGS_DEBUG_INIT "/GS" )
endif()

add_compile_options(-fsanitize=address -ggdb)
add_link_options(-fsanitize=address)
