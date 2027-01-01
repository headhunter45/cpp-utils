---
id: 0b146c82-cc53-4a05-a431-01e010dc6e20
title: Print enums and types without operator<<
type: feature
status: planned
size: small
created_at: 2027-01-01T23:09:15.654505+00:00
parent: 27a6a96d-cf9c-439d-bafe-3225d141ee03
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Print enums and types without operator<<

Any other type falls through to `os << item`, and a missing `operator<<` produces pages of template errors.

- [ ] Scoped enums print as their number.
- [ ] Types without `operator<<` print as `<N-byte object>`, as GoogleTest does.
- [ ] A type can provide its own `PrettyPrint` overload, found by argument-dependent lookup.
