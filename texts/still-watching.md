# Ask "Are you still watching?" when nobody touches the remote

**Why**: with "Auto-play next episode" on, someone who falls asleep finds the series many episodes further on, and has to search for the one they really saw last.

**What it does**
- After a number of episodes finished with no key pressed, the player shows a card, "Are you still watching?", with "Continue" and "Stop here", instead of starting the next episode. The film is held behind it.
- A command from the phone counts as a key.
- With no answer for ten minutes the player closes, and the next episode stays first in Continue Watching.
- New setting: Settings > Playback > "Ask if you are still watching": "Never", or after 2, 3, 4 or 6 episodes. Default: "After 3 episodes". The row sits under "Auto-play next episode" and shows only while that is on.

**How it works / files**
- `src/screens/still.c`, `still.h`: the count, the card, its keys and pointer.
- `src/screens/player.c`: `still_hold()` is asked at the two places where the next episode starts by itself (the countdown over, the episode at its end). The card is the player's mode 8.
- `src/screens/settings.c`: the row. `src/core/store.c`, `src/core/profiles.c`: the choice is kept for each profile.

**Worth knowing**
- It is on by default, so viewers will meet it without touching a setting. The default is one line in `still.h` (`STILL_DEF`).
- Only episodes that start by themselves count. Choosing "Next episode" by hand never brings the question.
- No network requests.

**Testing**
- `tests/still`: when it asks, what each key does, and the card drawn in every translated language, right to left too. The places in the player are not covered by a test. The tests run on GitHub Actions in the fork, where the branch is also built with `tools/build-tizen-tpk.sh`.
- It was only checked by tests, not on a TV.
- New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
