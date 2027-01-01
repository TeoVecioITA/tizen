# Keep a copy of a profile on the phone, and put it back

**Why**: installing the app again loses what is kept only on the TV.

**What it does**
- New row: Settings > Profiles > "Copy of this profile". It shows a code to scan with the phone.
- The page on the phone has two buttons: "Keep the copy on this phone" saves one file, "Put a copy back" takes one, after a question.
- In the file: the profile's settings, the titles it rated, its pinned and recent channels, and what it took off its rows. For a profile other than the main one, its library too; the main one's belongs to the Stremio account.
- Never in it: passwords, keys, the list of addons or the addresses of sources.

**How it works / files**
- `src/core/backup.c`: makes the file and reads it back. A checksum tells a damaged one.
- `src/core/httpd.c`: the page, on the small server the app already has for the phone. It is the first page that takes a POST: 6 MB at most, only with the code's word, and only while the card is open on the TV.
- `src/ui/qrcard.c`: the card. `src/core/profiles.c`: after a copy is put back, everything is read again as after a change of profile.

**Worth knowing**
- The phone must be on the same network as the TV. The page is plain http there, like the app's other phone pages.
- Putting a copy back replaces what the profile has: something that was not there when the copy was made is removed.
- A file that is not a copy, or is damaged, is refused before anything changes.
- The file remembers which addons were switched off for the profile, by their id.
- What goes in is decided by the list of a profile's keys in `src/core/store.c`, so a new setting added there is copied too. Keys to leave out are listed in `backup_key_ok`.

**Testing**
- `tests/backup`: what goes in a copy, putting one back, damaged and foreign files, and the page asked for over the network as a phone does.
- The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`.
- The card on the TV has no test of its own.
- It was only checked by tests, not on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
