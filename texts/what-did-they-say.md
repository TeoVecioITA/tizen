# "What did they say?": ten seconds back, with subtitles for that bit

**Why**: one missed sentence means seeking back, turning the subtitles on, and turning them off again. This does it with one press.

**What it does**
- A new button in the player's controls, "What did they say?", and the lower half of the channel key while a film or an episode plays: the film goes back 10 seconds.
- When the subtitles are off, they come on for that stretch only ("Subtitles for this bit only") and go off again once the film is past the place where it was pressed.
- Pressed again, it goes further back; the subtitles still go off at the first place.
- When the subtitles are already on, they stay as they are.
- There is no setting for it.

**How it works / files**
- `src/core/said.c`: which subtitles to put on and when the stretch is over. No player and no drawing in it.
- `src/screens/player.c`: `said_choose`, `said_go` and `said_run`, the button and the key.
- The language is the one kept for the show, then "Default subtitles", then the app's language, then the language being spoken. A whole track is preferred to one for the hard of hearing, text to pictures, the file's own to a downloaded one. Forced and commentary tracks are never used.
- The film waits up to six seconds for the lines to be there before it plays.

**Worth knowing**
- Not on trailers or live channels (there the channel key changes channel, as before).
- When the film has nothing suitable it still goes back, and says "No subtitles found for this one".
- It makes a request only when the subtitles it picks are a file to download, the same request as choosing them by hand.
- Nothing is kept: the choice is not remembered for the show.
- It adds one button to the row (the row has room for 12).

**Testing**
- `tests/said/run.sh` checks which subtitles are picked and when the stretch ends. The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`.
- It was only checked by tests, not on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
