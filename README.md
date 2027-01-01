# cpp-utils

[![CI](https://github.com/headhunter45/cpp-utils/actions/workflows/ci.yml/badge.svg?branch=develop)](https://github.com/headhunter45/cpp-utils/actions/workflows/ci.yml)

Small C++17 utility libraries. Link only the ones you need.

| Target | Header | What it does |
| --- | --- | --- |
| `CPPUtils::pretty_print` | `pretty_print.h` | Prints strings, containers, tuples, pairs and queues readably |
| `CPPUtils::ansi_escapes` | `ansi_escapes.h` | Terminal colors: 8-bit and true color |
| `CPPUtils::logger` | `logger.h` | A logger with levels and any number of destinations |
| `CPPUtils::console_logger` | `console_logger.h` | Destination that writes to a stream |
| `CPPUtils::windows_logger` | `windows_logger.h` | Shows messages in a message box. Windows only |

```cpp
#include <console_logger.h>
#include <logger.h>
#include <pretty_print.h>

#include <iostream>
#include <memory>
#include <tuple>
#include <vector>

int main() {
  std::vector<std::tuple<int, std::string>> people = {{1, "Ada"}, {2, "Grace"}};
  CPPUtils::PrettyPrint(std::cout, people) << std::endl;  // [ [ 1, "Ada" ], [ 2, "Grace" ] ]

  auto logger = CPPUtils::Logger::GetUnique();
  logger->AddDestination(std::make_shared<CPPUtils::ConsoleLogger>());
  logger->LogWarning("Disk almost full");
}
```

## Use it in your project

With CMake 3.21 or later:

```cmake
include(FetchContent)
FetchContent_Declare(CPPUtils
  GIT_REPOSITORY https://github.com/headhunter45/cpp-utils.git
  GIT_TAG develop) # Better: the tag or commit you tested with.
FetchContent_MakeAvailable(CPPUtils)
target_link_libraries(my_app PRIVATE CPPUtils::console_logger CPPUtils::pretty_print)
```

An installed or downloaded package works with `find_package(CPPUtils REQUIRED)` and the same targets.

### Together with TinyTest

[TinyTest](https://github.com/headhunter45/TinyTest) uses `pretty_print`. Add cpp-utils before TinyTest, and TinyTest uses your copy.

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

The tests download TinyTest. Set `CPPUTILS_BUILD_TESTS` to `OFF` to build without them, and `CPPUTILS_INSTALL` to `OFF` to leave out the install and package targets. Both are off when cpp-utils is embedded in another project.

## Documentation

- [Plan for supporting TinyTest](docs/plans/tinytest-support.md)
- [Releasing](docs/releasing.md)
- [Changelog](CHANGELOG.md)
- API reference: run `doxygen`, then open `build/docs/html/index.html`

## Tasks

Work is tracked with [Open Tasks](https://github.com/headhunter45/opentasks) in `.ot/tasks`. List it with `./oat task list` (`oat.bat` on Windows), and read one task with `./oat task show <id>`.

## License

MIT. See [LICENSE](LICENSE).
