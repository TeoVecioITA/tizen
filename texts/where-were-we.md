# Where were we? A reminder when a series is taken up after weeks

**Why**: after some weeks away it is hard to remember how the last episode ended, and where the film was left is often the middle of a sentence.

**What it does**
- "Where were we?": when an episode starts and the series was last watched two weeks ago or more, a card shows the plot of the episode before it, over the held film. It goes on by itself after 15 to 45 seconds, the time to read it, or at OK. When the episode itself was left halfway it says where, and offers "Play from the beginning".
- Setting: Settings > Playback > "Where were we?": "Never", "After a week", "After 2 weeks" (the default), "After a month".
- "Resume a little earlier": a film or an episode that is resumed starts a little before the place where it was left: 5 seconds within a day, 10 within a week, 20 after longer, nothing when it was left less than three minutes before.
- Setting: Settings > Playback > "Resume a little earlier", on by default.

**How it works / files**
- `src/screens/recap.c`: when it is due, how many seconds earlier, and the card.
- `src/ui/btnrow.c`: the card's row of answers, the first one filling as the time goes.
- `src/screens/player.c`: the block "Where were we?" (player mode 9), and `resume_at` in `try_resume`.
- `src/screens/settings.c`, `store.c`, `profiles.c`: the two settings, kept for each profile (`recapAfter`, `resumeBack`).

**Worth knowing**
- It makes no request of its own: the plot is the one the addon gives for that episode, in its language. With no plot, or a very short one, there is no card.
- No card for specials, for the first episode, when the source is changed, or when an episode is picked somewhere else in the series.
- Both are on by default. The author may prefer them off, or other times.
- One small change to `from_start`: whether the film is paused is now asked before the jump, because a film converted as it plays opens again at the new place and no longer looks paused.
- In `settings.c` two places of `playBase` are left empty: another function of the fork uses one of them.

**Testing**
- `tests/recap/run.sh` checks when the card is due, how much earlier a resume starts, what the remote does on the card, and that its words stay inside it in seven languages and right to left. It can write the card as SVG pictures.
- The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`.
- It was only checked by tests, not on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
