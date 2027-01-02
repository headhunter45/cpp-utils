---
id: 24a0fcd2-a60d-4b2a-b5c8-ff1c42f2f2b2
title: Choose default logger destination levels
type: task
status: triage
size: small
created_at: 2027-01-01T23:09:17.492045+00:00
parent: 8504b14b-c014-41a2-9213-e67993b61c89
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
---

# Choose default logger destination levels

The branch `issue-3-default-destination-levels` has one commit that never reached `develop` (55d457f). It only changes the Bazel files, which are gone, so there is no code to rescue. Decide what the default minimum and maximum levels of a destination should be, and document them.
