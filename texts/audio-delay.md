# Audio delay: the sound earlier or later than the picture

**Why**

Some files, and some soundbars or receivers, have the sound a little before or after the picture. The player could move the subtitles in time, but not the sound.

**What it does**

- In the player: Audio, new row "Audio delay". It opens the same small card as the subtitle delay, over the film.
- From 2 seconds earlier to 2 seconds later, in steps of 0.05. Default: 0.
- About a second and a half after the last press, the film starts again from the same moment with the sound moved ("Moving the sound…").
- It is kept for the title and its episodes until the app is closed or another title is opened.
- Back at 0, the file plays directly again.

**How it works / files**

- The Samsung player has no such setting. The film goes through the converter already in the app, with picture and sound copied and nothing encoded again, and the sound's times are moved on the way.
- `src/core/tsshift.c`, `tsshift.h`: moves the sound's times in an MPEG-TS stream.
- `src/core/hproxy.c`, `hproxy.h`: each conversion takes the delay (`hls_conv_delay`).
- `src/screens/player.c`: the row, the card, and when to start again (`shift_can`, `shift_tick`, `shift_off`).
- `assets/i18n/*.audly.json`: the new texts.

**Worth knowing**

- The row is there only where the converter can be used: not for trailers, live channels, streams that are already HLS, or when the converter library is not installed.
- If the converter cannot pass a file's sound on, the player says "This video’s sound can’t be moved" and the file plays as it is.
- While a delay is set, the film plays through the local converter, with the same limits as today's DTS conversion.
- No new address is contacted: the converter reads the film from where it already plays.

**Testing**

- `tests/tsshift`: AC3, EAC3, AAC, MP2, DTS and TrueHD, each with five delays. ffprobe checks that every time of the sound moved by exactly the delay and that the picture did not; ffmpeg checks that the result still decodes. It needs ffmpeg.
- The menu and the restart in the player have no test of their own.
- The test runs on GitHub Actions in the fork, and each branch is also built with `tools/build-tizen-tpk.sh`.
- Only checked by tests.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
