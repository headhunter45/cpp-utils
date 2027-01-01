---
id: fe892204-21bf-4d1c-8625-83fac55fd381
title: Make WindowsLogger a logging destination
type: bug
status: planned
size: small
created_at: 2027-01-01T23:09:17.032301+00:00
parent: 8504b14b-c014-41a2-9213-e67993b61c89
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - bug
---

# Make WindowsLogger a logging destination

`ConsoleLogger` already extends `Logger::Destination`. Add a test that attaches a `WindowsLogger` to a `Logger`.

## From GitHub issue 1

[WindowsLogger should extend Logger::Destination not Logger.](https://github.com/headhunter45/cpp-utils/issues/1)

WindowsLogger should extend Logger::Destination not Logger. The tests just happen to work, because they don't try to add it as a logging destination to a Logger instance.
