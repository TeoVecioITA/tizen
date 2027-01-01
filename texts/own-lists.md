# Lists of one's own, each a row on Home

**Why**

The Library is one big pile. This lets people keep small groups of titles ("To watch together", "Christmas") and have each one as a row on Home.

**What it does**

- The menu of a film's or series' card (hold OK) has **Add to a list**. It shows the lists with a check on the ones the title is in; OK puts it in or takes it out.
- **New list** offers five ready names, or a name typed with the remote's letters. A list can be deleted from the same card; it asks twice.
- Each list with titles in it is a row on Home, before the catalogs. It can be moved and hidden in Arrange rows, like any other.
- With more than one profile there is also **Everyone's list**: every profile sees and changes the same one. It can be emptied, not deleted.
- Nothing changes on Home until someone makes a list. There is no setting.

**How it works / files**

- `src/core/lists.c/.h`: the lists, kept in the profile's own store (`myLists`), the shared one in the TV's (`listAll`).
- `src/screens/listcard.c/.h`: the card. `src/screens/cwmenu.c`: the menu's new option; options are a little lower when the menu has many.
- `src/core/homeslots.c`, `src/screens/board.c`: the rows (keys `l:<number>` and `l:all`, slot kind 6). Home's slot arrays are larger, through one new name, `HSLOTS`.
- `src/core/app.c`: room for 16 overlays instead of 8.

**Worth knowing**

- Up to 8 lists of 100 titles for each profile; past 100 the oldest title goes out.
- The lists stay on this TV: they are not in the Stremio account and do not follow a profile to another device.
- No network requests of its own: what a card needs (name, poster) is saved with the title.
- `cwmenu.c`, `homeslots.c` and `board.c` are also changed by the request "Tell me when a film can be watched" and the request "A night in a row: films and episodes one after the other", at the same lines: taking more than one of them needs a small merge by hand.

**Testing**

`tests/lists` holds the lists themselves, their rows on Home and the card with the remote, in all languages and right to left. `tests/homeslots` now links the lists too. The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`. Checked only by tests: not tried on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
