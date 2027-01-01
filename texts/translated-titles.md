# Choose whether titles and posters are translated

**Why**: with a TMDB key, titles and posters were always translated. Some people want the descriptions in their language but the original names and artwork.

**What it does**
- Two new switches in Settings > Language: "Translated titles" and "Translated posters". Both are on by default, which is how it worked before.
- Switched off, the names or the posters stay as the addons give them. Descriptions and genres are always translated.
- They are shown only with a TMDB key and when the app is not in English.
- After a change of language, the focus stays on the language chosen, even though these rows come and go above it.

**How it works / files**
- `src/core/tmdb.c`, `tmdb.h`: what is taken from TMDB's answer, by the two switches. `src/core/coll.c`: the same for collections.
- `src/screens/settings.c`: the two rows, and where the focus goes.
- `src/core/store.c`, `src/core/profiles.c`: the two settings are kept for each profile.

**Worth knowing**
- Changing a switch makes no new request to TMDB: the answers already kept are used.

**Testing**
- `tests/tmdbchoice`: what each switch leaves as it was.
- The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`.
- It was only checked by tests, not on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
