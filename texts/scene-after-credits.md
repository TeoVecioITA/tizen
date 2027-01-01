# Say when a film has a scene during or after its credits

**Why**: many films hide a last scene in the credits, and people switch off before it. The viewer would have to look it up while the film is ending.

**What it does**
- The film's page shows, among its facts, "A scene after the credits", "A scene during the credits" or "Scenes during and after the credits".
- When the credits begin, a message says "Don't switch off yet" with the same words, for 9 seconds.
- Films only. There is no setting: it works when the viewer has added their own TMDB key, and does nothing without one.

**How it works / files**
- `src/core/stinger.c`: asks TMDB for the film's keywords and reads `aftercreditsstinger` and `duringcreditsstinger`.
- `src/screens/detail.c`: one more fact under the title, `sting_check()`.
- `src/screens/player.c`: the message, `sting_tick()`, at the same point where the player already counts a film as watched.

**Worth knowing**
- Network: two requests to TMDB for a film, with the viewer's own key, then the answer is kept on the device for 14 days.
- Not every film is marked on TMDB. When nothing is said there, nothing is shown, even if the film has such a scene.
- When the file has no credits time of its own, the start of the credits is the player's own estimate, about the last 5 minutes.

**Testing**
- `tests/stinger`: when TMDB is asked and when not, each kind of answer, no network, the answer kept on disk, and the words in every translated language. The line on the page and the message in the player have no test of their own. The tests run on GitHub Actions in the fork, where the branch is also built with `tools/build-tizen-tpk.sh`.
- It was only checked by tests, not on a TV.
- New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
