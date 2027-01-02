---
id: 8484df59-74ca-42ea-a837-ded8295a7e2a
title: Print containers by reference
type: bug
status: completed
size: small
created_at: 2027-01-01T23:09:16.345948+00:00
updated_at: 2027-01-02T05:30:55.369049+00:00
parent: 27a6a96d-cf9c-439d-bafe-3225d141ee03
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - bug
---

# Print containers by reference

`PrettyPrint` takes containers, queues, pairs and single items by value. That copies them each time, and does not compile for move-only types such as a `vector<unique_ptr<T>>`. Queues have to be copied to be read, so they stay as they are.
