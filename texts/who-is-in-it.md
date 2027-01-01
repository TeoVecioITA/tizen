# Who's in it: the people of the film or episode, from the player

**Why**: "where have I seen them before?" comes up in the middle of a film, and today the answer means leaving the player and looking for the title's page.

**What it does**
- A new button in the player's row, "Who's in it", after Speed. It holds the film and opens a strip at the bottom with the people of the title: photo, name and the part they play. Directors and writers come after the cast.
- For an episode it shows the cast of that very episode, guests included. When TMDB has none for it, the cast of the series.
- When the subtitles say who is speaking (as those for the hard of hearing do: "MARIO: ...", "[Mario] ..."), whoever spoke in the last three minutes comes first, marked "Just spoke".
- OK on someone closes the film, keeping its place, and opens the page with what else they were in. Back, Up, Down or Play close the strip, and the film goes on if it was playing.
- There is no setting. The button is not shown for trailers, live channels and links played directly.

**How it works / files**
- `src/screens/castrow.c`: the strip.
- `src/core/speakers.c`: reads the name a subtitle line starts with and matches it with the parts of the cast. No drawing.
- `src/core/credits.c`: new `credits_episode`, the cast and guests of one episode, kept on disk like the other credits.
- `src/screens/player.c`: the block "who's in it" (player mode 11), the button, and the step after closing that opens the person's page.

**Worth knowing**
- The full list needs the viewer's own TMDB key, as the credits on the title's page do. Without it the names are those the addon gives (16 at most), with a photo where one is found, and no parts.
- Network, only once the button is pressed: two requests to TMDB for a title not asked before (up to two more for the series, if the episode has nobody listed), and the photos. OK on someone asks TMDB once more, for their IMDb id. Without the TMDB list, the faces are looked up by name on IMDb, Wikidata and Wikipedia, with the same code the title's page uses.
- At most 40 people. With nobody known it says "Nobody is listed for this title".
- "Just spoke" depends on the subtitles: most ordinary ones do not name who speaks, and then the order is simply TMDB's.
- It adds one button to the row, which the author may prefer somewhere else.

**Testing**
- `tests/castrow/run.sh` checks how a speaker is read and matched, who comes first, what the remote does on the strip, and that its words stay on the screen in seven languages and right to left. It can write the strip as SVG pictures.
- The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`.
- It was only checked by tests, not on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
