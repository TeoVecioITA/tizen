# Home: a row of the episodes out while you were away

**Why**: after some days away, the new episodes have to be looked for series by series.

**What it does**
- A new row on Home, "New while you were away", right under Continue Watching: the Library's series with episodes out since the last visit and not watched yet, the newest first.
- Each card says how many episodes there are, or when the one came out.
- A visit ends after the app has been left for four hours. The row always reaches back at least three days and never more than 60.
- It can be moved or hidden in Home Studio like the other rows. "Dismiss" in a card's menu takes that series out until its next episode.
- With nothing to show there is no row. There is no new setting.

**How it works / files**
- `src/core/newsince.c`, `newsince.h`: the visits, and the episodes that count.
- `src/core/homeslots.c`, `src/screens/board.c`: the row and its place. `src/screens/cwmenu.c`: "Dismiss". `src/ui/widgets.c`: the words on the card ("Yesterday", "{n} days ago").
- `src/core/notify.c`, `sync.c`: which series are followed, and the step that keeps the row up to date.
- `src/core/store.c`: when the last visit was and what was dismissed, kept for each profile on the device.

**Worth knowing**
- Built on https://github.com/stremio-origin/tizen/pull/53: only the last commit is new here.
- It is on by default, so viewers will meet it without touching a setting.
- It needs an addon that gives episode dates. For an anime under its own number the dates come from the Calendar's data.
- Network: no requests of its own, but a moment after the start it lets the Calendar bring its dates up to date in the background, once a visit and for a minute at most, even if the Calendar is never opened.

**Testing**
- `tests/newsince`: visits and gaps, the episodes that count, the two sources of dates, a card dismissed. `tests/homeslots` is changed for the new row's place. The tests run on GitHub Actions in the fork, where the branch is also built with `tools/build-tizen-tpk.sh`.
- It was only checked by tests, not on a TV.
- New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
