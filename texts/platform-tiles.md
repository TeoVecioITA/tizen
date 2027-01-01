# Show the streaming services' logos on their folders

**Why**: on the wall of folders a service is found faster by its logo than by reading its name.

**What it does**
- A service's folder in Discover carries its logo.
- New setting: "Platforms in Discover", in the Appearance list and in Home Studio: "Logo in the corner" (default), "Animated logo" (it opens over the tile once, each time the highlight arrives) or "Picture only".
- A service without a logo in the app shows the letters of its name.

**How it works / files**
- `assets/icons.plats.json`: the logos, as outlines. `src/ui/platlogo.c`, `platlogo.h`: which one goes with which service, its colours, and how it is drawn.
- `src/core/folders.c`, `src/screens/folders.c`: the logo on the tile.
- `src/screens/settings.c`, `board.c`: the choice, and its stop in Home Studio with a sample. `store.c`, `profiles.c`: it is kept for each profile.
- `third_party/licenses/README.txt`: where the outlines come from.

**Worth knowing**
- Built on https://github.com/stremio-origin/tizen/pull/55: only the last commit is new here.
- **The services' names and logos belong to their owners.** They are trademarks, and some may also be protected by copyright. Here they are shown only to tell one folder from another. There is no agreement with these companies, so some care is needed, and this is for you to decide. This is a general indication, not legal advice.
- Precautions suggested: keep each logo on its own service's folder, never in the app's name, icon or promotion; show it still and unaltered; do not suggest that the films come from that service; check each company's own rules; add a line to the README saying that the names and logos belong to their owners, and that the app is not affiliated with them or endorsed by them (not in this branch).
- "Animated logo" is the delicate choice, because it recalls the services' own opening animations: better left out of the official app.
- All of it can be avoided: "Picture only" gives plain tiles and can be made the default (`platTiles` in `settings.c`, `platlogo.c` and `board.c`), or this branch can be left out. The folders work without it.
- The outlines come from Simple Icons (CC0 1.0) and from Wikimedia Commons (files marked public domain there). No network requests: nothing is downloaded.

**Testing**
- `tests/folders`: besides the folders' own checks, each logo is drawn by the app's own rasteriser and measured (its size, its place, neither empty nor a solid block), and the tiles with each choice. The tests run on GitHub Actions in the fork, where the branch is also built with `tools/build-tizen-tpk.sh`.
- Used on one Samsung TV with Tizen 9.0 as part of a build with the fork's other functions; not tried on this branch alone.
- New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
