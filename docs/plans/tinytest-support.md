# Plan for supporting TinyTest

TinyTest uses one part of cpp-utils: `PrettyPrint`, to show expected and actual values when a test fails. Two things follow from that:

- A type that `PrettyPrint` cannot print cannot be the result of a function under test. The test does not even compile.
- If two different values print the same, the failure message is no help.

## What is missing

| Need | Today |
| --- | --- |
| `optional`, `variant`, smart pointers, `nullptr`, paths | Does not compile, or prints an address |
| Scoped enums, and types without `operator<<` | Does not compile, with a long error |
| A way for a type to define how it prints | Only `operator<<` |
| Containers of move-only types | Does not compile, because containers are copied |
| Strings with tabs, newlines and quotes | Printed as they are; only the escape character is escaped |
| Empty tuples on wide streams | Prints `[]]` |

## Order of work

1. Fix the wide tuple, and print by reference. Small, and nothing else depends on them.
2. Escape all control characters. This changes output, so update TinyTest's own tests in the same step.
3. Print `optional`, `variant` and the other standard types.
4. Print anything else as a fallback, and let types define their own printing.
5. Move the headers to `<cpputils/…>`. Names like `logger.h` are too common to put on everyone's include path. Keep the old paths for one release so that TinyTest can follow.

Steps 1 to 4 fit in 1.x releases.

## Rules that keep the two libraries working together

- The cpp-utils libraries never depend on TinyTest. Only the tests do.
- Every target, option and CMake variable starts with `CPPUTILS_` or `cpputils_`, and every C++ name is in `CPPUtils`.
- When both are in one build, there is one copy of `pretty_print`: TinyTest uses the one that is already there.
- Before changing what `PrettyPrint` prints, run TinyTest's tests against the change: `cmake -S ../TinyTest -B build/tinytest -DFETCHCONTENT_SOURCE_DIR_CPPUTILS=$PWD`.

## Why not Abseil or Boost?

Abseil has no public printer for containers and tuples. Boost would cover parts of it with several large libraries. Both are much bigger than the 500 lines they would replace, and every TinyTest user would have to build them. For logging, both are more capable than `Logger`, so a project that needs asynchronous logging or log rotation should use one of them, or spdlog, instead of growing ours.

cpp-utils stays on C++17. Where C++20 is available, `Logger` already uses `std::source_location`.
