"""Pobieranie publicznego HEX dla USBasp. Bez dostępu do programatora."""
import hashlib
import json
import re
import sys
import urllib.request
from pathlib import Path

REPO = "SP8RPA/Miernik-lamp-Trioda-Modyfikacja-"
API = "https://api.github.com/repos/" + REPO + "/releases/latest"
LOCAL = "RC9_6_M32_TC4426.hex"
PIN = "0f35b5abf3cbb5a3b4de7f96552c69b8d2488d1d49dd7f5f105173b1cb351bb2"


def get(url, limit):
    req = urllib.request.Request(url, headers={"User-Agent": "SP8RPA-USBasp/2"})
    with urllib.request.urlopen(req, timeout=25) as response:
        if not response.url.startswith("https://"):
            raise ValueError("Wymagany HTTPS")
        data = response.read(limit + 1)
    if len(data) > limit:
        raise ValueError("Za duży plik")
    return data


def latest():
    release = json.loads(get(API, 2000000))
    tag = release["tag_name"]
    if (release["draft"] or release["prerelease"] or
            not re.fullmatch(r"RC[0-9]{1,4}\.[0-9]{1,4}", tag) or
            tuple(map(int, tag[2:].split("."))) < (9, 6)):
        raise ValueError("Nieobsługiwane wydanie")
    name = tag.replace(".", "_") + "_M32_TC4426.hex"
    assets = [a for a in release["assets"] if a["name"] == name]
    if len(assets) != 1:
        raise ValueError("Brak jednoznacznego HEX dla ATmegi32 w " + tag)
    asset = assets[0]
    url = f"https://github.com/{REPO}/releases/download/{tag}/{name}"
    if (asset["browser_download_url"] != url or asset["state"] != "uploaded"
            or not 0 < asset["size"] <= 131072
            or not re.fullmatch("sha256:[0-9a-f]{64}", asset.get("digest") or "")):
        raise ValueError("Błędne dane pliku lub brak SHA-256")
    data = get(url, asset["size"])
    if len(data) != asset["size"]:
        raise ValueError("Niepełny plik")
    return name, data, asset["digest"][7:]


def prepare(dest, offline):
    if offline:
        name, data, expected = LOCAL, Path(__file__).with_name(LOCAL).read_bytes(), PIN
    else:
        name, data, expected = latest()
    if hashlib.sha256(data).hexdigest() != expected or (name == LOCAL and expected != PIN):
        raise ValueError("Niezgodna suma SHA-256")
    (dest / "flash.hex").write_bytes(data)
    (dest / "check.sha").write_text(expected + "  flash.hex\n", encoding="ascii")
    print("Gotowy wsad:", name, "• SHA-256 OK")


if __name__ == "__main__":
    try:
        prepare(Path(sys.argv[1]), sys.argv[2:] == ["--offline"])
    except (OSError, ValueError, TypeError, KeyError) as err:
        sys.exit(f"Błąd: {err}. Bez zapisu. Aby użyć lokalnego RC9.6, uruchom bash offline.sh")
