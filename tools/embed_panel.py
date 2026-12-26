#!/usr/bin/env python3
"""Copy the control panel page into the firmware, for the PicoTouch's USB drive.

Run this after every change to control-panel/index.html, then build the firmware.
With --check it changes nothing, and fails if the copy is out of date.
"""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PAGE = ROOT / "control-panel" / "index.html"
COPY = ROOT / "PicoTouch_V2_Midi-KeyboardMouse" / "PanelPage.cpp"

HEADER = """\
// Made by tools/embed_panel.py from control-panel/index.html. Do not edit:
// change the page there and run the script again.

#include "PanelPage.h"

const char panelPage[] = R"PANEL("""
FOOTER = ')PANEL";\n\nconst unsigned long panelPageSize = sizeof(panelPage) - 1;\n'


def main():
    page = PAGE.read_bytes().decode("utf-8")
    if ')PANEL"' in page or "\r" in page or "\0" in page:
        sys.exit("The page has text that can't be copied into the firmware as it is.")
    content = (HEADER + page + FOOTER).encode("utf-8")

    if "--check" in sys.argv[1:]:
        if not COPY.exists() or COPY.read_bytes() != content:
            sys.exit(f"{COPY.name} is out of date. Run: python3 tools/embed_panel.py")
        print(f"{COPY.name} is up to date.")
    else:
        COPY.write_bytes(content)
        print(f"Wrote {COPY.relative_to(ROOT)}, {len(page.encode('utf-8'))} bytes of page.")


if __name__ == "__main__":
    main()
