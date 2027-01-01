# Trailers: muted, in the viewer's language, and full screen from Home

**Why**: the trailer settings were spread out, the quietest volume was 10%, and trailers were hardly ever in the viewer's language. This covers part of https://github.com/stremio-origin/tizen/issues/20.

**What it does**
- New page: Settings > Trailers. It holds the trailer settings there were before, a new first step of the volume, "Muted" (the default stays 70%), and three languages tried in order: "Trailer language" (default: the app's language), "Second choice" (default: English), "Third choice" (default: the original).
- Play/Pause on a trailer playing on Home, Discover or the Library opens that same playback full screen, with a zoom. Back returns to the page and the trailer goes on.
- Back on Home stops the trailer where it is; Back again, or Play, goes on with it.
- Full screen, a "Language" button appears when the title has a trailer in two or more languages.

**How it works / files**
- `src/core/trlang.c`: the choice of languages, and reading the list, the page and the playlist. `src/core/trailer.c`: the lookups. When no dubbed trailer is found in about 14 seconds, or it does not play, the IMDb and YouTube path is used as before.
- Dubbed trailers come from Apple TV's public pages. The app finds the right page through a list, made by `tools/trailer-pages/build.mjs` from Apple's sitemaps and Wikidata.
- `src/core/trzoom.c`: the zoom. `src/screens/btrailer.c`, `src/screens/player.c`: the passage between the page and the player.

**Worth knowing: please decide before merging**
- **Where the list lives.** `AM_LIST` in `src/core/trailer.c` points to the branch `trailer-pages` of the fork. You will probably want it under your own account. The weekly workflow that makes it is not in this branch, because it runs on a schedule and pushes to a branch: https://github.com/TeoVecioITA/tizen/blob/main/.github/workflows/trailer-pages.yml
- **New requests from the TV**: raw.githubusercontent.com for the list, tv.apple.com for the page, Apple's servers for the trailer. In an English app with the default settings Home makes none of them, but opening a trailer in the player does, to look for the other languages.
- **Back on Home** has a new meaning while a trailer plays. That part is `btr_back()` and can be taken out on its own.
- To avoid stretching during the zoom, the picture keeps its full screen size behind Home too: 16:9 trailers are about 12% larger there than in 1.2.0.
- It is a large change. It can be split (languages, full screen, Language button) if that is easier to review.

**Testing**
- `tests/trailerlang`, `tests/trailerfind`, `tests/trailerzoom`.
- The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`.
- Used on one Samsung TV with Tizen 9.0 as part of a build with the fork's other functions; not tried on this branch alone.
- Not tried on other Tizen versions or on the other platforms that share this code.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); only the Italian was read by a native speaker.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
