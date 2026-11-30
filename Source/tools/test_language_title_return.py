"""Change text language, return through Press Any Button, and use Config again."""
import argparse
import configparser
import hashlib
import json
from types import SimpleNamespace

import test_localized_ui as ui


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--prefix", required=True)
    parser.add_argument("--exe", default="catherine2.exe")
    parser.add_argument("--languages", default="fr,de,it,es,inu,en")
    parser.add_argument("--initial-language", default="en", choices=["en", "fr", "de", "it", "es"])
    args = parser.parse_args()
    ui.a = SimpleNamespace(prefix=args.prefix, exe=args.exe)
    session = ui.Session(args.initial_language)
    report = dict(passed=False, languages=[], captures=[])
    active = args.initial_language

    def saved():
        ini = configparser.ConfigParser()
        ini.read(session.folder / "catherine-settings.ini", encoding="utf-8")
        return ini["Catherine"]

    def voice():
        ini = configparser.ConfigParser()
        ini.read(session.folder / "catherine-settings.ini", encoding="utf-8")
        return ini.get("Game", "VoiceLanguage", fallback="")

    def wait_page(page):
        for _ in range(30):
            session.send("state")
            if session.state.get("piano", {}).get("page") == page:
                return
            session.send("wait", seconds=.2)
        raise AssertionError(("Piano did not regain input", page, session.state))

    def cycle(label, method):
        if method == "controller":
            session.send("pad", buttons=1)
        else:
            session.key(2 if method == "right_mouse" else 16)
        wait_page(0)
        session.send("wait", seconds=3)
        session.cap(label + "-press-any-button")
        session.key(13)
        wait_page(0xb0)
        session.send("wait", seconds=.5)
        session.cap(label + "-main-menu")
        # A rendered menu alone is insufficient: actually open and use it.
        session.tab(4)
        caption = "Text Language" if active in ("en", "inu") else ui.catalog["Text Language"][active]
        assert session.state.get("config", {}).get("pc_text", {}).get("60") == caption, session.state
        session.cap(label + "-config-responding")
        session.key(16)
        session.answer(True)
        session.send("wait", seconds=.5)
        assert not session.state.get("config"), session.state

    try:
        session.send("skip_startup")
        wait_page(0xb0)
        original_voice = voice()
        cycle("unchanged-" + active, "keyboard")
        for index, target in enumerate(args.languages.split(",")):
            session.tab(4)
            choice = ["en", "fr", "de", "it", "es", "inu"].index(target)
            session.point(760 + 160 * choice, 510, True)
            session.key(32)
            session.answer(True)
            session.send("wait", seconds=.5)
            assert saved()["TextLanguage"] == target
            active = target
            method = ("keyboard", "right_mouse", "controller")[index % 3]
            cycle(target, method)
            assert voice() == original_voice
            report["languages"].append(dict(language=target, back_method=method, config_responds=True))
            print("PASS:", target, "changed, title returned, Config responds", flush=True)
        # Repeat with cached font variants after every new locale has been used.
        cycle("repeat-final-language", "keyboard")
        report.update(passed=True, exe_sha256=hashlib.sha256((session.folder / "Catherine.exe").read_bytes()).hexdigest(),
                      repeated_return=True, voice_language_unchanged=True)
    finally:
        report["last_state"] = session.state
        report["captures"] = session.rows
        (session.folder / "language-title-result.json").write_text(json.dumps(report, indent=2), encoding="utf-8")
        session.close()


if __name__ == "__main__":
    main()
