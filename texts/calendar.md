# A Calendar tab, and a countdown to the next episode

**Why**: to know when the next episode of each series comes out, one has to open the series one at a time.

**What it does**
- A new tab, "Calendar", after Library: a month as a grid, up to three posters a day and a count of the others, with the chosen day's list beside it.
- Left and Right move a day, Up and Down a week, the channel keys a month. OK enters the day's list, and OK there opens the title.
- It shows the episodes of the Library's series and of series watched before, with premieres marked, the release of saved films not yet watched, and the next film of a collection whose films were watched.
- A countdown to the next episode: on a series' page ("Coming next"), in the Calendar and in the day's list. A date given only as a day is counted in days, one with its hour to the minute, on the TV's own clock.
- On a series' page, an episode that comes with its hour counts as out only from that hour, not from the start of the day.
- There is no new setting.

**How it works / files**
- `src/core/calendar.c`, `calendar.h`: the dates. `src/core/countdown.c`, `countdown.h`: how long until one.
- `src/screens/cal.c`, `cal.h`: the page.
- `src/core/app.c`, `app.h`, `src/main.c`: the fourth tab. `src/screens/detail.c`: the countdown beside the series' facts.

**Worth knowing**
- The Calendar is jespinolao's work, from their LG fork, adapted here to this app; the commit names them as co-author. The countdown was added on top.
- The top bar gets a fourth tab for everybody.
- It needs an addon with a calendar catalog, such as Cinemeta. The next film of a collection needs a TMDB key.
- Network: episode dates are asked every six hours while the tab is used, and at once for a series just added; film dates are kept on the device. Limits: 300 series, and 80 that no calendar catalog knows (an anime under its own number), each asked of its own addon. It reaches about two months back and a little over a year ahead.

**Testing**
- `tests/calendar`: which series get on the calendar whatever number they were saved under, how long until an episode is out, and the tab by the remote's keys. The places in `app.c` and `detail.c` are not covered by a test. The tests run on GitHub Actions in the fork, where the branch is also built with `tools/build-tizen-tpk.sh`.
- Used on one Samsung TV with Tizen 9.0 as part of a build with the fork's other functions; not tried on this branch alone.
- New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
