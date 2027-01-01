# Kids profiles: only titles for children, and a code to leave

The original repository already has an open request on the same subject by itsjustdeepred: https://github.com/stremio-origin/tizen/pull/16. This branch starts from that work: the genres, the filter, the check at Play, the row in the editor and the texts are theirs.

What is different here, so that you can pick either: main's code is asked for every way out (another profile, a new one, any editor), not only for turning Kids off; the official rating decides the age, with the Parents Guide only when there is none or when it says severe; Search, a person's page and a collection's page ask for a title's genres when they are missing; rows and Discover go on to the next page when the filter empties one.

**Why**: a profile already had a mark for children, but nothing used it.

**What it does**
- Who's watching > Manage profiles > a profile > "Kids profile". Default: off. The main profile can never be one.
- Home, Discover, Search, similar titles and For you keep only titles whose genres say they are for children (Animation, Family, Kids) and none that say otherwise, such as Horror, Thriller, Crime or War. A title with no known genre is left out.
- Above 12 years the film stops with "Not for a Kids profile: {age}+".
- Links typed on the TV or sent from the phone are refused.

**How it works / files**
- `src/core/kids.c`: the genres and the age, no drawing. `src/core/taste.c`: the one filter the rows already passed through.
- `src/screens/player.c`: the check at Play. `src/screens/whos.c`: the row in the editor, and whose code is asked.
- `src/screens/board.c`, `src/screens/search.c`, `src/core/similar.c`, `src/core/app.c`: the lists, and the pages of the person before dropped after a change of profile.

**Worth knowing**
- It needs a lock on the main profile. Without one nothing stops a child from leaving, and the app suggests setting one.
- A title whose age is unknown plays.
- Rows from Trakt stay empty, because they carry no genres. Live TV, Continue Watching and the Library are not filtered.
- Search shows no collections and no people on a Kids profile, for the same reason.
- A phone paired with the TV can still change the profile.
- Network: some titles in Search and on a person's or a collection's page need one more request for their details, to the addons already in use; the rating and the Parents Guide are asked for at Play.

**Testing**
- `tests/kids`: the genres, the ages, and the ways out of a Kids profile with the code each one asks.
- The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`.
- It was only checked by tests, not on a TV.

The texts are in the app's 27 languages, except the one that suggests a lock: Italian, German, Spanish, French and Portuguese (PT, BR). No native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
