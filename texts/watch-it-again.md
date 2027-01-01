# Watch a series again, without losing what was watched

**Why**

Today, to watch a series again one has to unmark it, or the page keeps saying that everything is watched and does not follow along.

**What it does**

- A new button on a series' page, **Watch it again**. It is there once every aired episode of the first season is watched.
- It starts from the first episode. The page's checks and Continue Watching then follow this second time.
- **Stop watching it again** (the same button) brings back the checks and the place of before. After the last aired episode it ends by itself and says so.
- An episode marked by hand meanwhile counts for the second time only. Marking the whole series by hand ends it.
- There is no setting.

**How it works / files**

- `src/core/again.c/.h`: how far the second time has come, kept in the profile's own store (`again`). No drawing and no library in it.
- `src/core/stremio.c/.h`: `lib_ep_watched_map()` now says what was seen this time; the new `lib_ep_known_map()` says what was ever seen. `lib_again_*` start it, stop it and move the series' place.
- `src/screens/detail.c`: the button. The focus stays on its button when the row of buttons changes.
- `src/screens/player.c`: an episode watched to its credits counts for the second time.

**Worth knowing**

- The library keeps every mark: nothing is unmarked in the Stremio account or on Trakt. The place in Continue Watching does change in the account, as with any episode played.
- The second time is known to this TV only, for up to 40 series in each profile.
- Specials are left out. Episodes already seen are never hidden as spoilers during the second time.
- No network requests of its own.

**Testing**

`tests/again` holds starting, marking, stopping and ending, by hand and from the player's side, on the library's own code taken from `stremio.c`. The button and the player have no test. The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`. Checked only by tests: not tried on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
