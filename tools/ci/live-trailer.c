/* today's real page and playlist through the app's own reading of them (the tests use made-up ones): live-trailer page <file> | playlist <file> <lang> | file <name> | find <file> <name> <country> | is <page> <year> <director> */
#include "core/trlang.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int c, char **v) {
  char k[82], id[6][64]; if (c == 3 && !strcmp(v[1], "file")) { trl_key(v[2], k, sizeof k); trl_list_file(k, id[0]); puts(id[0]); return 0; }
  FILE *f = c > 2 ? fopen(v[2], "rb") : NULL; if (!f) return 2; char *b = malloc(4 << 20); size_t n = fread(b, 1, (4 << 20) - 1, f); b[n] = 0; fclose(f);
  if (!strcmp(v[1], "find")) { trl_key(v[3], k, sizeof k); int m = trl_list_find(b, k, 0, v[4], id, 6); for (int i = 0; i < m; i++) puts(id[i]); free(b); return !m; }
  if (!strcmp(v[1], "is")) { int ok = trl_page_is(b, atoi(v[3]), v[4]); free(b); return !ok; }
  static char o[8192]; int r = !strcmp(v[1], "page") ? trl_page_trailer(b, o, sizeof o) : trl_playlist(b, c > 3 ? v[3] : "it", 1920, 6e6, o, sizeof o);
  puts(o); free(b); return r == 1 ? 0 : 1; }
