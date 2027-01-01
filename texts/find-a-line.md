# Find a line: go to a moment of the film by what somebody says

**Why**: people remember a scene by its words, not by its minute. This looks for the words in the subtitles and goes there.

**What it does**
- A new button in the player's controls, "Find a line". The film is held and a keyboard appears, with the answers beside it as you type, each with the moment it is said.
- OK on an answer goes there, a second and a half before the line. Back closes the card and the film goes on.
- Two letters are enough to start. Capitals, accents and punctuation don't matter, a word may be only begun, and a sentence split over two lines counts as one.
- There is no setting for it.

**How it works / files**
- `src/core/findline.c`: the search alone, no player and no drawing.
- `src/screens/findcard.c`: the card, with the app's own on-screen keyboard (`src/ui/osk.c`, not changed).
- `src/screens/player.c`: the block "Find a line" (player mode 12) finds the lines: the subtitle file in use; else what was already read of the subtitles inside the film, and meanwhile a file in the same language.

**Worth knowing**
- When the subtitles are inside the film and no file is found for them, only the part already read can be searched. The card says so.
- It works with the subtitles off too. Subtitles that are pictures can't be searched, unless a file with words exists.
- Network: it may download one subtitle file from the lists the player already has (at most three tries when a file can't be read). It asks for no new list.
- Not on trailers or live channels.
- The keyboard has Latin letters only: words in other alphabets can be searched by the code but not typed on it.
- It adds one button to the row (the row has room for 12). Player modes 8 to 11 are left free: other functions of the fork use them.

**Testing**
- `tests/findline/run.sh` checks what answers to which words, and what the remote does on the card in seven languages and right to left, with the words staying inside it. It can write the card as SVG pictures. The drawing stand-in for that is new: `tests/svg`.
- The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`.
- It was only checked by tests, not on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
