/* tests/notices: the kind of each notice (src/core/app.c, toast_kind_of) */
#include <stdio.h>
#include <string.h>
#include <strings.h>
static const char *i18n_key_of(const char *m) { return !strcmp(m, "Nessun trailer disponibile") ? "No trailer available" : NULL; }
#include "part.h"
#include "said.h"
int main(void) {
  int bad = 0;
  static const char *RED[] = { "Nessun trailer disponibile", "Could not load title", "Couldn\xe2\x80\x99t load these subtitles", "No films found for this person", "This video\xe2\x80\x99s sound can\xe2\x80\x99t be moved", "Not on a Kids profile", "Too many films waited for", "Nothing left to watch of it", "There is no more room tonight", "Downloaded file not found on disk", "No subtitles found for this one", "The main profile needs a lock first: without it anyone could add time", "Your Stremio sign-in ended on another device. Sign in again" };
  static const char *NOT[] = { "No longer waited for", "Press again to exit", "Marked as unwatched", "Already downloaded", "Addons already match your account", "Phone connected", "Phone disconnected", "Back to where you were", "Subtitles for this bit only", "Removed from favorites", "You have the latest version", "Speed test stopped", "Syncing\xe2\x80\xa6", "From the first episode. What you had watched stays marked", "Trakt is disconnected", "The Trakt id is gone", "Playing from disk", "Cleared finished items (files kept)" };
  for (size_t i = 0; i < sizeof RED / sizeof *RED; i++) if (toast_kind_of(RED[i]) != TK_ERR) { bad++; printf("FAIL not red: %s\n", RED[i]); }
  for (size_t i = 0; i < sizeof NOT / sizeof *NOT; i++) if (toast_kind_of(NOT[i]) == TK_ERR) { bad++; printf("FAIL red: %s\n", NOT[i]); }
  for (size_t i = 0; i < sizeof SAID / sizeof *SAID; i++) printf("%s  %s\n", toast_kind_of(SAID[i]) == TK_ERR ? "RED" : "   ", SAID[i]);
  printf("%d failed\n", bad); return bad != 0; }
