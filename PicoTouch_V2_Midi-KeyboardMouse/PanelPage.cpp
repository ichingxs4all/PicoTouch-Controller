// Made by tools/embed_panel.py from control-panel/index.html. Do not edit:
// change the page there and run the script again.

#include "PanelPage.h"

const char panelPage[] = R"PANEL(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>PicoTouch control panel</title>
<style>
  :root {
    color-scheme: light dark;
    --page: #eef0ec; --panel: #fbfcfa; --ink: #18211c; --muted: #566159;
    --line: #cdd3cc; --control: #6e7a71; --accent: #1d5a3f; --on-accent: #fff;
    --notice: #f6e6d3; --notice-ink: #5a3410;
    --board: #164a35; --board-ink: #e4eee7; --board-muted: #a9c4b5;
    --copper: #d98f58; --tin: #ccd4d6; --pad-ink: #1c1a17; --lit: #fff3b8;
    --mono: ui-monospace, "SF Mono", "Cascadia Mono", Consolas, monospace;
  }
  @media (prefers-color-scheme: dark) {
    :root {
      --page: #111613; --panel: #1a211d; --ink: #e6ebe7; --muted: #a0aca4;
      --line: #354039; --control: #86938a; --accent: #7cc7a0; --on-accent: #0d1a13;
      --notice: #3d2c1a; --notice-ink: #f5d9ba; --board: #123c2b;
    }
  }
  * { box-sizing: border-box; }
  [hidden] { display: none !important; }
  body { margin: 0; background: var(--page); color: var(--ink); font: 16px/1.45 system-ui, sans-serif; }
  .wrap { max-width: 1120px; margin: 0 auto; padding: 24px 20px 48px; }
  header { display: flex; flex-wrap: wrap; gap: 12px 24px; align-items: center; justify-content: space-between; margin-bottom: 16px; }
  h1 { font-size: 24px; line-height: 1.2; margin: 0; letter-spacing: -0.01em; }
  h2 { font-size: 17px; margin: 0 0 4px; }
  p { margin: 0; }
  .connection { display: flex; flex-wrap: wrap; gap: 8px 12px; align-items: center; }
  .status { font-size: 14px; color: var(--muted); }

  button, select, input[type=number] { font: inherit; color: inherit; min-height: 40px; border: 1px solid var(--control); border-radius: 6px; background: var(--panel); padding: 6px 12px; max-width: 100%; }
  button { cursor: pointer; }
  button:hover:not(:disabled) { border-color: var(--ink); }
  button.primary { background: var(--accent); color: var(--on-accent); border-color: var(--accent); font-weight: 600; }
  button:disabled, input:disabled { opacity: .5; cursor: not-allowed; }
  input[type=number] { width: 84px; font-variant-numeric: tabular-nums; }
  input[type=range] { width: 100%; height: 28px; margin: 0; accent-color: var(--accent); }
  :focus-visible { outline: 3px solid var(--accent); outline-offset: 2px; }

  .notice { background: var(--notice); color: var(--notice-ink); border-radius: 8px; padding: 12px 16px; margin-bottom: 16px; display: flex; flex-wrap: wrap; gap: 12px 20px; align-items: center; justify-content: space-between; }
  .notice p { flex: 1 1 360px; max-width: 75ch; }

  .board { background: var(--board); color: var(--board-ink); border-radius: 10px; padding: 16px 20px 20px; margin-bottom: 20px; }
  .board-top { display: flex; flex-wrap: wrap; gap: 10px 24px; justify-content: space-between; align-items: center; margin-bottom: 14px; }
  .legend { display: flex; flex-wrap: wrap; gap: 4px 18px; font-size: 14px; }
  .swatch { display: inline-block; width: 12px; height: 12px; border-radius: 3px; margin-right: 6px; vertical-align: -1px; background: var(--copper); }
  .swatch.b { background: var(--tin); }
  .pads { list-style: none; margin: 0; padding: 0; display: grid; grid-template-columns: repeat(21, minmax(0, 1fr)); gap: 6px; }
  .pad, .pad:disabled { width: 100%; background: var(--copper); color: var(--pad-ink); border: 0; border-radius: 6px; min-height: 92px; padding: 8px 2px; display: flex; flex-direction: column; align-items: center; justify-content: space-between; font: 12px/1.2 var(--mono); opacity: 1; cursor: default; }
  .pad:enabled { cursor: pointer; }
  .pad[aria-pressed=true], .pad:focus-visible { outline: 3px solid var(--lit); outline-offset: 2px; }
  .pad.b { background: var(--tin); }
  .pad.muted { background: transparent; color: var(--board-muted); box-shadow: inset 0 0 0 1px var(--board-muted); }
  .pad.lit { background: var(--lit); color: var(--pad-ink); }
  .pad strong { font-size: 15px; max-width: 100%; text-align: center; overflow-wrap: anywhere; }
  .pad strong.long { font: 600 11px/1.25 system-ui, sans-serif; }
  .visually-hidden { position: absolute; width: 1px; height: 1px; overflow: hidden; clip-path: inset(50%); }
  .key-editor { margin-top: 16px; display: flex; flex-wrap: wrap; gap: 8px 12px; align-items: center; }
  .key-editor select, .key-editor button { background: transparent; border-color: var(--board-muted); }
  .key-editor option, .key-editor optgroup { color: var(--ink); background: var(--panel); }
  .key-editor button:hover:not(:disabled) { border-color: var(--board-ink); }
  .board :focus-visible { outline-color: var(--lit); }
  .board-note { margin-top: 12px; font-size: 14px; color: var(--board-muted); }

  .groups { display: grid; grid-template-columns: repeat(auto-fit, minmax(min(100%, 330px), 1fr)); gap: 16px; align-items: start; }
  .group { background: var(--panel); border: 1px solid var(--line); border-radius: 10px; padding: 16px 18px 6px; min-width: 0; }
  .row { padding: 12px 0; border-top: 1px solid var(--line); }
  .group h2 + .row, #knobs .row:first-child { border-top: 0; }
  .line { display: flex; gap: 12px; align-items: center; justify-content: space-between; min-height: 40px; }
  .line > label:first-child, .line > .name { font-weight: 550; }
  .hint { font-size: 14px; color: var(--muted); margin-top: 2px; }
  .hint:empty { display: none; }
  .pair { display: flex; gap: 12px; align-items: center; }
  .switch { appearance: none; flex: none; width: 46px; height: 26px; margin: 0; border-radius: 13px; border: 1px solid var(--control); background: var(--page); position: relative; cursor: pointer; }
  .switch::after { content: ""; position: absolute; top: 3px; left: 3px; width: 18px; height: 18px; border-radius: 50%; background: var(--control); transition: transform .12s; }
  .switch:checked { background: var(--accent); border-color: var(--accent); }
  .switch:checked::after { transform: translateX(20px); background: var(--on-accent); }
  .wide { grid-column: 1 / -1; }
  fieldset.groups { border: 0; margin: 0; padding: 0; min-width: 0; }
  .presets { display: flex; flex-wrap: wrap; gap: 12px 24px; align-items: center; padding: 14px 18px; margin-bottom: 16px; }
  .presets h2 { margin: 0; }
  .slots { border: 0; margin: 0; padding: 0; display: flex; flex-wrap: wrap; gap: 6px; }
  .slots label { position: relative; width: 44px; height: 44px; display: grid; place-items: center; border: 1px dashed var(--control); border-radius: 6px; color: var(--muted); font-variant-numeric: tabular-nums; }
  .slots label.filled { border-style: solid; color: var(--ink); font-weight: 600; background: var(--page); }
  .slots label.active::after { content: ""; position: absolute; bottom: 5px; width: 16px; height: 3px; border-radius: 2px; background: currentColor; }
  .slots label:has(:checked) { background: var(--accent); border-color: var(--accent); color: var(--on-accent); }
  .slots label:has(:focus-visible) { outline: 3px solid var(--accent); outline-offset: 2px; }
  .slots input { position: absolute; opacity: 0; inset: 0; width: 100%; height: 100%; margin: 0; cursor: pointer; }
  .slots:disabled label { opacity: .5; }
  .slots:disabled input { cursor: not-allowed; }
  .computer { padding: 14px 18px; margin-bottom: 16px; }
  .modes, .mode-options { border: 0; margin: 0; padding: 0; min-width: 0; display: grid; grid-template-columns: repeat(auto-fit, minmax(min(100%, 300px), 1fr)); gap: 12px; }
  .modes { margin: 10px 0; }
  .mode { display: flex; gap: 12px; align-items: center; justify-content: space-between; border: 1px solid var(--line); border-radius: 8px; padding: 12px 14px; cursor: pointer; }
  .mode:has(:checked) { border-color: var(--accent); box-shadow: inset 0 0 0 1px var(--accent); }
  .mode strong { display: block; }
  .mode .hint { display: block; margin: 0; }
  .mode-options { margin-top: 12px; border-top: 1px solid var(--line); gap: 0 24px; }
  .mode-options .row { border-top: 0; }
  .preset-actions { display: flex; flex-wrap: wrap; gap: 8px; }
  .presets .hint { flex: 1 0 100%; margin: 0; }
  #factory { margin-left: auto; }
  .activity { columns: 300px; margin: 0; padding: 0 0 10px; list-style: none; font: 13px/1.6 var(--mono); color: var(--muted); overflow-wrap: anywhere; }

  @media (max-width: 860px) {
    .pads { grid-template-columns: repeat(7, minmax(0, 1fr)); }
    .pad, .pad:disabled { min-height: 76px; }
  }
  @media (prefers-reduced-motion: reduce) { .switch::after { transition: none; } }
</style>
</head>
<body>
<div class="wrap">
  <header>
    <h1>PicoTouch control panel</h1>
    <div class="connection">
      <span class="status" id="status" role="status">Not connected</span>
      <select id="port" aria-label="MIDI device" hidden></select>
      <button id="connect" class="primary">Connect</button>
    </div>
  </header>

  <div class="notice" id="notice" hidden><p id="noticeText"></p></div>

  <section class="group presets" aria-labelledby="gPresets">
    <h2 id="gPresets">Presets</h2>
    <fieldset class="slots" id="slots"><legend class="visually-hidden">Preset</legend></fieldset>
    <div class="preset-actions">
      <button id="load">Load</button>
      <button id="save">Save</button>
    </div>
    <button id="factory">Factory default</button>
    <p class="hint" id="presetHint" role="status"></p>
  </section>

  <section class="group computer" aria-labelledby="gComputer">
    <h2 id="gComputer">Keyboard and mouse</h2>
    <fieldset class="modes" id="modes">
      <legend class="visually-hidden">What the pads do</legend>
      <label class="mode"><span><strong>Keyboard</strong><span class="hint">Pads type keys on this computer.</span></span>
        <input type="checkbox" role="switch" class="switch" id="keyboardOn"></label>
      <label class="mode"><span><strong>Mouse</strong><span class="hint">Pads and knobs move the pointer, click and scroll.</span></span>
        <input type="checkbox" role="switch" class="switch" id="mouseOn"></label>
    </fieldset>
    <p class="hint" id="modeHint" role="status"></p>
    <fieldset class="mode-options" id="modeOptions" hidden>
      <legend class="visually-hidden">Options</legend>
      <div class="row">
        <div class="line"><label for="alsoMidi">Keep sending MIDI too</label><input type="checkbox" role="switch" class="switch" id="alsoMidi"></div>
      </div>
      <div class="row mouse-only">
        <div class="line"><label for="pointerPots">Knobs move the pointer</label><input type="checkbox" role="switch" class="switch" id="pointerPots"></div>
        <p class="hint">Knobs 1 to 3 control left and right, up and down, and scroll.</p>
      </div>
      <div class="row mouse-only">
        <div class="line"><label for="pointerSpeed">Pointer speed</label><input type="number" id="pointerSpeed" min="1" max="127"></div>
        <input type="range" id="pointerSpeedRange" min="1" max="127" aria-label="Pointer speed">
      </div>
    </fieldset>
  </section>

  <section class="board" aria-labelledby="padsTitle">
    <div class="board-top">
      <h2 id="padsTitle"></h2>
      <div class="legend" id="legend">
        <span><span class="swatch"></span>A: channel <span id="legendA"></span></span>
        <span><span class="swatch b"></span>B: channel <span id="legendB"></span></span>
      </div>
    </div>
    <ol class="pads" id="pads"></ol>
    <div class="key-editor" id="keyEditor" hidden>
      <label for="keySelect" id="keyLabel"></label>
      <select id="keySelect"></select>
      <button id="keyCapture">Press a key</button>
    </div>
    <p class="board-note" id="padNote"></p>
  </section>

  <main>
  <fieldset class="groups" id="controls">
    <legend class="visually-hidden">Settings</legend>
    <section class="group" aria-labelledby="gNotes">
      <h2 id="gNotes">Notes</h2>
      <div class="row"><div class="line"><label for="notes">Send notes</label><input type="checkbox" role="switch" class="switch" id="notes"></div></div>
      <div class="row"><div class="line"><label for="scale">Scale</label>
        <select id="scale"></select></div></div>
      <div class="row">
        <div class="line"><label for="transpose">Transpose</label><input type="number" id="transpose" min="0" max="106"></div>
        <input type="range" id="transposeRange" min="0" max="106" aria-label="Transpose">
        <p class="hint" id="transposeHint"></p>
      </div>
    </section>

    <section class="group" aria-labelledby="gChannels">
      <h2 id="gChannels">Channels and split</h2>
      <div class="row"><div class="line"><label for="channelA">Channel A</label><select id="channelA"></select></div></div>
      <div class="row"><div class="line"><label for="channelB">Channel B</label><select id="channelB"></select></div></div>
      <div class="row">
        <div class="line"><label for="split">Split point</label><input type="number" id="split" min="0" max="127"></div>
        <input type="range" id="splitRange" min="0" max="127" aria-label="Split point">
        <p class="hint" id="splitHint"></p>
      </div>
    </section>

    <section class="group" aria-labelledby="gTouch">
      <h2 id="gTouch">Touch pressure</h2>
      <div class="row"><div class="line"><label for="aftertouch">Send aftertouch</label><input type="checkbox" role="switch" class="switch" id="aftertouch"></div></div>
      <div class="row">
        <div class="line"><label for="touchOn">Send as control change</label><input type="checkbox" role="switch" class="switch" id="touchOn"></div>
        <div class="line"><label for="touchCc">CC number</label><input type="number" id="touchCc" min="1" max="127"></div>
        <p class="hint" id="touchHint"></p>
      </div>
    </section>

    <section class="group" aria-labelledby="gKnobs">
      <h2 id="gKnobs">Knobs</h2>
      <div id="knobs"></div>
    </section>

    <section class="group" aria-labelledby="gDevice">
      <h2 id="gDevice">Device</h2>
      <div class="row">
        <div class="line"><span class="name">Touch calibration</span><button id="recalibrate" disabled>Recalibrate</button></div>
        <p class="hint" id="calHint">Keep your hands off the pads while it runs.</p>
      </div>
      <div class="row">
        <div class="line"><label for="thru">MIDI thru</label><input type="checkbox" role="switch" class="switch" id="thru"></div>
        <p class="hint">Copies serial MIDI in to serial MIDI out.</p>
      </div>
      <div class="row">
        <div class="line"><label for="debug">Debug messages</label><input type="checkbox" role="switch" class="switch" id="debug"></div>
        <p class="hint">Prints to the Arduino serial monitor.</p>
      </div>
    </section>

    <section class="group wide" aria-labelledby="gActivity">
      <h2 id="gActivity">Activity</h2>
      <ul class="activity" id="activity"><li>Nothing sent or received yet.</li></ul>
    </section>
  </fieldset>
  </main>

</div>

<script>
"use strict";

// Settings go to the firmware as control changes on this channel (see MIDI.ino).
const CONTROL_CHANNEL = 16;
const CC = {
  debug: 13, split: 14, channelB: 15, scale: 16, transpose: 17, channelA: 18,
  recalibrate: 19, thru: 20, knobs: [21, 22, 23], aftertouch: 24,
  touchOn: 25, notes: 26, touchCc: 27, mode: 28, alsoMidi: 29, pointerSpeed: 30, pointerPots: 31,
  report: 32, save: 35, load: 36, factory: 37, filled: [38, 39], firstKey: 40,
};
// The firmware refuses keyboard and mouse mode, and saving a preset, unless these come right before.
// That way no other MIDI message can switch the mode or overwrite a preset by accident.
const UNLOCK = [[33, 80], [34, 84]];
const CC_NAMES = {
  13: "Debug", 14: "Split", 15: "Channel B", 16: "Scale", 17: "Transpose", 18: "Channel A",
  19: "Recalibrate", 20: "MIDI thru", 21: "Knob 1 CC", 22: "Knob 2 CC", 23: "Knob 3 CC",
  24: "Aftertouch", 25: "Touch CC", 26: "Notes", 27: "Touch CC number",
  28: "Pad mode", 29: "Keep sending MIDI", 30: "Pointer speed", 31: "Knobs move pointer", 32: "Settings request",
  33: "Unlock", 34: "Unlock",
  35: "Save preset", 36: "Load preset", 37: "Factory default",
};

const PAD_COUNT = 21;
const PRESET_COUNT = 8;
for (let i = 0; i < PAD_COUNT; i++) CC_NAMES[CC.firstKey + i] = `Pad ${i + 1} key`;

// Copied from Scales.ino so the preview shows the notes the firmware will play.
// Each scale has a name and the semitones above its root. The position in the list is the CC value.
const SCALES = [
  ["Chromatic", [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11]],
  ["Pentatonic (black keys)", [1, 3, 6, 8, 10]],
  ["Major", [0, 2, 4, 5, 7, 9, 11]],
  ["Minor", [0, 2, 3, 5, 7, 8, 10]],
  ["Harmonic Minor", [0, 2, 3, 5, 7, 8, 11]],
  ["Penta Major", [0, 2, 4, 7, 9]],
  ["Penta Minor", [0, 3, 5, 7, 10]],
  ["Hirajoshi", [0, 2, 3, 7, 8]],
  ["Insen", [0, 1, 5, 7, 10]],
  ["Iwato", [0, 1, 5, 6, 10]],
  ["Minyo", [0, 2, 5, 7, 9]],
  ["Fifths", [0, 7]],
  ["Triad Major", [0, 4, 7]],
  ["Triad Minor", [0, 3, 7]],
  ["Dorian", [0, 2, 3, 5, 7, 9, 10]],
  ["Phrygian", [0, 1, 3, 5, 7, 8, 10]],
  ["Lydian", [0, 2, 4, 6, 7, 9, 11]],
  ["Mixolydian", [0, 2, 4, 5, 7, 9, 10]],
  ["Aeolian", [0, 2, 3, 5, 7, 8, 10]],
  ["Locrian", [0, 1, 3, 5, 6, 8, 10]],
  ["Blues Minor", [0, 3, 5, 6, 7, 10]],
  ["Blues Major", [0, 2, 3, 4, 7, 9]],
  ["Romanian", [0, 2, 3, 6, 7, 9, 10]],
  ["Whole Tone", [0, 2, 4, 6, 8, 10]],
  ["Harmonics", [0, 4, 7, 10]],
  ["Hexany", [0, 4, 5, 7, 8]],
  ["Diminished", [0, 2, 3, 5, 6, 8, 9, 11]],
];
const BLACK_KEYS = 1;   // the original pentatonic, which uses this table instead of its semitones
const PENTATONIC = [0,1,3,6,8,10,13,15,18,20,22,25,27,30,32,34,37,39,42,44,46,49,51,54,56,58,61,63,66,68,70,73,75,78,80,82,85,87,90,92,94,97,99,102,104,106,109,111,114,116,118,121,123,126];

// The factory defaults. The panel shows these until the PicoTouch reports its own settings.
const DEFAULTS = {
  notes: true, scale: 1, transpose: 24, split: 127, channelA: 1, channelB: 2,
  aftertouch: false, touchOn: false, touchCc: 14, thru: true, debug: false,
  knob0On: false, knob0Cc: 10, knob1On: false, knob1Cc: 11, knob2On: false, knob2Cc: 12,
  alsoMidi: false, pointerSpeed: 40, pointerPots: true,
};
// Pads 1 to 21 type 1 to 9, 0, then A to K.
for (let i = 0; i < PAD_COUNT; i++) DEFAULTS[`key${i}`] = i < 10 ? 30 + i : i - 6;
const LIMITS = {
  scale: [0, SCALES.length - 1], transpose: [0, 106], split: [0, 127], channelA: [1, 15], channelB: [1, 15],
  touchCc: [1, 127], knob0Cc: [1, 127], knob1Cc: [1, 127], knob2Cc: [1, 127],
  pointerSpeed: [1, 127],
};

const NOTE_NAMES = ["C","C♯","D","D♯","E","F","F♯","G","G♯","A","A♯","B"];

// Keys by USB HID usage code: [code, name, the browser's name for the key, short name for the pad].
const KEYS = [
  ...Array.from("ABCDEFGHIJKLMNOPQRSTUVWXYZ", (c, i) => [4 + i, c, `Key${c}`]),
  ...Array.from("1234567890", (c, i) => [30 + i, c, `Digit${c}`]),
  [40, "Enter", "Enter"], [41, "Escape", "Escape", "Esc"], [42, "Backspace", "Backspace", "Bksp"],
  [43, "Tab", "Tab"], [44, "Space", "Space"], [45, "-", "Minus"], [46, "=", "Equal"],
  [47, "[", "BracketLeft"], [48, "]", "BracketRight"], [49, "\\", "Backslash"], [50, "Non-US #", "", "#"],
  [51, ";", "Semicolon"], [52, "'", "Quote"], [53, "`", "Backquote"], [54, ",", "Comma"],
  [55, ".", "Period"], [56, "/", "Slash"], [57, "Caps Lock", "CapsLock", "Caps"],
  ...Array.from({ length: 12 }, (_, i) => [58 + i, `F${i + 1}`, `F${i + 1}`]),
  [70, "Print Screen", "PrintScreen", "PrtSc"], [71, "Scroll Lock", "ScrollLock", "ScrLk"], [72, "Pause", "Pause"],
  [73, "Insert", "Insert", "Ins"], [74, "Home", "Home"], [75, "Page Up", "PageUp", "PgUp"],
  [76, "Delete", "Delete", "Del"], [77, "End", "End"], [78, "Page Down", "PageDown", "PgDn"],
  [79, "Right arrow", "ArrowRight", "→"], [80, "Left arrow", "ArrowLeft", "←"],
  [81, "Down arrow", "ArrowDown", "↓"], [82, "Up arrow", "ArrowUp", "↑"],
  [83, "Num Lock", "NumLock", "NumLk"], [84, "Numpad /", "NumpadDivide", "Num /"],
  [85, "Numpad *", "NumpadMultiply", "Num *"], [86, "Numpad -", "NumpadSubtract", "Num -"],
  [87, "Numpad +", "NumpadAdd", "Num +"], [88, "Numpad Enter", "NumpadEnter", "Num Ent"],
  ...Array.from("1234567890", (c, i) => [89 + i, `Numpad ${c}`, `Numpad${c}`, `Num ${c}`]),
  [99, "Numpad .", "NumpadDecimal", "Num ."], [100, "Extra key by left Shift", "IntlBackslash", "Extra"],
  [101, "Menu", "ContextMenu"], [102, "Power", ""], [103, "Numpad =", "NumpadEqual", "Num ="],
  ...Array.from({ length: 12 }, (_, i) => [104 + i, `F${i + 13}`, `F${i + 13}`]),
  [120, "Left Ctrl", "ControlLeft", "L Ctrl"], [121, "Left Shift", "ShiftLeft", "L Shift"],
  [122, "Left Alt", "AltLeft", "L Alt"], [123, "Left Win / Cmd", "MetaLeft", "L Win"],
  [124, "Right Ctrl", "ControlRight", "R Ctrl"], [125, "Right Shift", "ShiftRight", "R Shift"],
  [126, "Right Alt", "AltRight", "R Alt"], [127, "Right Win / Cmd", "MetaRight", "R Win"],
].map(([usage, name, code, short]) => ({ usage, name, code, short: short || name }));
const keyByUsage = new Map(KEYS.map((k) => [k.usage, k]));
const keyByCode = new Map(KEYS.filter((k) => k.code).map((k) => [k.code, k]));

const MODE_NAMES = ["MIDI", "keyboard", "mouse"];
// What each pad does in mouse mode. Pads 16 to 21 do nothing.
const MOUSE_PADS = ["Left click", "Right click", "Mid click", "Back", "Next", "Slow", "Fast",
  "Move ←", "Move ↓", "Move ↑", "Move →", "Scroll ↑", "Scroll ↓", "Scroll ←", "Scroll →", "", "", "", "", "", ""];

const SEND_GAP_MS = 30;          // the firmware pauses 10 ms for every message it handles
const CALIBRATION_MS = 1500;     // it stops reading MIDI for about a second while calibrating
const REPORT_TIMEOUT_MS = 8000;  // the firmware needs over 3 seconds after power-up before it answers; the original one never does
const SAVE_MS = 400;             // writing to flash can pause it for a few tenths of a second
const PORT_KEY = "picotouch-port";

const $ = (id) => document.getElementById(id);
const settings = { ...DEFAULTS };
let midi = null, output = null, input = null;
let queue = [], timer = null, calibrating = false;
let report = null, reportTimer = null;     // values collected while the PicoTouch reports its settings
let reportOutdated = false;                // a setting was sent while the report was coming in
let ready = false;                         // the PicoTouch has reported its settings, or can't
// 0 MIDI, 1 keyboard, 2 mouse. Presets don't include it: the PicoTouch starts in MIDI mode, and
// only choosing a mode here may take it out of that. Connecting shows the mode it is in.
let mode = 0, requestedMode = null;
// Presets live on the PicoTouch. filled is null when its firmware has no presets, active is 0 for none.
let filled = null, active = 0, selectedPreset = 1;
let unsaved = false;                       // settings changed here since the last load, save or reset
let presetAction = null;                   // what was asked for, until the PicoTouch reports back
let confirmSave = false;
let selectedPad = 0, capturing = false;

// ---------- Settings ----------

function clamp(key, value) {
  const [min, max] = LIMITS[key];
  return Math.min(max, Math.max(min, Math.round(value)));
}

function store(key, value) {
  try { localStorage.setItem(key, value); } catch { /* storage blocked */ }
}

// Transpose counts steps of the table in the original pentatonic, so higher values would leave pads without a note.
function maxTranspose(scale) {
  return scale === BLACK_KEYS ? PENTATONIC.length - PAD_COUNT : LIMITS.transpose[1];
}

function messagesFor(key) {
  const s = settings, onOff = (v) => (v ? 1 : 0);
  const knob = /^knob(\d)/.exec(key);
  if (knob) {
    const n = Number(knob[1]);
    return [[CC.knobs[n], s[`knob${n}On`] ? s[`knob${n}Cc`] : 0]];
  }
  const padKey = /^key(\d+)/.exec(key);
  if (padKey) return [[CC.firstKey + Number(padKey[1]), s[key]]];
  if (key === "touchOn" || key === "touchCc") {
    // Setting the number also switches it on, so the on/off message has to come second.
    return [[CC.touchCc, s.touchCc], [CC.touchOn, onOff(s.touchOn)]];
  }
  return [[CC[key], typeof s[key] === "boolean" ? onOff(s[key]) : s[key]]];
}

function change(key, value) {
  const changed = [key];
  settings[key] = LIMITS[key] ? clamp(key, value) : value;
  const limit = maxTranspose(settings.scale);
  if (settings.transpose > limit) {
    settings.transpose = limit;
    if (key === "scale") changed.unshift("transpose");   // lower it before the scale switches
  }
  unsaved = true;
  render();
  if (output) for (const k of changed) for (const [cc, value] of messagesFor(k)) enqueue(cc, [[cc, value]]);
}

// The PicoTouch has one mode at a time, so switching one on switches the other off.
function setMode(value) {
  mode = requestedMode = value;
  confirmSave = false;
  render();
  if (!output) return;
  enqueue("mode", [...(mode === 0 ? [] : UNLOCK), [CC.mode, mode]]);
  requestReport();             // the PicoTouch may refuse, so show the mode it is really in
}

// ---------- Presets ----------

// The PicoTouch reports all its settings after each of these.
function runPresetAction(type, messages, wait) {
  presetAction = { type, preset: selectedPreset };
  unsaved = false;
  confirmSave = false;
  enqueue("preset", messages, { wait, sent: awaitReport });
  render();
  renderConnection();
}

function savePreset() {
  if (filled[selectedPreset - 1] && selectedPreset !== active && !confirmSave) {
    confirmSave = true;        // a second click overwrites it
    render();
    return;
  }
  runPresetAction("save", [...UNLOCK, [CC.save, selectedPreset]], SAVE_MS);
}

function loadPreset() { runPresetAction("load", [[CC.load, selectedPreset]], SAVE_MS); }
function factoryDefault() { runPresetAction("factory", [[CC.factory, 1]], SAVE_MS); }

// Returns what went wrong, or null.
function checkPresetAction() {
  if (!presetAction) return null;
  const { type, preset } = presetAction;
  presetAction = null;
  if (active === (type === "factory" ? 0 : preset)) return null;
  unsaved = true;
  return type === "save" ? `Preset ${preset} was not saved. Try saving again.`
    : type === "load" ? `Preset ${preset} was not loaded. Try loading it again.`
    : "The factory defaults were not restored. Try again.";
}

function renderPresets() {
  const usable = !!output && ready && filled !== null && !presetAction;
  const isFilled = !!filled?.[selectedPreset - 1];
  $("slots").disabled = !usable;
  document.querySelectorAll("#slots label").forEach((label, i) => {
    const input = label.firstElementChild, full = !!filled?.[i];
    label.classList.toggle("filled", full);
    label.classList.toggle("active", full && active === i + 1);
    input.checked = selectedPreset === i + 1;
    input.setAttribute("aria-label", `Preset ${i + 1}${full ? "" : ", empty"}${full && active === i + 1 ? ", in use" : ""}`);
  });
  $("load").disabled = !usable || !isFilled;
  $("load").textContent = `Load preset ${selectedPreset}`;
  $("save").disabled = !usable;
  $("save").textContent = confirmSave ? `Overwrite preset ${selectedPreset}?` : `Save to preset ${selectedPreset}`;
  $("factory").disabled = !usable;
  $("presetHint").textContent =
    !output ? "Presets are stored on the PicoTouch. Connect it to use them."
    : !ready ? ""
    : !filled ? "This PicoTouch firmware has no presets. Load the latest firmware to use them."
    : presetAction ? "Waiting for the PicoTouch…"
    : unsaved ? "You have unsaved changes. They are lost when the PicoTouch loses power, unless you save them to a preset."
    : active ? `Preset ${active} is in use. The PicoTouch starts with it, in MIDI mode. Dashed presets are empty.`
    : "No preset is in use. The PicoTouch starts with the factory defaults, in MIDI mode. Saved presets are kept. Dashed presets are empty.";
}

// ---------- Reading the settings back ----------

function requestReport() {
  clearTimeout(reportTimer);
  report = null;
  enqueue("report", [[CC.report, 1]], { sent: awaitReport });
  renderConnection();
}

function awaitReport() {
  clearTimeout(reportTimer);
  report = new Map();
  reportOutdated = false;
  reportTimer = setTimeout(reportMissing, REPORT_TIMEOUT_MS);
}

function reportMissing() {
  report = null;
  mode = 0;                    // firmware that does not answer has no other mode
  requestedMode = presetAction = null;
  showNotice(ready && filled
    ? "The PicoTouch stopped answering. Unplug it and plug it in again."
    : "The PicoTouch did not report its settings, so this panel may not match it. Load the latest firmware on it to see its settings and use presets, scales, and keyboard and mouse modes.");
  ready = true;
  render();
  renderConnection();
}

function finishReport() {
  clearTimeout(reportTimer);
  const values = report;
  report = null;
  if (reportOutdated || queue.length) return requestReport();   // settings changed meanwhile, so ask again
  Object.assign(settings, settingsFrom(values));
  mode = values.get(CC.mode) ?? 0;
  const [low, high] = CC.filled.map((cc) => values.get(cc));
  filled = low === undefined ? null : Array.from({ length: PRESET_COUNT }, (_, i) => !!((i < 4 ? low : high) >> (i % 4) & 1));
  active = filled ? values.get(CC.load) ?? 0 : 0;
  if (active && (!ready || presetAction)) selectedPreset = active;
  const modeRefused = requestedMode !== null && requestedMode !== mode;
  requestedMode = null;
  const problem = checkPresetAction()
    || (modeRefused ? `The PicoTouch did not switch and is in ${MODE_NAMES[mode]} mode. Try the switch again.` : null);
  if (problem) showNotice(problem); else hideNotice();
  ready = true;
  render();
  renderConnection();
}

function settingsFrom(values) {
  const result = { ...settings };
  for (const [cc, value] of values) {
    const knob = CC.knobs.indexOf(cc);
    if (knob >= 0) {
      // A knob that is off reports 0, so the panel keeps the number it had.
      result[`knob${knob}On`] = value > 0;
      if (value > 0) result[`knob${knob}Cc`] = value;
    } else if (cc === CC.touchCc) {
      if (value > 0) result.touchCc = value;
    } else if (cc >= CC.firstKey && cc < CC.firstKey + PAD_COUNT) {
      result[`key${cc - CC.firstKey}`] = value;
    } else {
      const key = Object.keys(DEFAULTS).find((k) => CC[k] === cc);
      if (key) result[key] = typeof DEFAULTS[key] === "boolean" ? value > 0 : LIMITS[key] ? clamp(key, value) : value;
    }
  }
  return result;
}

// ---------- Sending ----------

// Messages in one entry go out in order with nothing in between, which the unlock depends on.
function enqueue(key, messages, options = {}) {
  // Only the newest value matters, so a dragged slider doesn't build up a backlog.
  queue = queue.filter((e) => e.key !== key || e.started);
  queue.push({ key, messages: [...messages], ...options });
  if (!timer) pump();
}

function pump() {
  timer = null;
  if (!output) { queue = []; return; }
  const entry = queue[0];
  if (!entry) return;
  entry.started = true;
  const [cc, value] = entry.messages.shift();
  const last = entry.messages.length === 0;
  if (last) queue.shift();
  try {
    output.send([0xB0 | (CONTROL_CHANNEL - 1), cc, value]);
  } catch (err) {
    queue = [];
    showNotice(`The browser could not send to the PicoTouch (${err.message}). Unplug it and plug it in again.`);
    return;
  }
  if (report) reportOutdated = true;
  if (last) entry.sent?.();
  log("Sent", `${CC_NAMES[cc]} ${value}`, `tx${cc}`);
  timer = setTimeout(() => { if (last) entry.done?.(); pump(); }, (last && entry.wait) || SEND_GAP_MS);
}

function recalibrate() {
  calibrating = true;
  $("calHint").textContent = "Calibrating. Keep your hands off the pads.";
  renderConnection();
  // The firmware calibrates only when this value goes from 0 to 1.
  enqueue("recalibrate", [[CC.recalibrate, 0], [CC.recalibrate, 1]], { wait: CALIBRATION_MS, done: endCalibration });
}

function endCalibration() {
  if (!calibrating) return;
  calibrating = false;
  $("calHint").textContent = "Calibration was requested. Try the pads.";
  renderConnection();
}

// ---------- Connection ----------

async function connect() {
  if (!navigator.requestMIDIAccess) {
    showNotice(window.isSecureContext
      ? "This browser does not support MIDI. Open this page in Chrome or Edge."
      : "Browsers allow MIDI only on https pages, localhost or a file opened from your computer. Open this page one of those ways.");
    return;
  }
  $("connect").disabled = true;
  try {
    midi = await navigator.requestMIDIAccess();
    hideNotice();
    midi.onstatechange = refreshPorts;
    refreshPorts();
  } catch (err) {
    showNotice(err.name === "NotAllowedError" || err.name === "SecurityError"
      ? "MIDI access is blocked for this page. Allow MIDI devices in the browser's site settings, then connect again."
      : `The browser could not open MIDI (${err.message}). Close other MIDI programs and connect again.`);
  }
  $("connect").disabled = false;
}

const looksLikePico = (port) => /pico|rp2040|rp2350|tinyusb/i.test(`${port.name} ${port.manufacturer}`);

function refreshPorts() {
  const outputs = [...midi.outputs.values()].filter((p) => p.state === "connected");
  let savedName = null;
  try { savedName = localStorage.getItem(PORT_KEY); } catch { /* storage blocked */ }
  const pick = outputs.find((p) => p.id === output?.id)
    || outputs.find((p) => p.name === savedName) || outputs.find(looksLikePico) || null;

  const select = $("port");
  select.replaceChildren(new Option(outputs.length ? "Choose a device" : "No MIDI devices found", ""),
    ...outputs.map((p) => new Option(p.name || "Unnamed device", p.id)));
  select.value = pick ? pick.id : "";
  usePort(pick);
}

function usePort(port) {
  const isNew = port?.id !== output?.id;
  output = port;
  const inputs = midi ? [...midi.inputs.values()].filter((p) => p.state === "connected") : [];
  const nextInput = port ? inputs.find((p) => p.name === port.name) || inputs.find(looksLikePico) || null : null;
  if (nextInput !== input) {
    if (input) input.onmidimessage = null;
    input = nextInput;
    if (input) input.onmidimessage = receive;
  }
  if (isNew) {
    queue = [];
    if (calibrating) endCalibration();
    document.querySelectorAll(".pad.lit").forEach((p) => p.classList.remove("lit"));
    clearTimeout(reportTimer);
    report = requestedMode = presetAction = filled = null;
    ready = unsaved = confirmSave = false;
    mode = active = 0;
    Object.assign(settings, DEFAULTS);
    capturing = false;
    render();
    hideNotice();
    if (port) requestReport();
  }
  renderConnection();
}

function renderConnection() {
  const reading = report || queue.some((e) => e.key === "report");
  $("status").textContent = output ? (reading ? "Reading settings…" : "Connected") : midi ? "Plug in the PicoTouch or choose it here" : "Not connected";
  $("port").hidden = !midi;
  $("connect").hidden = !!midi;
  $("recalibrate").disabled = calibrating;
  $("controls").disabled = $("modes").disabled = $("modeOptions").disabled = !output || !ready;
  renderPresets();
}

function showNotice(text) {
  $("noticeText").textContent = text;
  $("notice").hidden = false;
}
function hideNotice() { $("notice").hidden = true; }

// ---------- Receiving ----------

function receive({ data }) {
  const type = data[0] & 0xF0, channel = (data[0] & 0x0F) + 1;
  if (data[0] >= 0xF0) return;
  if (type === 0xB0 && channel === CONTROL_CHANNEL) {
    // The MIDI library also returns what we send. The report comes after those copies, so its values win.
    const isEnd = data[1] === CC.report && data[2] === 0;
    if (report && isEnd) finishReport();
    else if (report) report.set(data[1], data[2]);
    else if (isEnd) requestReport();   // something else loaded a preset, so read the new settings
    return;
  }
  if (type === 0x90 || type === 0x80) {
    const on = type === 0x90 && data[2] > 0;
    padNotes().forEach((note, i) => { if (note === data[1]) pads[i].classList.toggle("lit", on); });
    log(on ? "Note on" : "Note off", `${noteName(data[1])} (${data[1]}), channel ${channel}`);
  } else if (type === 0xD0) {
    log("Aftertouch", `${data[1]}, channel ${channel}`, "aftertouch");
  } else if (type === 0xB0) {
    log(`CC ${data[1]}`, `${data[2]}, channel ${channel}`, `rx${data[1]}`);
  }
}

const entries = [];
function log(label, detail, group) {
  // Streams such as aftertouch update their own line instead of pushing everything else out.
  const found = group ? entries.findIndex((e) => e.group === group) : -1;
  if (found >= 0) entries.splice(found, 1);
  entries.unshift({ group, text: `${label}: ${detail}` });
  entries.length = Math.min(entries.length, 9);
  $("activity").replaceChildren(...entries.map((e) => Object.assign(document.createElement("li"), { textContent: e.text })));
}

// ---------- Display ----------

const noteName = (n) => n === null ? "–" : NOTE_NAMES[n % 12] + (Math.floor(n / 12) - 1);

// The note each pad plays, or null above the MIDI range. Same as padNote() in the firmware.
function padNotes({ scale, transpose } = settings) {
  const semitones = SCALES[scale][1];
  return Array.from({ length: PAD_COUNT }, (_, i) => {
    if (scale === BLACK_KEYS) return PENTATONIC[i + transpose] ?? null;
    const note = transpose + 12 * Math.floor(i / semitones.length) + semitones[i % semitones.length];
    return note <= 127 ? note : null;
  });
}

// Same as padChannel() in the firmware: notes above the split use channel B, and 127 is no split.
const isChannelB = (note, split = settings.split) => split < 127 && (note === null || note > split);

function reservedHint(cc) {
  return cc >= 120 ? "CC 120 to 127 are reserved for commands such as All Notes Off." : "";
}

function render() {
  const s = settings, limit = maxTranspose(s.scale);
  for (const key of Object.keys(DEFAULTS)) {
    const el = $(key);
    if (!el) continue;       // pad keys and the mode have their own controls
    if (el.type === "checkbox") el.checked = s[key]; else el.value = s[key];
  }
  for (const id of ["transpose", "transposeRange"]) $(id).max = limit;
  $("transposeRange").value = s.transpose;
  $("splitRange").value = s.split;
  $("transposeHint").textContent = s.scale === BLACK_KEYS
    ? `Counts steps of this scale, up to ${limit}. Pad 1 plays ${noteName(padNotes()[0])}.`
    : `Sets the root note. Pad 1 plays ${noteName(s.transpose)}.`;
  $("touchCc").disabled = !s.touchOn;
  $("touchHint").textContent = s.touchOn ? reservedHint(s.touchCc) : "";
  for (let n = 0; n < 3; n++) {
    $(`knob${n}Cc`).disabled = !s[`knob${n}On`];
    $(`knob${n}Hint`).textContent = s[`knob${n}On`] ? reservedHint(s[`knob${n}Cc`]) : "";
  }

  $("pointerSpeedRange").value = s.pointerSpeed;
  $("keyboardOn").checked = mode === 1;
  $("mouseOn").checked = mode === 2;
  $("modeOptions").hidden = mode === 0;
  document.querySelectorAll(".mouse-only").forEach((el) => { el.hidden = mode !== 2; });
  $("modeHint").textContent = !output ? "Connect the PicoTouch to switch these on."
    : !ready ? ""
    : requestedMode !== null ? "Switching…"
    : mode === 0 ? "Both are off, so the pads play MIDI."
    : `${mode === 1 ? "Keyboard" : "Mouse"} is on. ` + (s.alsoMidi ? "The pads also send MIDI." : "The pads don't send MIDI until you switch it off.");
  $("padsTitle").textContent = `Touch pads: ${MODE_NAMES[mode]}`;

  const notes = padNotes(), sendsNotes = s.notes && (mode === 0 || s.alsoMidi);
  pads.forEach((pad, i) => {
    const note = notes[i], b = isChannelB(note), key = keyByUsage.get(s[`key${i}`]);
    const main = mode === 1 ? (key ? keyLabel(key, true) : "–") : mode === 2 ? MOUSE_PADS[i] : noteName(note);
    const detail = mode === 0 ? (note === null ? "" : b ? "B" : "A") : sendsNotes ? noteName(note) : "";
    pad.classList.toggle("b", b && sendsNotes);
    pad.classList.toggle("muted", mode === 0 ? !s.notes || note === null : mode === 1 ? !key : !main);
    pad.classList.remove("lit");
    pad.disabled = mode !== 1;
    if (mode === 1) pad.setAttribute("aria-pressed", i === selectedPad); else pad.removeAttribute("aria-pressed");
    pad.children[1].textContent = main;
    pad.children[1].classList.toggle("long", main.length > 3);
    pad.children[2].textContent = detail;
  });

  $("keyEditor").hidden = mode !== 1;
  $("keyLabel").textContent = `Key for pad ${selectedPad + 1}`;
  $("keySelect").value = s[`key${selectedPad}`];
  $("keyCapture").textContent = capturing ? "Press the key now, or click to cancel" : "Press a key";

  const playing = notes.filter((n) => n !== null).length;
  const onA = notes.filter((n) => n !== null && !isChannelB(n)).length;
  const range = (from, to) => (from === to ? `Pad ${from}` : `Pads ${from} to ${to}`);
  $("splitHint").textContent = s.split === 127 ? "No split. All pads play on channel A."
    : `Notes above ${noteName(s.split)} play on channel B: ` + (onA === playing ? "no pads at the moment."
      : onA === 0 ? "all pads." : `${range(onA + 1, playing).toLowerCase()}.`);
  $("legend").hidden = !sendsNotes;
  $("legendA").textContent = s.channelA;
  $("legendB").textContent = s.channelB;
  $("padNote").textContent = !output ? "Connect the PicoTouch to see and change its settings. The factory defaults are shown here."
    : mode === 1 ? "Click a pad to change its key. The pads type into whichever window is active."
    : mode === 2 ? "The pads move the pointer and click on this computer. Hold Slow or Fast to change the pointer speed. Next goes forward a page."
    : s.notes ? "Pads light up here when you touch them on a connected PicoTouch. C4 is note 60."
      + (playing < PAD_COUNT ? ` ${range(playing + 1, PAD_COUNT)}: too high for MIDI, so no note plays.` : "")
    : "Notes are off, so the pads send only touch pressure.";
  renderPresets();
}

// Letters and symbols follow the computer's keyboard layout where the browser can tell us.
let layout = null;
function keyLabel(key, short = false) {
  const local = layout?.get(key.code);
  return local && local.trim() ? local.toUpperCase() : short ? key.short : key.name;
}

function fillKeySelect() {
  $("keySelect").replaceChildren(new Option("None", 0), ...KEYS.map((k) => new Option(keyLabel(k), k.usage)));
}

function setCapturing(on) {
  capturing = on;
  render();
}

// ---------- Setup ----------

for (let n = 1; n <= PRESET_COUNT; n++) {
  const label = document.createElement("label");
  const input = Object.assign(document.createElement("input"), { type: "radio", name: "preset", value: n });
  input.addEventListener("change", () => { selectedPreset = n; confirmSave = false; renderPresets(); });
  label.append(input, String(n));
  $("slots").append(label);
}
const pads = [];
for (let i = 1; i <= PAD_COUNT; i++) {
  const li = document.createElement("li");
  const pad = document.createElement("button");
  pad.className = "pad";
  pad.addEventListener("click", () => { selectedPad = i - 1; setCapturing(false); });
  pads.push(pad);
  li.append(pad);
  pad.append(Object.assign(document.createElement("span"), { textContent: i }),
            document.createElement("strong"), document.createElement("span"));
  $("pads").append(li);
}
$("scale").append(...SCALES.map(([name], i) => new Option(name, i)));
for (const id of ["channelA", "channelB"]) for (let c = 1; c <= 15; c++) $(id).append(new Option(c, c));
$("knobs").innerHTML = [0, 1, 2].map((n) => `
  <div class="row">
    <div class="line"><label for="knob${n}On">Knob ${n + 1}</label>
      <span class="pair"><label for="knob${n}Cc">CC</label><input type="number" id="knob${n}Cc" min="1" max="127" aria-label="Knob ${n + 1} CC number">
      <input type="checkbox" role="switch" class="switch" id="knob${n}On"></span></div>
    <p class="hint" id="knob${n}Hint"></p>
  </div>`).join("");

for (const key of Object.keys(DEFAULTS)) {
  const el = $(key);
  if (!el) continue;
  el.addEventListener("change", () => {
    if (el.type === "checkbox") change(key, el.checked);
    else if (el.value === "") render();              // an emptied box goes back to its old value
    else change(key, Number(el.value));
  });
}
$("transposeRange").addEventListener("input", (e) => change("transpose", Number(e.target.value)));
$("splitRange").addEventListener("input", (e) => change("split", Number(e.target.value)));
$("pointerSpeedRange").addEventListener("input", (e) => change("pointerSpeed", Number(e.target.value)));
[["keyboardOn", 1], ["mouseOn", 2]].forEach(([id, value]) => $(id).addEventListener("change", (e) => {
  capturing = false;
  setMode(e.target.checked ? value : 0);
}));
$("keySelect").addEventListener("change", (e) => change(`key${selectedPad}`, Number(e.target.value)));
$("keyCapture").addEventListener("click", () => setCapturing(!capturing));
window.addEventListener("blur", () => { if (capturing) setCapturing(false); });
window.addEventListener("keydown", (e) => {
  const key = keyByCode.get(e.code);
  if (capturing) {
    e.preventDefault();
    if (!key || e.repeat) return;
    capturing = false;
    change(`key${selectedPad}`, key.usage);
  } else if (key && mode === 1) {
    pads.forEach((pad, i) => { if (settings[`key${i}`] === key.usage) pad.classList.add("lit"); });
  }
}, true);
window.addEventListener("keyup", (e) => {
  const key = keyByCode.get(e.code);
  if (key && mode === 1) pads.forEach((pad, i) => { if (settings[`key${i}`] === key.usage) pad.classList.remove("lit"); });
}, true);
$("connect").addEventListener("click", connect);
$("recalibrate").addEventListener("click", recalibrate);
$("load").addEventListener("click", loadPreset);
$("save").addEventListener("click", savePreset);
$("factory").addEventListener("click", factoryDefault);
$("port").addEventListener("change", (e) => {
  const port = midi.outputs.get(e.target.value) || null;
  if (port) store(PORT_KEY, port.name);
  usePort(port);
});

fillKeySelect();
render();
renderConnection();
navigator.keyboard?.getLayoutMap?.().then((map) => { layout = map; fillKeySelect(); render(); }).catch(() => {});
// Reconnect without a click when MIDI was already allowed for this page.
navigator.permissions?.query({ name: "midi" }).then((p) => { if (p.state === "granted") connect(); }).catch(() => {});
</script>
</body>
</html>
)PANEL";

const unsigned long panelPageSize = sizeof(panelPage) - 1;
