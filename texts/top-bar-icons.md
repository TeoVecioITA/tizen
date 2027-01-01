# Show the top bar as words, icons, or both

**Why**: some people find a tab faster by an icon than by a word, above all in a language with long words.

**What it does**
- New setting: "Top bar", in the Appearance list and in Home Studio: "Words only" (default, as now), "Icons only" or "Icons and words".
- In Home Studio the bar itself comes back while that choice is open, so each one is seen as it will be.
- When words and icons together would reach the corners, the tabs stand closer.

**How it works / files**
- `src/ui/navtab.c`, `navtab.h`: the tabs' widths and their drawing. `assets/icons.topbar.json`: the icons.
- `src/core/app.c`: the bar asks `navtab` for its tabs' places.
- `src/screens/settings.c`, `board.c`: the choice, and its stop in Home Studio. `store.c`, `profiles.c`: it is kept for each profile.

**Worth knowing**
- Nothing changes for someone who does not touch the setting.
- It is made for the three tabs of today. With https://github.com/stremio-origin/tizen/pull/53 merged too, `navtab` needs a fourth tab: `NAVTAB_N` to 4, a calendar icon, the word Calendar in the setting's description, and the fourth tab in `tests/topbar`. The fork has them, and the two can be joined on request.
- No network requests.

**Testing**
- `tests/topbar`: the tabs as words, icons and both in every language, right to left too: inside their pills, clear of the corners, no jump going from one choice to another. The tests run on GitHub Actions in the fork, where the branch is also built with `tools/build-tizen-tpk.sh`.
- It was only checked by tests, not on a TV.
- New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
