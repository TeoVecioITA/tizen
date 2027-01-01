# Hide what you have watched

**Why**

Catalogs of popular titles are soon full of things already seen. This leaves room for the new ones.

**What it does**

- New switch **Hide what you have watched**, in Settings > Playback and in Settings > Appearance. Off by default; each profile has its own.
- On: films and series already watched leave Home's catalogs, Discover's listing and its spotlight.
- Continue Watching, Upcoming, the Library, Search and "More like this" do not change.
- A series is hidden when all its aired episodes are watched, and comes back when a new one is out.

**How it works / files**

- `src/core/hidewatched.c/.h`: what leaves a list, and the small queue that learns which series are seen to the end.
- `src/screens/board.c`: every place that took out the "Not for me" titles now calls `hide_row()`, which does both. A row with nothing left asks for its next page; the focus never rests on a row that became empty.
- `src/core/sync.c` runs the queue (never while something plays); `src/core/app.c` takes a title just watched out of Discover at once.
- `src/screens/settings.c`, `src/core/store.c`, `src/core/profiles.c`: the switch, kept for each profile.
- `src/screens/whos.c`: changing profile makes Home and Discover again when the setting is on for one of them.

**Worth knowing**

- More requests to the metadata addon while it is on: the page of each series the person has begun that shows up in a row, two at a time, up to 96 series, again after 6 hours.
- Up to six pages in a row are asked for when a catalog has nothing new to show; after that the row ends.
- The switch is shown in two places because Appearance can be closed behind Home Studio. You may prefer only one.

**Testing**

`tests/hidewatched` holds the rule: films and series out, channels never, a series whose page comes later, marks changed meanwhile, and that the queue comes to rest with more series than it keeps. The rows themselves have no test. The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`. Checked only by tests: not tried on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
