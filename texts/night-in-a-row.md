# A night in a row: films and episodes one after the other

**Why**

Planning an evening ("first this episode, then that film") means going back to the menus between one title and the next, and never knowing when it will end.

**What it does**

- The menu of a film's or a series' card (hold OK) has **Add to tonight**; so do the buttons in an episode's reviews. Up to eight titles.
- The card **A night in a row** shows them with the hour each starts and when it all ends. OK picks a title up to move it, Right is its bin, **Start now** plays the first.
- A series is added at the episode the person is at. Added again, it adds the next one.
- While a title of the list plays, the next one of the list takes the place of "Next episode" or of the collection's next film, with the same card and countdown at the credits. It also works between a film and an episode.
- A title seen leaves the list. While there are titles in it, Home has the row **Tonight**, which opens the card. The row can be moved and hidden in Arrange rows.
- Nothing changes for who never uses it. There is no setting.

**How it works / files**

- `src/core/tonight.c/.h`: the list, its hours, which title comes after which.
- `src/screens/nightcard.c/.h`: the card. `src/screens/cwmenu.c`, `src/screens/revpanel.c`: the ways in.
- `src/screens/player.c`: `night_on()` says whether another title of the list follows; the credits card, its countdown and the end of the file ask it before the next episode.
- `src/core/homeslots.c`, `src/screens/board.c`, `src/core/app.c`: the row (key `night`, slot kind 8). Home's slot arrays have one place more, through one new name, `HSLOTS`.

**Worth knowing**

- The next title starts by itself even when the automatic next episode is off in Settings: the person asked for it by making the list.
- It starts from the source kept for it, or from the best stream. With the best stream off and no source kept, its list of sources opens instead.
- Lengths come from the title's details, or a usual one (110 and 45 minutes) until they are known, so the hours are an estimate.
- Requests: the details of the titles in the list that the app does not have yet, while the card is open or one of them plays.
- The list stays on this TV, for each profile.
- `cwmenu.c`, `homeslots.c` and `board.c` are also changed by the request "Lists of one's own, each a row on Home" and the request "Tell me when a film can be watched", at the same lines: taking more than one of them needs a small merge by hand.

**Testing**

`tests/tonight` holds the list (order, hours, what follows what, series and their episodes) and the card with the remote, in all languages and right to left. The player's part has no test. `tests/homeslots` now expects the new row. The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`. Checked only by tests: not tried on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
