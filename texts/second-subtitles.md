# Subtitles in two languages at once

**Why**

People who watch together, or who are learning a language, may want two languages on the screen. The player could only show one.

**What it does**

- A second language is shown at the top of the picture, a little smaller and in the same style. The usual subtitles stay at the bottom.
- In the player: Subtitles, new tab "Second language". It lists the file's text tracks and one downloaded subtitle for each language.
- In Settings > Audio and subtitles: new row "Second subtitle language". Default: off.
- The language chosen is kept for the profile and looked for in the next films, the file's own track first.
- It is not added by itself when the usual subtitles are off or already in that language.
- "Off" in the usual list turns both off for that film.

**How it works / files**

- `src/screens/sub2.c`, `sub2.h`: keeps the choice and says which lines show at a moment.
- `src/screens/player.c`: the tab, the automatic choice and the drawing.
- `src/screens/settings.c`: the row. Its key `sub2Lang` is in the lists of `src/core/store.c` and `src/core/profiles.c`, so it follows the profile.
- `assets/i18n/*.sub2.json`: the new texts.

**Worth knowing**

- Only text subtitles. Picture subtitles (PGS, VobSub) are not offered as the second language.
- Four lines at most. Signs that the file places on the picture are not repeated.
- A downloaded second subtitle is one more request to the subtitle address already in the list; no new service.
- The subtitle delay belongs to one file, so it moves the second language only when both come from the same place (both in the file, or both downloaded).
- The player lists 16 tracks of a file at most. If https://github.com/stremio-origin/tizen/pull/36 goes in too, the two `16` in `sub2_tab` and `sub2_auto` should become `EMB_MAX`.

**Testing**

- `tests/sub2`: which lines show and when, the tab's two lists, a download that fails or comes late, the language kept for the next film, and the texts in all six languages.
- It runs on GitHub Actions in the fork, and each branch is also built with `tools/build-tizen-tpk.sh`.
- Only checked by tests.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
