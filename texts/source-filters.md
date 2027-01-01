# Filter the list of sources, and leave out the ones that are wrong

**Why**: the list can hold dozens of lines, and some are another episode, another film, a recording made in a cinema, or not a video at all. Finding a good one takes time, and a wrong one is only discovered once it plays.

**What it does**
- A row over the list of a film or an episode: the viewer's audio language, the quality (any, 4K, 1080p), the largest size (any, 40, 20, 10, 5 GB) and "Clean sources".
- "Clean sources" leaves out other episodes, other titles, cinema recordings, and files that are not videos.
- When something is hidden, a last button says how many, "{n} hidden", and shows them again for that list only.
- New settings in Settings > Playback, the same as the row: "Clean sources" (default: on), "Source quality" (default: any), "Largest source" (default: any), "Only in your audio language" (default: off).
- The best stream and the next episode's source, when chosen by the app, also pass over what is not clean. They do not follow the other filters.

**How it works / files**
- `src/core/srcfilter.c`: reads what a source says of itself (episode, title, year, kind of file).
- `src/core/srcsift.c`: judges one addon's answer together, and keeps the four choices.
- `src/screens/streams.c`: the row, the counts beside the providers, and the keys.
- `src/core/best.c`, `src/screens/player.c`: the automatic choices. `best.c` also gains small functions that read languages and size.
- `src/screens/settings.c`, `src/core/store.c`, `src/core/profiles.c`: the settings, kept for each profile.

**Worth knowing**
- **Credit: the rules that judge a source come from GitHub user slvjtr1's webOS build, through the Windows fork https://github.com/nandanch19101-byte/Stremio-origin-win11, under GPL-3.0.** This is also written at the top of `srcfilter.c`.
- "Clean sources" is on by default, so some lists become shorter without the viewer doing anything.
- It asks nothing of the network. It can only judge what the addon writes.
- Some doubtful ones stay on purpose: a source with no size stated, a release that names a language other than English (its title may be a translated one), an addon that numbers every episode its own way, and cinema recordings when there is almost nothing else.
- The language filter cannot tell dubbing from subtitles when the source only names the language.

**Testing**
- `tests/srcfilters`: what is left out and what stays, for films, episodes, anime numbering and films in parts; each filter; and the row drawn in every translated language, right to left too. The keys in the list and the automatic choices have no test of their own. The tests run on GitHub Actions in the fork, where the branch is also built with `tools/build-tizen-tpk.sh`.
- It was only checked by tests, not on a TV.
- New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
