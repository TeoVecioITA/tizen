# Samsung: pause and jumps do what the screen says

**Why**

A Samsung TV's player can finish an earlier jump after a newer one was asked for, ignore a pause sent during a jump, or refuse a jump or a resume. The film and the screen then disagreed: paused on the screen but playing, or a clock that went back to the old place.

**What it does**

- Several jumps in a row end at the last one, and the clock does not go back on the way.
- A pause pressed during a jump holds the film once it lands.
- A pause that was ignored, and a jump or a resume that was refused, are asked again. A jump is asked up to 12 more times, one every 0.3 seconds; then the film stays where it is.
- Opening a film while the address of the one before is still being looked up never starts the old one.
- In a stream that must be reopened at each jump (one converted on the TV), five quick jumps reopen it once, 0.4 seconds after the last.
- No setting and no new text.

**How it works / files**

- Only `src/platform/tizen/video_tizen.c`.
- Each jump has a number (`queue_seek`, `seekPending`, `seekId`): an answer or a position that belongs to an older jump is ignored.
- `play_fix` compares the player's own state with what was asked last, and asks again at most every 0.6 seconds.
- The address lookup is checked and handed over under one lock (`rsMu`).

**Worth knowing**

- No network requests of its own.
- It concerns only the Tizen video code; other platforms are not touched.
- Credit: after the fixes by GitHub user Raul8900 in their fork. Asking a refused jump again was added later.

**Testing**

- `tests/tizenplayer`: this file as it is, over a stand-in player that takes time to jump, ignores pauses during a jump and refuses some commands. Eight cases: pause, pause then play, a refused resume, a late answer, a refused jump, quick jumps, a late address lookup, and tracks that cannot be read.
- It runs on GitHub Actions in the fork, and each branch is also built with `tools/build-tizen-tpk.sh`.
- Only checked by tests.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
