# Choose the next episode's source while this one is ending

**Why**: going to the next episode shows "Finding the closest source…" while every addon is asked again. The answers could already be there.

**What it does**
- At 80% of an episode the sources of the next one are asked and the closest to the one playing is chosen, by the same rules as today (the same binge group, else the most alike).
- When the next episode is taken, by the button or by itself, that source opens at once.
- If it does not open, the other sources are asked as today, with the one that failed left out.
- If the next episode is taken before the answers are all in, or after the source was changed, nothing changes from today.
- No setting and no new texts.

**How it works / files**
- `src/screens/player.c` only.
- `np_part()` and `np_done()` already asked at 80% to make the next episode's seek pictures. The same answers now also keep the source to play (`NP.ready`).
- `next_auto()` plays it when it is for this episode, chosen from the source now playing, and less than 20 minutes old. Otherwise `nx_ask()` asks as before.
- `ready_failed()`, called at the start of `fail()`, goes back to asking when the source never showed a picture.

**Worth knowing**
- Network: until now the question at 80% was asked only when seek pictures were on, for episodes of 10 minutes or more, and not while a torrent was playing. It is now asked for every episode of a minute or more. If the next episode is not watched, that is one round of requests to the addons more than before.
- After a change of source near the end, it is asked again.
- Only the address is kept ready. The video itself is not loaded ahead.

**Testing**
- `tests/nextready` runs the player's own code for this, taken from `player.c`: asked once and only near the end, started at once, the same binge group, a source that does not open, one that is too old, a source changed meanwhile, torrents that cannot be played. The tests run on GitHub Actions in the fork, where the branch is also built with `tools/build-tizen-tpk.sh`.
- It was only checked by tests, not on a TV.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
