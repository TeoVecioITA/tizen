# Mark the filler episodes of an anime, and skip them if asked

**Why**: long anime have many episodes that are not part of the story. Today the viewer has to look them up on another site while watching.

**What it does**
- On a series' page, an episode that is not part of the story carries a "Filler" mark on its picture.
- New setting: Settings > Playback > "Skip filler episodes", on or off. Default: off.
- When it is on, the next episode (the button, the card at the credits, the automatic one) is the next one of the story, and a short message says how many were skipped.
- When only filler is left, the next episode is the usual one.

**How it works / files**
- `src/core/filler.c`: reads the list and answers "is this episode filler" and "which is the next one of the story".
- `src/screens/detail.c`: the mark on the episode.
- `src/screens/player.c`: what comes next. It is worked out again if the list arrives after the episode has started.
- `src/screens/settings.c`, `src/core/store.c`, `src/core/profiles.c`: the setting, kept for each profile.

**Worth knowing**
- **The list is published by the fork, not by this repository.** The address is in `src/core/filler.c` (`FILLER_LIST`): one file on the branch `filler` of TeoVecioITA/tizen. If the fork stopped publishing it, the marks would stop being updated.
- To depend on nothing outside, take `tools/filler/build.mjs` and the weekly workflow `filler.yml` from the fork's `main` branch and change that one address. They are not in this branch.
- Credits: what is filler comes from AniFillerPedia (https://anifillerpedia.wiki), licence CC BY-NC-SA 4.0. The numbers are matched through Fribb/anime-lists. The file that is made carries the same licence.
- That licence asks for non-commercial use and sharing alike, which is different from this project's GPL-3.0. The list is read while the app runs and is not in the package. Whether that is fine for this project is a decision for its owner.
- Network: one request for that file, at most once a day, when a series' page or an episode opens (tried again after 10 minutes if it did not come). It says nothing about what is being watched.
- An episode is recognised by its Kitsu, MyAnimeList or AniList number, or by its place under an IMDb title. When the numbering does not add up, or the list is missing, nothing is marked.

**Testing**
- `tests/filler`: the episodes recognised by each kind of number, the next one of the story, a broken list, and the words in every translated language. When the network allows it, it also checks one known series in the published list. The mark on the page and the part in the player have no test of their own. The tests run on GitHub Actions in the fork, where the branch is also built with `tools/build-tizen-tpk.sh`.
- It was only checked by tests, not on a TV.
- New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
