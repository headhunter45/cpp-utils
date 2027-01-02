---
id: 5f701288-720d-4178-8aa0-a63dd3ea6708
title: Move the headers under cpputils/
type: feature
status: planned
size: medium
created_at: 2027-01-01T23:09:16.575299+00:00
parent: 27a6a96d-cf9c-439d-bafe-3225d141ee03
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Move the headers under cpputils/

The headers are included as `"pretty_print.h"` and `"logger.h"`, which are likely to clash with a user's own files. Include them as `<cpputils/pretty_print.h>` instead. The installed package already puts them in `include/cpputils`.

TinyTest includes `"pretty_print.h"`, so it has to change in step: keep the old path working for one release.
