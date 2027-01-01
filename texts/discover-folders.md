# Open Discover on folders: services, anime, genres, each addon

**Why**: Discover begins with one catalog, and a person has to know which addon holds what.

**What it does**
- Discover opens on a wall of folders, and a folder opens with its catalogs as rows.
- First come an addon's own collections, where it serves catalogs of that kind, as AIOMetadata does. Without them, streaming services ("Platforms") and anime lists are recognised by name among the installed catalogs (35 services).
- Then the genres, then whatever else each addon has.
- "All catalogs", at the top, opens the earlier Discover page.
- A folder that an addon puts in a row on Home opens as a folder too. Inside a folder the picture behind follows the title in focus.

**How it works / files**
- `src/core/folders.c`, `folders.h`: what the folders are, made from the installed addons.
- `src/screens/folders.c`, `folders.h`: the wall and an open folder (two new screens, `SCR_FOLD` and `SCR_FOLDER`).
- `src/core/app.c`, `app.h`, `src/main.c`: the Discover tab leads there. `src/core/stremio.c`: small helpers to name a catalog by its addon.
- `src/screens/board.c`, `whos.c`: Back from the earlier page, and the folders made again when the profile changes.

**Worth knowing**
- Built on https://github.com/stremio-origin/tizen/pull/52: only the last commit is new here.
- It changes the first thing seen in Discover for everybody, and there is no setting to go back to the old opening page. You may want one.
- The folders bring no new catalogs: they only ask the addons already installed. For a tile with no picture of its own, a catalog of that folder is asked for a cover, two at a time and only for tiles in view.
- Services are recognised by the catalogs' names, so one with an unusual name stays among its addon's own.

**Testing**
- `tests/folders`: the folders made from made-up addons shaped like the real ones, the wall and an open folder by the remote's keys, in English and Italian. The tests run on GitHub Actions in the fork, where the branch is also built with `tools/build-tizen-tpk.sh`.
- Used on one Samsung TV with Tizen 9.0 as part of a build with the fork's other functions; not tried on this branch alone.
- New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
