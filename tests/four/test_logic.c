/* tests/four: what the functions decide, without a screen: which sources are clean and which the filters show, a night in
   a row, the scene after the credits */
#include "core/app.h"
#include "core/best.h"
#include "core/json.h"
#include "core/srcsift.h"
#include "core/stinger.h"
#include "core/store.h"
#include "core/tmdb.h"
#include "core/tonight.h"
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
Uint32 SDL_GetTicks(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (Uint32)(t.tv_sec * 1000 + t.tv_nsec / 1000000); }
void plat_thread_background(int n) { (void)n; }
static int fails, checks;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); puts(""); } } while (0)
const char *T(const char *en) { return en; } const char *T1(const char *en, const char *k, const char *v) { (void)k; (void)v; return en; }
static const char *lang = "it"; const char *i18n_lang(void) { return lang; }
const TvCaps *best_caps(void) { return NULL; } double best_net_mbps(void) { return 0; }
int best_dur(const cJSON *m, const char *t) { (void)t; return atoi(js_str(m, "runtime", "0")); }
void app_fmt_hm(int h, int m, char *o, size_t c) { snprintf(o, c, "%02d:%02d", h, m); }
/* the details kept, by id */
static struct { char id[40]; cJSON *m; } MT[12]; static int nmt, askedMeta; cJSON *sb_meta_cached(const char *type, const char *id) { (void)type; for (int i = 0; i < nmt; i++) if (!strcmp(MT[i].id, id)) return MT[i].m; return NULL; }
static void meta(const char *id, const char *js) { cJSON *j = cJSON_Parse(js); CHECK(j, "test's own: %s", js); snprintf(MT[nmt].id, 40, "%s", id); MT[nmt++].m = j; }
void sb_meta(const char *t, const char *id, void (*cb)(cJSON *, void *), void *ud) { (void)t; (void)id; (void)cb; (void)ud; ++askedMeta; }
static CwInfo CI; static char ciOf[40]; int lib_cw_info(const Item *it, CwInfo *o) { if (strcmp(it->id, ciOf)) return 0; *o = CI; return 1; }
static int seenN; cJSON *lib_get(const char *id) { (void)id; return NULL; } void lib_ep_watched_map(const cJSON *l, const cJSON *v, int *f) { (void)l; int n = cJSON_GetArraySize(v); for (int i = 0; i < n; i++) { const cJSON *e = cJSON_GetArrayItem(v, i); f[i] = js_num(e, "season", 0) == 1 && js_num(e, "episode", 0) <= seenN; } }
void itemlist_clear(ItemList *l) { free(l->items); memset(l, 0, sizeof *l); }
/* TMDB */
static int key_ = 1, nreq; static NetCb rcb; static void *rud; static char rpath[200]; int tmdb_has_key(void) { return key_; } unsigned tmdb_request(const char *p, NetCb cb, void *ud) { nreq++; rcb = cb; rud = ud; snprintf(rpath, sizeof rpath, "%s", p); return 1; }
cJSON *net_json(const unsigned char *b) { return b ? cJSON_Parse((const char *)b) : NULL; } void net_json_free(cJSON *j) { cJSON_Delete(j); }

static Stream mk(const char *title, double gb) { Stream s; memset(&s, 0, sizeof s); snprintf(s.url, sizeof s.url, "http://x/y"); snprintf(s.title, sizeof s.title, "%s", title); s.size = gb * 1073741824.0; return s; }
static void t_sift(void) {
  static Stream s[12]; unsigned char w[12]; meta("tt100", "{\"name\":\"Heat\",\"year\":\"1995\",\"releaseInfo\":\"1995\"}"); int n = 0;
  s[n++] = mk("Heat.1995.2160p.BluRay.REMUX.HEVC.ITA.ENG", 60); s[n++] = mk("Heat.1995.1080p.BluRay.x264", 12); s[n++] = mk("Heat.1995.1080p.WEB-DL.ITA", 4); s[n++] = mk("Heat.1995.HDCAM.1080p", 2);
  s[n++] = mk("Casino.2001.1080p.BluRay.x264", 12); s[n++] = mk("La sfida 1995 1080p BluRay ITA", 9); s[n++] = mk("Heat.1995.1080p.BluRay.exe", 0.01); snprintf(s[n - 1].filename, sizeof s[0].filename, "Heat.1995.1080p.BluRay.exe");
  sift_judge(s, n, "movie", "tt100", w); CHECK(!w[0] && !w[1] && !w[2], "the film: %d %d %d", w[0], w[1], w[2]); CHECK(w[3] == SIFT_CAM, "from a cinema: %d", w[3]); CHECK(w[4] == SIFT_TITLE, "another film, its year too: %d", w[4]); CHECK(!w[5], "its Italian name: %d", w[5]); CHECK(w[6] == SIFT_JUNK, "a program: %d", w[6]);
  Sift f = sift_get(); CHECK(f.clean && !f.lang && !f.res && !f.gb, "as it comes"); CHECK(!strcmp(sift_lang(), "ita"), "%s", sift_lang()); store_set("defaultAudioTrack", "jpn"); CHECK(!strcmp(sift_lang(), "jpn"), "the audio chosen"); store_set("defaultAudioTrack", "orig"); CHECK(!strcmp(sift_lang(), "ita"), "the app's"); lang = "pt-BR"; CHECK(!strcmp(sift_lang(), "por"), "%s", sift_lang()); lang = "it";
  CHECK(sift_shows(&f, &s[1], 0) && !sift_shows(&f, &s[3], SIFT_CAM), "clean"); sift_turn(&f, 0); CHECK(sift_shows(&f, &s[0], 0) && !sift_shows(&f, &s[1], 0) && sift_shows(&f, &s[2], 0), "Italian"); sift_turn(&f, 1); CHECK(f.res == 2160 && sift_shows(&f, &s[0], 0) && !sift_shows(&f, &s[2], 0), "4K"); sift_turn(&f, 1); CHECK(f.res == 1080 && sift_shows(&f, &s[2], 0) && !sift_shows(&f, &s[0], 0), "1080p");
  sift_turn(&f, 1); CHECK(!f.res, "round"); sift_turn(&f, 2); CHECK(f.gb == 40 && !sift_shows(&f, &s[0], 0) && sift_shows(&f, &s[2], 0), "40 GB"); for (int i = 0; i < 3; i++) sift_turn(&f, 2); CHECK(f.gb == 5, "5 GB"); Stream q = mk("Heat 1995 1080p ITA", 0); CHECK(sift_shows(&f, &q, 0), "a size nobody says"); sift_set(&f); Sift g = sift_get(); CHECK(g.gb == 5 && g.lang && g.clean, "kept"); q.url[0] = 0; CHECK(sift_shows(&f, &q, 0), "a web page");
  sift_turn(&f, 3); CHECK(!f.clean && sift_shows(&f, &s[2], SIFT_TITLE), "clean off");
  StreamGroup G; memset(&G, 0, sizeof G); G.n = n; G.items = malloc(sizeof *s * (size_t)n); memcpy(G.items, s, sizeof *s * (size_t)n); CHECK(sift_clean(&G, "movie", "tt100") == 3 && G.n == 4 && !strcmp(G.items[3].title, s[5].title), "for the choices made alone: %d", G.n); store_set("srcClean", "false"); CHECK(!sift_clean(&G, "movie", "tt100"), "off"); store_set("srcClean", "true"); free(G.items);
  Stream c[2] = { mk("Heat.1995.HDCAM", 2), mk("Heat 1995 TELESYNC", 2) }; sift_judge(c, 2, "movie", "tt100", w); CHECK(!w[0] && !w[1], "nothing else: kept");
  meta("tt200", "{\"name\":\"Una serie\",\"releaseInfo\":\"2019-\",\"videos\":[{\"id\":\"tt200:1:1\",\"season\":1,\"episode\":1},{\"id\":\"tt200:1:2\",\"season\":1,\"episode\":2},{\"id\":\"tt200:2:1\",\"season\":2,\"episode\":1},{\"id\":\"tt200:2:2\",\"season\":2,\"episode\":2}]}");
  Stream e[4] = { mk("Una.serie.S02E02.1080p.WEB", 2), mk("Una.serie.S02E01.1080p.WEB", 2), mk("Una serie S01E02 1080p", 2), mk("Una serie 1080p", 2) }; sift_judge(e, 4, "series", "tt200:2:2", w); CHECK(!w[0] && w[1] == SIFT_EPISODE && w[2] == SIFT_EPISODE && !w[3], "the episode: %d %d %d %d", w[0], w[1], w[2], w[3]); sift_judge(s, 4, "tv", "ch", w); CHECK(!w[3], "a channel: untouched"); sift_judge(NULL, 0, "movie", "tt100", w);
  /* an anime's releases say the number alone; a film in parts; English hardly ever said */
  meta("tt501", "{\"name\":\"Kagurabachi\",\"releaseInfo\":\"2027-\"}"); Stream k[4] = { mk("[Group] Kagurabachi - 05 [1080p]", 1), mk("[Group] Kagurabachi - 05v2 (1080p)", 1), mk("[Group] Kagurabachi - 06 [1080p]", 1), mk("Kagurabachi.S01E05.1080p.WEB", 1) };
  sift_judge(k, 4, "series", "tt501:1:5", w); CHECK(!w[0] && !w[1] && w[2] && !w[3], "by its number alone: %d %d %d %d", w[0], w[1], w[2], w[3]);
  meta("tt502", "{\"name\":\"Wicked\",\"year\":\"2024\",\"releaseInfo\":\"2024\"}"); Stream p[2] = { mk("Wicked.Part.I.2024.1080p.WEB", 5), mk("Wicked.Game.2024.1080p.WEB", 5) }; sift_judge(p, 2, "movie", "tt502", w); CHECK(!w[0] && w[1] == SIFT_TITLE, "its first part: %d %d", w[0], w[1]);
  Sift en; memset(&en, 0, sizeof en); en.lang = 1; store_set("defaultAudioTrack", "eng"); Stream q1 = mk("Heat.1995.1080p.BluRay.x264", 9), q2 = mk("Heat.1995.1080p.ITA", 9); CHECK(sift_shows(&en, &q1, 0) && !sift_shows(&en, &q2, 0), "English, seldom said"); store_set("defaultAudioTrack", "orig"); }

static Item it_(const char *type, const char *id, const char *name) { Item i; memset(&i, 0, sizeof i); snprintf(i.type, sizeof i.type, "%s", type); snprintf(i.id, sizeof i.id, "%s", id); snprintf(i.name, sizeof i.name, "%s", name); return i; }
static const char *order(void) { static char b[400]; b[0] = 0; for (int i = 0; i < tonight_n(); i++) { NightItem x; tonight_at(i, &x); if (i) strcat(b, ","); strcat(b, x.vid[0] ? x.vid : "?"); } return b; }
static void t_night(void) {
  Item a = it_("movie", "tt100", "Heat"), b = it_("movie", "tt300", "Un film"), s = it_("series", "tt200", "Una serie"), u = it_("series", "tt400", "Non ancora nota"); NightItem x; CHECK(!tonight_n() && !tonight_after("tt100", "tt100", &x), "none"); cJSON_AddStringToObject(MT[0].m, "runtime", "170"); cJSON_AddStringToObject(MT[1].m, "runtime", "50");
  CHECK(tonight_add(&a) == 0 && tonight_add(&a) == 0 && tonight_n() == 1, "once"); seenN = 1; CHECK(tonight_add(&s) == 1 && !strcmp(order(), "tt100,tt200:1:2"), "the episode they are at: %s", order()); CHECK(tonight_add(&s) == 2 && !strcmp(order(), "tt100,tt200:1:2,tt200:2:1"), "held again, the next: %s", order());
  tonight_at(1, &x); CHECK(x.min == 50 && !strcmp(x.se, "S1 \xc2\xb7 E2"), "%d %s", x.min, x.se); Item e = s; e.ep = 1; snprintf(e.videoId, sizeof e.videoId, "tt200:2:2"); CHECK(tonight_add(&e) == 3, "an episode held"); CHECK(tonight_add(&s) == -1 && tonight_n() == 4, "nothing left of it: %s", order());
  CHECK(tonight_after("tt100", "tt100", &x) && !strcmp(x.vid, "tt200:1:2"), "the next"); CHECK(tonight_after("tt200", "tt200:2:2", &x) && !strcmp(x.vid, "tt100"), "out of turn: the first of the others"); CHECK(!tonight_after("tt200", "tt200:9:9", &x), "not in it");
  time_t now = 1000000; CHECK(tonight_start(0, now) == now && tonight_start(1, now) == now + 170 * 60 && tonight_start(4, now) == now + 320 * 60, "the hours"); CHECK(tonight_end_after("tt200", "tt200:1:2", now) == now + 270 * 60, "the end, one playing"); snprintf(ciOf, sizeof ciOf, "tt100"); snprintf(CI.vid, sizeof CI.vid, "tt100"); CI.pct = 0.5f; CI.leftMin = 80; CHECK(tonight_minutes(0) == 80, "left halfway"); ciOf[0] = 0;
  tonight_move(0, 2); CHECK(!strcmp(order(), "tt200:1:2,tt200:2:1,tt100,tt200:2:2"), "%s", order()); tonight_move(2, 0); tonight_move(0, 3); CHECK(!strcmp(order(), "tt200:1:2,tt200:2:1,tt200:2:2,tt100"), "%s", order()); tonight_move(0, 9); tonight_seen("tt200", "tt200:2:1"); tonight_seen("tt200", "nope"); CHECK(!strcmp(order(), "tt200:1:2,tt200:2:2,tt100"), "%s", order());
  ItemList l; CHECK(tonight_items(&l) == 2 && l.items[0].night && !strcmp(l.items[0].videoId, "tt200:1:2") && !l.items[1].videoId[0], "Home's row: a series once"); itemlist_clear(&l); CHECK(tonight_has("tt200") && !tonight_has("tt300"), "has");
  askedMeta = 0; CHECK(tonight_add(&u) == 3 && tonight_add(&b) == 4, "not known yet"); CHECK(!tonight_after("tt100", "tt100", &x), "no episode yet: not that one"); CHECK(!tonight_tick(100) && askedMeta == 2, "asked: %d", askedMeta); tonight_tick(101); CHECK(askedMeta == 2, "once"); CHECK(tonight_minutes(3) == 45 && tonight_minutes(4) == 110, "a usual length");
  meta("tt400", "{\"runtime\":\"30\",\"videos\":[{\"id\":\"tt400:1:3\",\"season\":1,\"episode\":3},{\"id\":\"tt400:1:2\",\"season\":1,\"episode\":2},{\"id\":\"tt400:0:1\",\"season\":0,\"episode\":1},{\"id\":\"tt400:1:4\",\"season\":1,\"episode\":4,\"released\":\"2999-01-01\"}]}"); CHECK(tonight_tick(102) == 1 && tonight_after("tt100", "tt100", &x) && !strcmp(x.vid, "tt400:1:2") && x.min == 30, "then known: %s", order());
  meta("tt300", "{\"runtime\":\"95\"}"); CHECK(tonight_tick(103) == 1 && tonight_minutes(4) == 95 && !tonight_tick(104), "and the film"); for (int i = 0; i < 6; i++) { char id[12]; snprintf(id, sizeof id, "tt9%d", i); Item z = it_("movie", id, id); tonight_add(&z); } CHECK(tonight_n() == TONIGHT_MAX && tonight_add(&a) == 2, "full, one in it already");
  CHECK(store_is_person_key("tonight") && !store_is_person_pref("tonight"), "each person's own"); while (tonight_n()) tonight_remove(0); CHECK(!tonight_items(&l), "empty"); tonight_remove(0);
  meta("tt500", "{\"videos\":[{\"id\":\"tt500:1:1\",\"season\":1,\"episode\":1}]}"); Item v = it_("series", "tt500", "Vista"); CHECK(tonight_add(&v) == -1 && !tonight_n(), "all seen"); }

static void ans(const char *js) { NetCb c = rcb; void *u = rud; rcb = NULL; c(js ? 200 : 0, (const unsigned char *)js, js ? strlen(js) : 0, u); }
static void t_sting(void) {
  key_ = 0; CHECK(!stinger_of("movie", "tt1") && !nreq, "no key: nothing said"); key_ = 1; CHECK(!stinger_of("series", "tt1") && !stinger_of("movie", "kitsu:1") && !nreq, "films only"); CHECK(stinger_of("movie", "tt1") == -1 && nreq == 1 && strstr(rpath, "/find/tt1?"), "%s", rpath); CHECK(stinger_of("movie", "tt1") == -1 && nreq == 1, "asked once");
  ans("{\"movie_results\":[{\"id\":24428}]}"); CHECK(nreq == 2 && !strcmp(rpath, "/movie/24428/keywords"), "%s", rpath); ans("{\"id\":24428,\"keywords\":[{\"id\":9715,\"name\":\"superhero\"},{\"id\":179430,\"name\":\"aftercreditsstinger\"}]}"); CHECK(stinger_of("movie", "tt1") == STING_AFTER && nreq == 2, "after"); CHECK(!strcmp(stinger_words(STING_AFTER), "A scene after the credits") && !*stinger_words(0) && !*stinger_words(-1), "its words");
  stinger_of("movie", "tt2"); ans("{\"movie_results\":[{\"id\":2}]}"); ans("{\"keywords\":[{\"name\":\"duringcreditsstinger\"},{\"name\":\"aftercreditsstinger\"}]}"); CHECK(stinger_of("movie", "tt2") == 3, "both"); stinger_of("movie", "tt3"); ans("{\"movie_results\":[]}"); CHECK(!stinger_of("movie", "tt3"), "not a film there"); stinger_of("movie", "tt4"); ans("{\"movie_results\":[{\"id\":4}]}"); ans("{\"keywords\":[]}"); CHECK(!stinger_of("movie", "tt4"), "not marked");
  int n = nreq; stinger_of("movie", "tt5"); ans(NULL); CHECK(stinger_of("movie", "tt5") == -1 && nreq == n + 1, "no network: not asked every moment"); for (int i = 0; i < 16; i++) { char id[12]; snprintf(id, sizeof id, "tt7%d", i); stinger_of("movie", id); ans("{\"movie_results\":[]}"); } usleep(1000000); /* (written by a thread of its own) */ n = nreq; CHECK(stinger_of("movie", "tt1") == STING_AFTER && nreq == n, "kept on the disk"); }
int main(void) { static char d[] = "/tmp/sb_four_XXXXXX"; store_init(mkdtemp(d)); t_sift(); t_night(); t_sting(); for (int i = 0; i < nmt; i++) cJSON_Delete(MT[i].m); printf("%d checks, %d failed\n", checks, fails); return fails != 0; }
