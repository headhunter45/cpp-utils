---
id: 5c78609f-5706-4f41-941b-c8969536ae2b
title: Add timestamps to the loggers
type: feature
status: planned
size: small
created_at: 2027-01-01T23:09:17.261956+00:00
parent: 8504b14b-c014-41a2-9213-e67993b61c89
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Add timestamps to the loggers

Pull request https://github.com/headhunter45/cpp-utils/pull/5 did the `ConsoleLogger` part.

- [x] `ConsoleLogger` writes the time before each entry, if enabled. It is called `SetTimestampsEnabled` instead of `IncludeTimestamp`.
- [x] `ConsoleLogger::LogTimestamp`.
- [ ] `Logger::LogTimestamp`, and a way to add the time to one message sent through `Logger`.
- [ ] A function that writes a header for the current log session.
- [ ] Optionally write that header when the output stream of a `ConsoleLogger` changes.

## From GitHub issue 2

[Add Timestamp Options to Logger.](https://github.com/headhunter45/cpp-utils/issues/2)

Some ideas.

```
void Logger::LogTimestamp(); // Logs the current datetime.
void ConsoleLogger::LogTimestamp(); // Logs the current datetime.
void Logger::LogMessage(const std::string& message, bool include_timestamp); Logs a message with a timestamp prefix.
void ConsoleLogger::IncludeTimestamp(bool value); // Turns on/off including a timestamp prefix with each logged item.
```
Some kind of convenience function to allow logging a header for the current log session. For use when the output stream is a file. This should work regardless of whether the file is appended to or truncated on open.
It would be nice if ConsoleLogger could automatically log the header when the output stream changes.
