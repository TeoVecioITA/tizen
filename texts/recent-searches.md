# Search: the last searches, ready to use again

**Why**

Typing with a remote is slow. What was searched before should not be typed again.

**What it does**

- With an empty search field, the line of suggestions shows **Recent searches**: the last eight, newest first. OK on one searches it again.
- A search is kept only when a title was opened from its results. A half-typed last word is completed from that title: "harry pot" is kept as "Harry Potter".
- The last entry of the line is **Clear recent searches**.
- Links typed or sent from the phone are never kept.
- There is no setting. Each profile has its own list.

**How it works / files**

- `src/core/recentq.c/.h`: the list and how words are completed.
- `src/screens/search.c`: the line of suggestions shows them while nothing is typed. The screen now has its own `open` function, so that a title opened with OK is noticed.
- `src/core/store.c`: `recentSearch` is a profile's own key.

**Worth knowing**

- The words stay on this TV: they are not sent anywhere and do not follow a profile to another device. They are not written to the log.
- No network requests until one of them is chosen.
- When the profile changes, the line changes with it.

**Testing**

`tests/recentq` holds what is kept of the words typed, the order, the limit of eight, clearing, and that each profile has its own. The Search page itself has no test. The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`. Checked only by tests: not tried on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
