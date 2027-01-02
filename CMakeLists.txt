cmake_minimum_required(VERSION 3.21)

project(CPPUtils
  VERSION 0.1.0
  DESCRIPTION "Small C++17 helpers: pretty printing, ANSI escapes and logging."
  HOMEPAGE_URL "https://github.com/headhunter45/cpp-utils"
  LANGUAGES CXX)

# Tests and install rules default to ON only when cpp-utils is the main project, so a
# project that embeds it (TinyTest, for example) gets the libraries and nothing else.
option(CPPUTILS_BUILD_TESTS "Build the cpp-utils tests" ${PROJECT_IS_TOP_LEVEL})
option(CPPUTILS_INSTALL "Generate install rules for cpp-utils" ${PROJECT_IS_TOP_LEVEL})

if(PROJECT_IS_TOP_LEVEL)
  set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
  if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
  endif()
endif()

add_subdirectory(src)

if(CPPUTILS_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()

if(CPPUTILS_INSTALL)
  include(GNUInstallDirs)
  include(CMakePackageConfigHelpers)
  set(CPPUTILS_CMAKE_DIR "${CMAKE_INSTALL_LIBDIR}/cmake/CPPUtils")

  install(EXPORT CPPUtilsTargets NAMESPACE CPPUtils:: DESTINATION "${CPPUTILS_CMAKE_DIR}")
  configure_package_config_file(cmake/CPPUtilsConfig.cmake.in CPPUtilsConfig.cmake
    INSTALL_DESTINATION "${CPPUTILS_CMAKE_DIR}")
  write_basic_package_version_file(CPPUtilsConfigVersion.cmake COMPATIBILITY SameMinorVersion)
  install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/CPPUtilsConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/CPPUtilsConfigVersion.cmake"
    DESTINATION "${CPPUTILS_CMAKE_DIR}")
  install(FILES LICENSE DESTINATION "${CMAKE_INSTALL_DOCDIR}")

  if(PROJECT_IS_TOP_LEVEL)
    set(CPACK_PACKAGE_NAME cpp-utils)
    set(CPACK_PACKAGE_VENDOR "Tom Hicks")
    set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
    set(CPACK_PACKAGE_FILE_NAME
      "cpp-utils-${PROJECT_VERSION}-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}")
    if(WIN32)
      set(CPACK_GENERATOR ZIP)
    else()
      set(CPACK_GENERATOR TGZ)
    endif()
    include(CPack)
  endif()
endif()
