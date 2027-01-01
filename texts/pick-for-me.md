# Pick for me: let Discover propose a title for tonight

**Why**: choosing what to watch can take longer than it should.

**What it does**
- "Pick for me", beside "All catalogs" in Discover, opens a card. It asks for film or series, "Time you have" (or "Length of an episode"), "Genre" and, with more than one profile, "Who it is for".
- "Find one" proposes a title, to open or to change with "Another one".
- It leaves out what the person has started, watched or marked "Not for me", what is not out yet, and titles rated below 6 while there are others. Titles that fill the time come out more often than much shorter ones.
- For two ("Me and {name}", "Me and the main profile") it also leaves out what the other profile has started, watched or marked, and favours what suits both.
- The answers are remembered for each profile. There is no new setting.

**How it works / files**
- `src/core/pickme.c`, `pickme.h`: which titles can come out, and the draw.
- `src/core/twoseen.c`, `twoseen.h`: what the other profile has seen and likes, read from its own file on this device and never changed.
- `src/screens/pickcard.c`, `pickcard.h`: the card. `src/screens/folders.c`: the pill that opens it.

**Worth knowing**
- Built on https://github.com/stremio-origin/tizen/pull/55: only the last commit is new here. It does not need https://github.com/stremio-origin/tizen/pull/59; the two touch the same lines of `src/screens/folders.c`, so the second one merged needs a small hand.
- Network: after "Find one" it reads pages of the installed genre catalogs and of Cinemeta's best rated. When a title does not say how long it is, its page is asked too, 16 titles at most for a search. Nothing is asked until then.
- When nothing answers, it says "Nothing for these choices. Try more time, or another genre."
- Any other profile of the account can be chosen as the second person, whoever it belongs to.

**Testing**
- `tests/pick/run.sh`: what it draws from and what it leaves out, the time, slow and missing answers, the card by the remote's keys in every translated language, and what is read of the other profile. The tests run on GitHub Actions in the fork, where the branch is also built with `tools/build-tizen-tpk.sh`.
- `tests/pick/real.sh`: the same draw over Cinemeta's real catalogs. It downloads them, so it needs the network; it stops without failing when Cinemeta does not answer.
- It was only checked by tests, not on a TV.
- New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
