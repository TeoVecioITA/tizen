# Line by line: hear the line just said again, or go to the next

Built on https://github.com/stremio-origin/tizen/pull/54: only the last commit is new here.

**Why**: a missed line means jumping back a fixed number of seconds and waiting for it. This goes back exactly to where the line starts.

**What it does**
- A new button in the player's controls, "Line by line", and the upper half of the channel key while a film or an episode plays. A card at the top shows the line being said; the film plays on.
- Left starts the line just said again. Pressed again, it goes to the ones before. Right goes to the next one.
- OK pauses and plays. Back closes the card. Any other key closes it and does what it always does.
- There is no setting for it.

**How it works / files**
- `src/core/linestep.c`: the lines in order and where a press goes. Noises in brackets and lines without words are left out, and two lines that appear together count as one stop.
- `src/screens/linecard.c`: the card.
- `src/screens/player.c`: the block "Line by line" (player mode 13). It reads the lines as "Find a line" does, and follows the subtitle delay set by the viewer.

**Worth knowing**
- With subtitles inside the film, only the part already read can be stepped through; it is looked at again every few seconds.
- It works with the subtitles off, when the film has some or a file for it is in the lists. Subtitles that are pictures can't be used.
- Network: at most one subtitle file is downloaded, as for "Find a line".
- Several quick presses make one jump, a quarter of a second after the last.
- Not on trailers or live channels (there the channel key changes channel, as before). At the credits the card gives way to the usual one.
- It adds one button to the row. With "Find a line" the fullest row has 11, and there is room for 12.

**Testing**
- `tests/linestep/run.sh` checks which lines it stops at, where each press goes, and that the card's words stay inside it in seven languages and right to left. It can write the card as SVG pictures.
- The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`.
- It was only checked by tests, not on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
