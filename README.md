# cpp-utils

## ConsoleLogger timestamps

Timestamps are off by default. Call `SetTimestampsEnabled(true)` on a
`CPPUtils::ConsoleLogger` to prefix each message and both forms of exception
entry with the current UTC time in `[YYYY-MM-DDTHH:MM:SSZ]` format. For example,
`[Info] ready` becomes `[2026-01-02T03:04:05Z] [Info] ready`.
Call `SetTimestampsEnabled(false)` to restore the original output.

`SetOutputStream` keeps the setting and writes nothing. The caller owns the
stream and must keep it alive while the destination uses it. To mark a session,
call `LogTimestamp()` after switching streams. Each call writes just the
timestamp and a newline, whether entry timestamps are enabled or disabled.

```cpp
#include <sstream>
#include "console_logger.h"

void example() {
  std::ostringstream first, second;
  CPPUtils::ConsoleLogger console;
  console.SetOutputStream(first);
  console.SetTimestampsEnabled(true);
  console.LogMessage(CPPUtils::Logger::Info, "ready");

  console.SetOutputStream(second);
  console.LogTimestamp();
  console.LogMessage(CPPUtils::Logger::Info, "resumed");
}
```

If the clock or UTC conversion fails, the timestamp reads `[timestamp unavailable]`.
This covers part of issue #2. Only `ConsoleLogger` provides these options.
`Logger` still applies each destination's type filters before dispatch.
There is no global timestamp setting or automatic session header.
