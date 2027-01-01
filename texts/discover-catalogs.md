# Choose catalogs, types and genres in Discover from a page

**Why**: with many addons installed, the choices in Discover are one long line to scroll through with the remote.

**What it does**
- Each of Discover's three choices (type, catalog, genre) opens a full page, with its options in columns.
- For the catalogs, the addons are listed at the side, "All addons" first: picking one shows its own catalogs only.
- The channel keys go to the next or previous catalog without opening the page.
- Up to 256 catalogs can be chosen from. The last choice is kept for each profile.
- Back closes the page and leaves things as they were. There is no new setting.

**How it works / files**
- `src/ui/picklist.c`, `picklist.h`: the page's places and keys, with groups at the side.
- `src/screens/catpick.c`, `catpick.h`: the page for Discover, its drawing and its pointer.
- `src/screens/board.c`: Discover's pills open it instead of the earlier list, and the channel keys.
- `tests/svg`: a small stand-in for the drawing calls, so that a test can draw a page as SVG.

**Worth knowing**
- It replaces the list that opened under each choice; there is no setting to go back to it.
- No network requests of its own: a catalog is asked for only when it is chosen, as before.

**Testing**
- `tests/catpick`: every choice can be reached by the remote's keys whatever the list's shape, the highlight is always whole on the screen, a group shows its own choices only, OK picks the one highlighted and Back none. The tests run on GitHub Actions in the fork, where the branch is also built with `tools/build-tizen-tpk.sh`.
- Used on one Samsung TV with Tizen 9.0 as part of a build with the fork's other functions; not tried on this branch alone.
- New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
