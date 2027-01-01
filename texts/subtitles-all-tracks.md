# Subtitles in the file: every track listed, and there right after a jump

**Why**

Releases with 20 to 40 subtitle tracks showed only the first 16 under "In the file", so later languages could not be chosen and the preferred language was not found. After a jump, the subtitles inside a file could come late, or not at all.

**What it does**

- The subtitles menu lists every track in the file, up to 128 tracks with sound and picture included. The audio lists are unchanged.
- Each track shows all its lines. Later tracks of some files lost a part of them.
- After a jump the line being spoken comes first, even if a request for the old place hangs.
- Files without an index, and 4K films with very long blocks, keep their subtitles after a jump.
- Picture subtitles (PGS and similar) that the index does not list are read again when chosen or when the film goes back.
- No setting and no new text.

**How it works / files**

- `src/core/mkvsubs.c`, `mkvsubs.h`: one limit, `MKV_TRACKS`, for the tracks and for the tracks of one index point (it was 8). `mkv_seek` tells the reader about a jump at once.
- `src/core/net.c`, `net.h`: a read by ranges can be let go while it waits (`net_range_stoppable`, `NR_STOP`).
- `src/screens/player.c`: the list uses the same limit (`EMB_MAX`), and every jump goes through `seek_playback`.

**Worth knowing**

- No new address is contacted: the reader makes the same requests to the film's own server, in a different order.
- Two small things beside the subtitles, in `player.c`: when the first address of a film fails and the second one is tried, or a torrent's storage moved, the film goes on from where it was; and "from the beginning" on a paused film that is being converted starts playing again.
- `mkvsubs.c`, `net.c` and `player.c` look shared with other platforms. They were not tried there.
- Credit: the part about jumps comes from the fixes by GitHub user Raul8900 in their fork, adapted to this reader, with their test.

**Testing**

- `tests/manysubs`: two films with 40 subtitle tracks, one made by ffmpeg and one by mkvmerge. The list is built by the player's own function. Version 1.2.0 lists 16 of 40 and misses 8 of 12 lines of one language; this lists 40 and misses none. It needs ffmpeg, and mkvmerge for the second film.
- `tests/mkvseek`: jumps in large sparse files, with and without an index, with a request that hangs. It needs Python 3.
- The tests run on GitHub Actions in the fork, and each branch is also built with `tools/build-tizen-tpk.sh`.
- The full list of tracks was used on one Samsung TV with Tizen 9.0 as part of a build with the fork's other functions; not tried on this branch alone. The part about jumps was only checked by tests.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
