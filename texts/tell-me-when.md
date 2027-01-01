# Tell me when a film can be watched

**Why**

A new film is often only a cinema recording for weeks. Instead of looking again and again, the app can look by itself.

**What it does**

- The menu of a film's card (hold OK) has **Tell me when it can be watched**. It is offered for films of this year, last year or still to come that are not watched yet.
- When there is a good source, a message says so and the film appears on Home in the row **Now you can watch them**. The row can be moved and hidden in Arrange rows.
- Once watched, the film leaves the row by itself. **Stop waiting for it** in the same menu takes it away before that.
- Nothing changes until someone asks for a film. There is no setting.

**How it works / files**

- `src/core/watchfor.c/.h`: the list, what a good source is (at least two, 720p or better, from a disc or a stream) and when to ask. Called from `src/core/sync.c`.
- `src/screens/cwmenu.c`: the menu's new option; options are a little lower when the menu has many.
- `src/core/homeslots.c`, `src/screens/board.c`: the row (key `can`, slot kind 7), after Continue Watching. Home's slot arrays have one place more, through one new name, `HSLOTS`.

**Worth knowing**

- Requests to the person's stream addons: one film at a time, each at most every 6 hours, only with the app open, not in use for a while and nothing playing. Nothing is asked when the list is empty.
- It needs at least one addon that gives sources. Up to 30 films, kept on this TV for each profile.
- What is a good source is read from its name, so a badly named one can be missed or taken by mistake. That is why it waits for two.
- The row is only found when the app is open: there is no notice while the TV is used for something else.
- `cwmenu.c`, `homeslots.c` and `board.c` are also changed by the request "Lists of one's own, each a row on Home" and the request "A night in a row: films and episodes one after the other", at the same lines: taking more than one of them needs a small merge by hand.

**Testing**

`tests/watchfor` holds which films are offered, which sources count, how often they are asked for, and that the message comes once. `tests/homeslots` now expects the new row. The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`. Checked only by tests: not tried on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
