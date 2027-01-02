# cpp-utils

Small C++17 utility libraries, each with a header in `include/cpputils`, a source file in `src` and tests in `tests`. Plans are in `docs/plans/tinytest-support.md`.

- The libraries never depend on TinyTest; only the tests do. TinyTest depends on `pretty_print`.
- `CPPUTILS_TINYTEST_TAG` in `tests/CMakeLists.txt` names the TinyTest release tag or commit. To try local changes to both: `cmake -S . -B build -DFETCHCONTENT_SOURCE_DIR_TINYTEST=../TinyTest`.
- Add a library with `cpputils_add_library` in `src/CMakeLists.txt`.
- The tests of `WindowsLogger` replace the message box, so they can run without a screen.

## Workflow

- Branch from `develop` as `feat/…`, `fix/…` or `tasks/…`, and open pull requests into `develop`. `main` only moves when a release is made.
- Tasks are in `.ot/tasks`; use `./oat`. See the skills in `.agents/skills`.
- Every change that users notice gets a line in `CHANGELOG.md`.
- CI skips builds that already passed with the same files and options. See `docs/releasing.md`.
