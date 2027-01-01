# TinyTest itself depends on cpp-utils. That is not a cycle: only these tests use TinyTest,
# and TinyTest reuses the CPPUtils::pretty_print target defined by this build.
set(CPPUTILS_TINYTEST_TAG bf0094e806ab7af66fe01d69b8fcd19d549b3d35)
if(NOT TARGET TinyTest::tinytest)
  include(FetchContent)
  FetchContent_Declare(tinytest
    GIT_REPOSITORY https://github.com/headhunter45/TinyTest.git
    GIT_TAG ${CPPUTILS_TINYTEST_TAG})
  FetchContent_MakeAvailable(tinytest)
endif()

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
