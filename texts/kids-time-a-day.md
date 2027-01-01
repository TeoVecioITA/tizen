# Kids profiles: a time of films and series a day

Built on https://github.com/stremio-origin/tizen/pull/48: only the last commit is new here.

**Why**: a parent can say how long a child may watch in a day, without having to stand by the TV.

**What it does**
- Who's watching > Manage profiles > a Kids profile > "Time a day": 30, 45, 60, 90, 120 or 180 minutes. Default: "No limit".
- Five minutes before the end a message says how many minutes are left. Then the film closes and a card says "That’s all for today".
- The card can give half an hour more, with the main profile's code. Changing the time asks for that code too.

**How it works / files**
- `src/core/kidstime.c`: the count, no drawing. `src/screens/limitcard.c`: the card, with its row of buttons in `src/ui/btnrow.c`.
- `src/screens/player.c`: counts only while the picture moves; pauses, menus and trailers don't count.
- `src/screens/whos.c`: the row in the editor.
- `src/core/app.c`: room for 16 overlays that have been shown, instead of 8.

**Worth knowing**
- It needs a lock on the main profile. Without one anyone can change the time, and the app says so; the card then gives no more time and says why.
- The count starts again at midnight, by the TV's clock. It is kept on this TV only: another TV has its own.
- Links and files sent from a phone are not counted (a Kids profile refuses links anyway).
- No network requests.

**Testing**
- `tests/kidstime`: the count, the next day, the half hour more, and what the remote does on the card, in seven languages and right to left, with its words staying inside.
- The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`.
- The part in the player and the row in the editor have no test of their own.
- It was only checked by tests, not on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
