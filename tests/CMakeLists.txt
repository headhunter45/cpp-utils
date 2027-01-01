# Temporary: a private copy of TinyTest, built only for these tests.
add_library(cpputils_vendored_tinytest STATIC ../src/tinytest.cpp)
target_link_libraries(cpputils_vendored_tinytest PUBLIC CPPUtils::pretty_print)
add_library(TinyTest::tinytest ALIAS cpputils_vendored_tinytest)

function(cpputils_add_test name)
  add_executable(${name}_test ${name}_test.cpp)
  target_link_libraries(${name}_test PRIVATE CPPUtils::${name} TinyTest::tinytest)
  add_test(NAME ${name}_test COMMAND ${name}_test)
endfunction()

cpputils_add_test(ansi_escapes)
cpputils_add_test(console_logger)
cpputils_add_test(logger)
cpputils_add_test(pretty_print)
if(WIN32)
  cpputils_add_test(windows_logger)
endif()
