# Your year: hours, films, genres and faces of a profile

**Why**: people like to look back at what they watched, and the app already knows when something plays.

**What it does**
- New row: Settings > Profiles > "Your year". It opens a card for the profile in use, with the time watched month by month, films, episodes, series finished, genres, "Faces you saw most" and "Where the time went".
- Left and right go to the years before, when there is something in them.
- There is no switch: the count is always kept, on the TV.

**How it works / files**
- `src/core/yearlog.c`: what is kept and the sums, no drawing. `src/screens/yearcard.c`: the card.
- `src/screens/player.c`: adds the time while the picture moves, and a film or an episode when it is marked as watched. Trailers and links don't count.
- `src/core/store.c`: it is kept for each profile (`yearLog`).
- `src/core/app.c`: room for 16 overlays that have been shown, instead of 8.

**Worth knowing**
- It counts only what this app plays on this TV, from the day the function is there. The card says "Counted since {d}".
- The last three years are kept, with at most 400 titles, 400 people and 400 genres for each; the ones with the least time go first.
- Genres and people come from the title's page already in memory. No network requests, and nothing is sent anywhere.
- A film watched twice counts twice.

**Testing**
- `tests/year`: what is counted and what is dropped, and the card in seven languages and right to left, with its words staying inside.
- The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`.
- The part in the player has no test of its own.
- It was only checked by tests, not on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
