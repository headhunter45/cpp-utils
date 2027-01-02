---
id: 444e2038-f579-4474-b01e-413316ae207e
title: Print optional, variant and nullptr values
type: feature
status: planned
size: small
created_at: 2027-01-01T23:09:15.404135+00:00
parent: 27a6a96d-cf9c-439d-bafe-3225d141ee03
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Print optional, variant and nullptr values

Testing a function that returns `std::optional` does not compile today unless the type has its own `operator<<`. Print an empty optional as `nullopt` and a full one as its value. Do the same for `std::variant`, `std::monostate`, `std::nullptr_t`, smart pointers and `std::filesystem::path`.
