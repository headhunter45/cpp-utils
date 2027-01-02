# Changelog

## [0.1.1] - Unreleased

### Fixed

- `PrettyPrint` no longer copies containers, pairs and single items, so it can print types that can only be moved. An `operator<<` for your own type has to accept a const object. Queues are still copied.
- `PrettyPrint` can print a tuple that holds a container. Before, that did not compile.
- `PrettyPrint` prints an empty tuple as `[]` on wide streams. Before, it printed `[]]`.

## [0.1.0] - 2027-01-01

### Added

- CMake targets named `CPPUtils::…` for `find_package` and `FetchContent`, with install rules.
- Packages for Linux, macOS and Windows, built and tested by CI, and a release workflow that publishes them.
- Open Tasks for tracking work, and a plan for supporting TinyTest.
- `ConsoleLogger` can start each entry with the UTC time (`SetTimestampsEnabled`) and write a line with just the time (`LogTimestamp`). Thanks to Zbcc0826.

### Changed

- Include the headers with their folder: `#include <cpputils/logger.h>` instead of `"logger.h"`. The short names no longer work, so they cannot clash with your own files.
- The CMake targets are called `cpputils_…` internally, so that names such as `logger` cannot clash with those of your project. Link the `CPPUtils::…` names.
- Embedded in another project, cpp-utils no longer builds its tests or downloads anything.

### Removed

- The copy of TinyTest. The tests now download the real one.
- The Bazel build.
