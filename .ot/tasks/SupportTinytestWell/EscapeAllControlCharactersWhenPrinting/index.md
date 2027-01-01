---
id: 59280ef1-fb98-4912-937b-c97fbf825012
title: Escape all control characters when printing
type: feature
status: planned
size: small
created_at: 2027-01-01T23:09:16.116439+00:00
parent: 27a6a96d-cf9c-439d-bafe-3225d141ee03
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Escape all control characters when printing

`EscapeForPrinting` only escapes the escape character. Quotes, backslashes, tabs, newlines and other control characters are printed as they are, so two different strings can look the same in a failure message.

It also builds a `std::regex` on every call. A loop over the characters is simpler and much faster.
