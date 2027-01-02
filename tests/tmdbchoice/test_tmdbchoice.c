/* "Translated titles" and "Translated posters": what the app's screens get from core/tmdb.c with each on and off.
   TMDB, the store and the frame clock are stand-ins; the lookups, their threads and the kept files are the app's own. */
#include "cJSON.h"
#include "core/tmdb.h"
#include "core/json.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int bad, checks;
#define CHECK(c, ...) do { checks++; if (!(c)) { bad++; printf("FAILED line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* ---- stand-ins ---- */
static const char *dir, *lang = "it"; static char titles[8], posters[8]; static unsigned frame; static volatile int asked;
const char *store_data_dir(void) { return dir; }
const char *store_get(const char *k, const char *def) { const char *v = !strcmp(k, "tmdbTitles") ? titles : !strcmp(k, "tmdbPosters") ? posters : ""; return *v ? v : def; }
void store_set(const char *k, const char *v) { (void)k; (void)v; }
static char rAll[8], rNot[200], who[12] = "main"; static int people = 1;
const char *store_root_get(const char *k, const char *def) { const char *v = !strcmp(k, "tmdbAll") ? rAll : !strcmp(k, "tmdbNot") ? rNot : ""; return *v ? v : def; }
void store_root_set(const char *k, const char *v) { if (!strcmp(k, "tmdbAll")) snprintf(rAll, sizeof rAll, "%s", v); else snprintf(rNot, sizeof rNot, "%s", v); }
const char *profiles_active(void) { return who; }
int profiles_on(void) { return people; }
const char *i18n_lang(void) { return lang; }
double app_now(void) { return frame / 60.0; }
unsigned app_frame(void) { return frame; }
void plat_thread_background(int nice) { (void)nice; }
void httpd_set_key_handler(int (*fn)(const char *)) { (void)fn; }
unsigned net_get_hdr(const char *u, const char *h, NetCb cb, void *ud) { (void)u; (void)h; (void)cb; (void)ud; return 0; }
struct cJSON *net_json(const unsigned char *b) { return cJSON_Parse((const char *)b); }
void net_json_free(struct cJSON *j) { cJSON_Delete(j); }
/* (TMDB calls a film's name "title" and a series' "name") */
#define TR(k, v) "\"translations\":{\"translations\":[{\"iso_639_1\":\"it\",\"iso_3166_1\":\"IT\",\"data\":{\"" k "\":\"" v "\",\"overview\":\"La trama\"}}]}"
#define IM "\"images\":{\"logos\":[{\"file_path\":\"/logo.png\",\"iso_639_1\":\"it\"}],\"posters\":[{\"file_path\":\"/poster.jpg\",\"iso_639_1\":\"it\"}]}"
unsigned char *net_fetch_sync_hdr(const char *u, const char *h, size_t *len, int *st, int ms) { (void)h; (void)ms; __sync_fetch_and_add(&asked, 1);
  const char *a = strstr(u, "/find/tt1000001") ? "{\"movie_results\":[{\"id\":1}],\"tv_results\":[]}" : strstr(u, "/find/tt2000002") ? "{\"movie_results\":[],\"tv_results\":[{\"id\":2}]}"
    : strstr(u, "/movie/1?") ? "{\"id\":1,\"genres\":[{\"name\":\"Azione\"}]," TR("title", "Il titolo") "," IM "}"
    : strstr(u, "/tv/2?") ? "{\"id\":2,\"genres\":[{\"name\":\"Dramma\"}],\"seasons\":[{\"season_number\":1,\"episode_count\":1}]," TR("name", "La serie") "," IM "}"
    : strstr(u, "/tv/2/season/1") ? "{\"episodes\":[{\"episode_number\":1,\"name\":\"Il primo\",\"overview\":\"Comincia\"}]}" : NULL;
  *st = a ? 200 : 404; *len = a ? strlen(a) : 0; return a ? (unsigned char *)strdup(a) : NULL; }

static const TmdbLoc *get(const char *type, const char *id) { /* as a screen does: asked every frame until it is in */
  for (int i = 0; i < 2000; i++) { frame++; if (tmdb_state(type, id, 0) == TMDB_READY) return tmdb_loc(type, id, 0); usleep(2000); }
  return NULL; }
static void set(const char *t, const char *p) { snprintf(titles, sizeof titles, "%s", t); snprintf(posters, sizeof posters, "%s", p); frame++; }

static void film(int t, int p, const char *how) {
  const TmdbLoc *L = get("movie", "tt1000001"); CHECK(L, "%s: the film never came", how); if (!L) return;
  CHECK((L->name[0] != 0) == t, "%s: its title is \"%s\"", how, L->name); CHECK((L->logo[0] != 0) == t, "%s: its logo is \"%s\"", how, L->logo);
  CHECK((L->poster[0] != 0) == p, "%s: its poster is \"%s\"", how, L->poster);
  CHECK(!strcmp(L->overview, "La trama") && L->ngenres == 1 && !strcmp(L->genres[0], "Azione"), "%s: the description and genres stay translated", how);
  CHECK(tmdb_posters() == p, "%s: tmdb_posters", how); CHECK(!strcmp(tmdb_title_lang(), t ? "it" : "en"), "%s: a collection's language is %s", how, tmdb_title_lang());
}
static void series(int t, int p, const char *how) { /* and what a title page makes of it */
  const TmdbLoc *L = get("series", "tt2000002"); CHECK(L, "%s: the series never came", how); if (!L) return;
  const char *n, *o; CHECK(tmdb_episode(L, 1, 1, &n, &o), "%s: its episode", how); CHECK(!strcmp(n, t ? "Il primo" : ""), "%s: the episode's name is \"%s\"", how, n); CHECK(!strcmp(o, "Comincia"), "%s: the episode's words are \"%s\"", how, o);
  cJSON *m = cJSON_Parse("{\"name\":\"The show\",\"poster\":\"addon.jpg\",\"description\":\"The plot\",\"videos\":[{\"season\":1,\"episode\":1,\"name\":\"The first\",\"overview\":\"It begins\"}]}");
  tmdb_apply_meta(m, L); const cJSON *v = cJSON_GetArrayItem(js_arr(m, "videos"), 0);
  CHECK(!strcmp(js_str(m, "locName", ""), t ? "La serie" : ""), "%s: the page's title is \"%s\"", how, js_str(m, "locName", "")); CHECK(!strcmp(js_str(m, "name", ""), "The show"), "%s: the addon's own title was lost", how);
  CHECK((js_str(m, "locPoster", "")[0] != 0) == p, "%s: the page's poster is \"%s\"", how, js_str(m, "locPoster", "")); CHECK(!strcmp(js_str(m, "description", ""), "La trama"), "%s: the page's description", how);
  CHECK(!strcmp(js_str(v, "name", ""), t ? "Il primo" : "The first"), "%s: the page's episode is \"%s\"", how, js_str(v, "name", "")); CHECK(!strcmp(js_str(v, "overview", ""), "Comincia"), "%s: the page's episode's words", how);
  cJSON_Delete(m); }

int main(int argc, char **argv) {
  if (argc < 2) return 2;
  dir = argv[1]; { char p[600]; snprintf(p, sizeof p, "%s/tmdb.key", dir); FILE *f = fopen(p, "wb"); if (!f) return 2; fputs("0123456789abcdef0123456789abcdef", f); fclose(f); }
  frame = 1; film(1, 1, "as it was"); series(1, 1, "as it was");
  int n = asked; unsigned g = tmdb_generation();
  set("false", "true"); film(0, 1, "titles off"); series(0, 1, "titles off");
  CHECK(tmdb_generation() != g, "the screens are told to start again");
  set("true", "false"); film(1, 0, "posters off"); series(1, 0, "posters off");
  set("false", "false"); film(0, 0, "both off"); series(0, 0, "both off");
  set("true", "true"); film(1, 1, "on again"); series(1, 1, "on again");
  CHECK(asked == n, "TMDB was asked %d more times: a switch must use what is kept", asked - n);
  g = tmdb_generation(); for (int i = 0; i < 5; i++) frame++, tmdb_wanted("tt1000001"); CHECK(tmdb_generation() == g, "nothing changed, nothing starts again");
  /* the key for some profiles only */
  #define GO(id) do { snprintf(who, sizeof who, "%s", id); frame++; } while (0)
  g = tmdb_generation(); CHECK(tmdb_all() && tmdb_for("main") && tmdb_for("aaaaaaa1"), "every profile has the key to begin with"); GO("aaaaaaa1"); CHECK(tmdb_has_key() && tmdb_generation() == g, "a switch between two that have it starts nothing again"); GO("main");
  tmdb_set_for("aaaaaaa1", 0); CHECK(tmdb_for("aaaaaaa1"), "picked out, and still every profile"); tmdb_set_all(0); CHECK(!tmdb_for("aaaaaaa1") && tmdb_for("main") && tmdb_for("aaaaaaa2") && tmdb_for("aaaaaaa"), "the one without");
  CHECK(tmdb_has_key() && tmdb_generation() == g, "main keeps it, untouched"); GO("aaaaaaa1"); CHECK(!tmdb_has_key() && tmdb_has_own(), "the other: no key, while one is here"); CHECK(tmdb_generation() != g, "the screens are told"); CHECK(!tmdb_wanted("tt1000001"), "nothing looked up");
  { char u[900], h[500]; CHECK(!tmdb_call("/movie/1", u, sizeof u, h, sizeof h) && !tmdb_call_any("/movie/1", u, sizeof u, h, sizeof h), "no call goes out with it"); }
  tmdb_set_for("aaaaaaa1", 1); CHECK(tmdb_has_key(), "given back at once, in the same frame"); CHECK(!rNot[0], "nobody left out: \"%s\"", rNot);
  tmdb_set_for("aaaaaaa1", 0); tmdb_set_for("aaaaaaa2", 0); tmdb_set_for("main", 0); tmdb_set_for("aaaaaaa2", 0); CHECK(!strcmp(rNot, "aaaaaaa1,main,aaaaaaa2"), "who goes without: \"%s\"", rNot);
  tmdb_set_for("main", 1); CHECK(!strcmp(rNot, "aaaaaaa1,aaaaaaa2"), "one taken from the middle: \"%s\"", rNot); people = 0; frame++; CHECK(tmdb_has_key(), "no profiles: the key is for whoever is here"); people = 1;
  GO("aaaaaaa1"); tmdb_set_all(1); CHECK(tmdb_has_key(), "every profile again"); GO("main"); film(1, 1, "after the switches");
  lang = "en"; frame++; CHECK(!tmdb_wanted("tt1000001"), "English: no lookups"); CHECK(!strcmp(tmdb_title_lang(), "en"), "English: collections");
  tmdb_key_clear(); CHECK(!tmdb_has_key() && !tmdb_has_own(), "removed, for everyone");
  if (bad) printf("%d of %d checks FAILED\n", bad, checks); else printf("all ok (%d checks)\n", checks);
  return bad != 0;
}
