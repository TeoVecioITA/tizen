# Offer another source when a film keeps stopping to load

**Why**: a film keeps stopping although the home connection is fine: the source is the slow part. Today the viewer has to guess that, open the list and pick another one.

**What it does**
- A card in the corner, "The film keeps stopping", shows what the best other source is, with "Change source" and "Stay here". The film goes on beside it.
- It appears after three stops adding up to 6 seconds, one stop of 20 seconds, or 30 seconds in all, counted over the last five minutes. The loading that follows a jump does not count.
- The connection is tried first. If that is what is slow, nothing is offered.
- It never changes source without a yes. Taking the other source goes on from the same moment.
- With no answer the card leaves after 25 seconds. There are at most three offers for a film, and "Stay here" means no more offers for that film.
- New setting: Settings > Playback > "Offer another source", on or off. Default: on.

**How it works / files**
- `src/core/slowsrc.c`: counts the stops and decides. No drawing and no network in it.
- `src/screens/slowcard.c`, `src/ui/btnrow.c`: the card and its row of buttons.
- `src/screens/player.c`: `slow_run()` asks the addons through the list of sources the player already has, and `slow_pick()` chooses with `best_pick()`. The card is the player's mode 10. `seek_playback()` is the one place every jump goes through.
- `src/screens/settings.c`, `src/core/store.c`, `src/core/profiles.c`: the setting, kept for each profile.

**Worth knowing**
- On by default.
- Network: one small request to Cinemeta's manifest to try the connection, then the viewer's own addons are asked for the sources of the title being played. Both happen only when the stops add up.
- It needs an addon that has another source that fits: never the same torrent again, and never a clearly heavier file when the sizes are known.
- Not for trailers, live channels or links played from Search.

**Testing**
- `tests/slowsrc`: when it asks and when it stays quiet, the limit on offers, the sizes, and the card drawn in every translated language, right to left too. The part in the player has no test of its own. The tests run on GitHub Actions in the fork, where the branch is also built with `tools/build-tizen-tpk.sh`.
- It was only checked by tests, not on a TV.
- New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
