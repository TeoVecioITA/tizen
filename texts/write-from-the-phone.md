# Type a profile's name on the phone

**Why**

Search already lets people type on the phone. A profile's name still had to be picked letter by letter with the remote.

**What it does**

- While a profile's name is being typed with the TV's own letters, a code to scan stands beside them, with the same words as in Search.
- What is typed on the phone shows up on the TV at once. The letters on the TV keep working.
- The phone's page says **Write on your TV** there, and does not speak of films or of links to play.
- Links are ignored. A name still has 8 characters at most.
- There is no setting.

**How it works / files**

- `src/ui/phonetype.c/.h`: the code, its words, and reading what arrives. Made so that other fields can use it with three calls.
- `src/screens/whos.c`: the profile's name uses it.
- `src/core/httpd.c/.h`: `httpd_plain()` tells the page, for a few seconds at a time, that the field is not Search.
- `src/screens/search.c`: what is typed while a card is open over Search does not become the search.

**Worth knowing**

- The phone and the TV must be on the same network. Nothing goes over the internet: it is the small server the app already has for Search.
- The server runs while the code shows and for its usual 15 minutes after, as in Search.
- Where the device has its own keyboard the code does not show, as the app's letters do not either.
- The sign-in page's e-mail and password fields do not use it: what is typed on the phone goes over plain HTTP.

**Testing**

`tests/phonetype` holds what arrives from the phone, what is left out (older text, links), cutting between letters, and that the code and its words stay inside their place, in all languages and right to left. The phone's page and the profile page have no test. The tests run on GitHub Actions in the fork, where each branch is also built with `tools/build-tizen-tpk.sh`. Checked only by tests: not tried on a TV.

New texts are translated into Italian, German, Spanish, French and Portuguese (PT, BR); no native speaker has reviewed them yet.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
