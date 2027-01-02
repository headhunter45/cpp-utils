---
id: 63a81b94-3814-4275-86fd-f5689668103f
title: Fix printing an empty tuple to wide streams
type: bug
status: planned
size: small
created_at: 2027-01-01T23:09:15.887172+00:00
parent: 27a6a96d-cf9c-439d-bafe-3225d141ee03
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - bug
---

# Fix printing an empty tuple to wide streams

`PrettyPrint` of an empty `std::tuple` to a wide stream prints `[]]`, because of a typo in `pretty_print.h` (`L"[]]"`).

- [ ] Fix the literal and add a wide test for it.
