#!/usr/bin/env python3
"""The official package turned into an app of its own that sits beside it: this repository's library, another package id,
name and launcher tile. Unsigned (the installer signs it for the TV). Only src/ and words (assets/i18n) changed here, so the .NET hosts, the
torrent engine and the sound converter stay the official ones.
Usage: swap-library.py <official.tpk> <libstremioorigin.so> <tile.png> <package id> <name> <out.tpk> <assets/i18n>"""
import os, re, sys, zipfile
src, lib, tile, pkg, name, out, words = sys.argv[1:8]
if not re.fullmatch(r"[A-Za-z0-9]{10}", pkg): sys.exit("a package id is 10 letters and digits")
OLD = "StrOrigTV1"; appid = pkg + "." + name.replace(" ", "")
library = open(lib, "rb").read()
if (appid.encode() + b"\0") not in library: sys.exit("the library was not built for %s (APPID)" % appid)

def once(text, old, new):
    if text.count(old) != 1: sys.exit("not once in the package: %s" % old)
    return text.replace(old, new)
def manifest(d):
    t = d.decode("utf-8")
    t = once(t, 'package="%s"' % OLD, 'package="%s"' % pkg)
    t = once(t, 'appid="%s.StremioOrigin"' % OLD, 'appid="%s"' % appid)
    t = once(t, "<label>Stremio Origin</label>", "<label>%s</label>" % name)
    if OLD in t: sys.exit("the old package id is still in the manifest")
    return t.encode("utf-8")
CHANGE = {
    "lib/libstremioorigin.so": lambda d: library,
    "res/libstremioorigin.so": lambda d: library,
    "shared/res/StremioOriginTile.png": lambda d: open(tile, "rb").read(),
    "res/appinfo.json": lambda d: once(d.decode(), OLD + ".StremioOrigin", appid).encode(),
    "tizen-manifest.xml": manifest,
}
done = set()
WORDS = {f: open(os.path.join(words, f), "rb").read() for f in sorted(os.listdir(words)) if f.endswith(".json")}
with zipfile.ZipFile(src) as a, zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as b:
    at = [n for n in a.namelist() if n.endswith("/i18n/it.trplace.json")]
    if len(at) != 1: sys.exit("the app's words: found at %s" % at)
    at = at[0][:-len("it.trplace.json")]; have = {n[len(at):] for n in a.namelist() if n.startswith(at)}
    for f in WORDS:
        if f not in have: b.writestr(at + f, WORDS[f], zipfile.ZIP_DEFLATED); print("words added: %s%s" % (at, f))
    for i in a.infolist():
        if i.filename in ("author-signature.xml", "signature1.xml"): continue
        d = a.read(i)
        if i.filename in CHANGE: d = CHANGE[i.filename](d); done.add(i.filename)
        elif OLD.encode() in d or OLD.encode("utf-16-le") in d: print("note: the old package id is in %s" % i.filename)
        b.writestr(i, d, zipfile.ZIP_DEFLATED)
if done != set(CHANGE): sys.exit("not in the package: %s" % ", ".join(sorted(set(CHANGE) - done)))
