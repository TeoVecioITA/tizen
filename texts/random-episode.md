# Random episode on a series' page

**Why**

For series one puts on without a plan (a sitcom seen many times): the app picks the episode.

**What it does**

- A series' page has one more button, **Random episode**, when at least two regular episodes have aired.
- It opens a card with one aired episode drawn by lot. **Play** starts it, **Another one** draws again.
- A switch on the card, **Only episodes already watched**, keeps the draw to those. Off by default, remembered for each profile.
- An episode not watched yet keeps its picture and plot hidden, following the spoilers setting.
- Specials (season 0) and episodes not aired yet are left out.

**How it works / files**

- `src/screens/epcard.c/.h`: the draw and the card. `src/ui/btnrow.c/.h`: a small row of pill buttons for cards.
- `src/screens/detail.c`: the button, and the list handed to the card. The seasons are now built before the buttons, because the button needs the number of episodes.
- `src/screens/player.c/.h`: `player_drawn()` tells the player that the episode was drawn by lot. It is marked alone, and the series' place does not move until the player closes.
- `src/core/app.c`: room for 16 overlays instead of 8 (one more card, and the last one opened could be left out of the closing animation).
- A new icon in `assets/icons.randomep.json`.

**Worth knowing**

- No network requests of its own.
- If the drawn episode is the one the series was already at, it counts as usual.
- Episodes that follow by themselves after a drawn one are also marked one by one, and the place still stays.

**Testing**

`tests/randomep` holds the draw (every episode comes out, never the same twice in a row, only watched ones when asked) and the card with the remote, in all languages and right to left. The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`. Checked only by tests: not tried on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
