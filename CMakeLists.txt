cmake_minimum_required(VERSION 3.5)

# Set extension name here
set(TARGET_NAME gitql)

# DuckDB's extension distribution supports vcpkg. As such, dependencies can be added in ./vcpkg.json and then
# used in cmake with find_package. Feel free to remove or replace with other dependencies.
# Note that it should also be removed from vcpkg.json to prevent needlessly installing it..
find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBGIT2 REQUIRED libgit2)

set(EXTENSION_NAME ${TARGET_NAME}_extension)
set(LOADABLE_EXTENSION_NAME ${TARGET_NAME}_loadable_extension)

project(${TARGET_NAME})
include_directories(src/include)

set(EXTENSION_SOURCES src/gitql_extension.cpp)

build_static_extension(${TARGET_NAME} ${EXTENSION_SOURCES})
build_loadable_extension(${TARGET_NAME} " " ${EXTENSION_SOURCES})

# Link dependencies in both the static library as the loadable extension
target_link_libraries(${EXTENSION_NAME} ${LIBGIT2_LIBRARIES})
target_link_libraries(${LOADABLE_EXTENSION_NAME} ${LIBGIT2_LIBRARIES})
target_include_directories(${EXTENSION_NAME} PUBLIC ${LIBGIT2_INCLUDE_DIRS})
target_include_directories(${LOADABLE_EXTENSION_NAME} PUBLIC ${LIBGIT2_INCLUDE_DIRS})

install(
  TARGETS ${EXTENSION_NAME}
  EXPORT "${DUCKDB_EXPORT_SET}"
  LIBRARY DESTINATION "${INSTALL_LIB_DIR}"
  ARCHIVE DESTINATION "${INSTALL_LIB_DIR}")
