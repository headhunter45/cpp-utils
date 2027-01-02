include(GNUInstallDirs)

# Adds the library cpputils_<name> (alias CPPUtils::<name>) built from <name>.cpp/.h.
# The prefix keeps target and archive names from clashing with an embedding project's own.
# Extra arguments are public dependencies, because the headers include each other.
function(cpputils_add_library name)
  set(target cpputils_${name})
  set(header "${PROJECT_SOURCE_DIR}/include/cpputils/${name}.h")
  add_library(${target} ${name}.cpp "${header}")
  add_library(CPPUtils::${name} ALIAS ${target})
  target_compile_features(${target} PUBLIC cxx_std_17)
  target_include_directories(${target} PUBLIC
    "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
  set_target_properties(${target} PROPERTIES
    EXPORT_NAME ${name}
    POSITION_INDEPENDENT_CODE ON)
  target_link_libraries(${target} PUBLIC ${ARGN})
  if(MSVC)
    target_compile_options(${target} PRIVATE /utf-8)
  endif()
  if(CPPUTILS_INSTALL)
    install(TARGETS ${target} EXPORT CPPUtilsTargets
      ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
      LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
      RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
    install(FILES "${header}" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/cpputils)
  endif()
endfunction()

cpputils_add_library(pretty_print)
# For TinyTest versions that include "pretty_print.h" without the folder.
target_include_directories(cpputils_pretty_print PUBLIC
  "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/cpputils>"
  "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/cpputils>")
cpputils_add_library(ansi_escapes CPPUtils::pretty_print)
cpputils_add_library(logger)
cpputils_add_library(console_logger CPPUtils::logger)
if(WIN32)
  cpputils_add_library(windows_logger CPPUtils::logger)
  target_link_libraries(cpputils_windows_logger PUBLIC user32)
endif()
