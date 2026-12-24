# Far Cry 3: button prompts (Any360 docs/GLYPHS.md, title adapter data)

Read from default.xex (image F:/FarCry3/FarCry3Rewrite/out/image/default_image.bin, base 0x82000000) and its
recompiled code. No game run backs this file yet: every item marked "to confirm" needs a capture.

## Dunia's controls and their names

sub_836051C0(out string r3, control id r4) turns a control id into the name a prompt texture is named after
(a jump table: ids 1-23, table of bytes at 0x82145B88, cases at 0x83605208). The `XboxControl` column is the
expected meaning (to confirm for Button3 and Button4, and for which of 1/2 is the trigger).

| id | name | XboxControl |
|---|---|---|
| 1 | Button1 | kA |
| 2 | Button2 | kB |
| 3 | Button3 | kX |
| 4 | Button4 | kY |
| 5 | ShoulderRight2 | kRt |
| 6 | ShoulderLeft2 | kLt |
| 7 | ShoulderLeft1 | kLb |
| 8 | ShoulderRight1 | kRb |
| 9 | PadUp | kUp |
| 10 | PadDown | kDown |
| 11 | PadLeft | kLeft |
| 12 | PadRight | kRight |
| 13 | ThumbstickLeft_Left | kLeftX (minus) |
| 14 | ThumbstickRight_Left | kRightX (minus) |
| 15 | ThumbstickLeft_Right | kLeftX (plus) |
| 16 | ThumbstickRight_Right | kRightX (plus) |
| 17 | ThumbstickLeft_Up | kLeftY (plus) |
| 18 | ThumbstickRight_Up | kRightY (plus) |
| 19 | ThumbstickLeft_Down | kLeftY (minus) |
| 20 | ThumbstickRight_Down | kRightY (minus) |
| 21 | (empty) | - |
| 22 | RightStickPress | kRs |
| 23 | LeftStickPress | kLs |

The image also has these names, not in that table: Pad, LeftStick, RightStick (whole-stick prompts), Start, Back,
Select. Where they are used is still to find.

## The prompt builders (mechanism C)

### 1. Text prompts: sub_82679A68

- Arguments:
  - r5: a button record;
  - r6: float[4]: [0] height and [1] width (each left out when equal to the constant at 0x82003C78), [2] vspace
    (an integer -5 instead, when the byte +0x16 of sub_8331FDD8()'s object is 0), [3] hspace;
  - r7: which name (0 = primary, 1 = alternate);
  - r8: an optional out string, set to the texture path `UI\Common\Textures\Buttons\platform\tx_<name>.xbt`.
- Returns a string with `<img src='UI\Common\Textures\Buttons\platform\tx_<name>.png' vspace='..' hspace='..'
  height='..' width='..'/>`, or ` !BUTTON MISSING! ` when the record has no name.
- The record (Dunia string objects: pointer, length at +4, characters at +0xC):
  - +0x10: primary name; +0x14: primary fallback, used when +0x10 is empty;
  - +0x18: alternate name; +0x1C: alternate fallback;
  - +0x24 (byte): the record takes part in the A/B swap.
- The game's own A/B swap: with r7 = 1, when sub_82A38DB8() is true (a setting, through the object at 0x83F1FA14)
  and the record's +0x24 byte is set, Button1 and Button2 trade places.
- Callers: sub_8268ADC8 (once), sub_8268AFA0 (twice: primary and alternate).
- Adapter: on entry, map the record's name through the table above to an `XboxControl`, ask the inverse binding for
  the control the player has bound, and pass that control's name. The wrapper writes a host-side name and gives the
  function's own code a guest string of its own; it never edits the record.
- The game's swap must be folded in, so that two swaps never cancel out. Either take the game's setting as part of
  the binding, or run with it off (read its address at the +0x24 test, sub_82A38DB8).

### 2. QTE prompts: sub_83606408 (and sub_835E67A8)

- The QTE object (+8) holds a control id. sub_836051C0 names it, and the builder formats `%s%s%s%s%s%s`:
  `<img src='` + `UI\Common\Textures\Buttons\platform\tx_QTE_` + name + `_Up` or `_Down` + `.png` +
  `' align='left' width='64' height='64' vspace='-2' hspace='-2'/>`.
- It then sets the result into the Scaleform movie (sub_83D19830).
- Adapter: map the id before sub_836051C0 runs, at these two callers only. sub_835E6640 and sub_83606198 call
  sub_836051C0 next to sub_83604BE8, which may be input setup. Read them before wrapping sub_836051C0 itself.

### 3. The texture loader: sub_833610A0

- r4 is a name. It formats `UI\Common\Textures\Buttons\platform\TX_%s.png`, turns the path into a resource id
  (sub_8240BBA8) and loads it through the resource manager at 0x83F13A80 (sub_8335BD00).
- The loaded texture resource is kept at r3 + 0x24.
- Where `platform` (0x82106464) becomes `xenon` (0x82103E04) is in sub_832F57A8 / sub_8330A2E0. This is the place to
  point a PlayStation family at the game's own PS3 art, if the archives hold it (to confirm: the summary's PS3 art
  has not been checked inside common.dat).

## Mechanism A fallback (glyph pages by address)

For the families the game has no art for (Switch, Steam Deck, keyboard and mouse), and for every family until
mechanism C exists in Any360.

- Each prompt is a texture of its own, `tx_<name>` / `tx_QTE_<name>_Up|_Down`: one page, one cell covering the whole
  texture, with the control from the table above.
- The adapter wraps sub_833610A0. After its own code, it reads the texture resource at r3 + 0x24, takes the resource's
  D3D texture and its base address, and adds the page to `SetGlyphPages` (any360/gfx/glyph_pages.h), keyed by the
  name in r4.
- Still to find in the decomp: the resource object's field that holds its D3DBaseTexture (the
  resource manager sub_8335BD00 and the texture class's vtable), and the texture's size.
  - Without them the page cannot be declared. The other route is the content hash of each tx_*.xbt from a capture.
  - The QTE textures may go through another loader; check whether sub_83606408's paths reach sub_833610A0.
- Cells: `GlyphCell{0, 0, width, height, user 0, control}`. A stick direction (ids 13-20) is drawn with
  `Form::kAsBound` on the axis's direction, and the whole-stick names (LeftStick, RightStick) with
  `Form::kWholeStick`.

## Checks once a run is allowed

- Captures side by side:
  - Xbox, default bindings: the game's own art, unchanged;
  - an A/B swap: Button1 shows B, and pressing B does the action;
  - a DualSense: the PS3 art, or A's cells;
  - a Switch pad: A's cells.
- Prompts to look at: the HUD action prompt, a QTE, the main menu legend.
- The cost: the texture cache's frame time with and without the pages.

## The adapter on mechanism C (src/prompts.h, src/prompts_bind.cpp; written 2026-12-23, not built yet)

Any360 0.1.1133 has the generic part (`any360/sys/input_prompts.h`, `any360/host/prompts.h`). Far Cry 3 binds two
of its functions:

- **QTE prompts: `sub_836051C0`** (r3 out string, r4 control id) is wrapped. The id is rewritten only when the call
  returns to one of the four sites that build a QTE image:
  - `0x83606458` in `sub_83606408`;
  - `0x835E681C`, `0x835E68CC` and `0x835E6994` in `sub_835E67A8`.

  The other two callers, `sub_835E6640` (return `0x835E668C`) and `sub_83606198` (`0x836061D0`), build the QTE's
  input action:
  - They turn the id into its name, then into the key `Qte_<name>`, which `sub_83CE4598` resolves.
  - `sub_83604BE8` turns the result back into an id (the inverse of `sub_836051C0`: name to id, 0 for none).
  - The record keeps both the asked id (+160) and the resolved one (+164); `sub_836049D8` then gives the original
    id's runtime handle.

  These two stay the title's: the input already goes through Any360's InputMapper. `sub_835E67A8` draws the id at
  +164, the one the game resolved, so Any360's choice sits on top of the game's own mapping.
- **Text prompts: `sub_82679A68`** (r5 an action record, r7 0 primary / 1 alternate) is wrapped. The record is the
  caller's own copy:
  - `sub_8268ADC8` and `sub_8268AFA0` look the action up with `sub_826894C0`, copy it with `sub_82665D10` into their
    frame, and destroy that copy with `sub_8266A668` after the call.
  - The wrapper reads the name holder at +0x10 or +0x18 (a pointer to the string: length at +4, characters at
    +12). It maps the name to its id and, when Any360 chooses another id, assigns that id's name literal with the
    title's own assignment (`sub_82341558(&holder, char*)`, the call the game's own A/B swap makes). Then the
    title's function runs.
  - The fallback holders (+0x14, +0x1C) are left as they are.
- **Ids and art.** Ids 1..23 are mapped to the Xbox pad's places (id 21 has no name). The name literals were
  recomputed from `sub_836051C0`'s cases. There is one art set, `xenon`, the folder the title resolves `platform`
  to.
  - Every pad family is in it (Xbox 360, Xbox One, generic, PS3-PS5, Switch, Steam Controller, Steam Deck): FC3 has
    no glyph pages yet, so Xbox art at the bound place is better than Xbox art at the place the game asked for.
    When mechanism A lands for FC3, the families with art of their own move out of the set.
  - Keyboard and mouse has no art: the title draws the id it asked for.
- **Rebuilds on a device change.** The QTE images are rebuilt by the game on every QTE state change: `sub_83606408`
  has 8 call sites, in 6 functions. The text prompts are built when the game fills a Flash text (callers such as
  `sub_825341D0`, `SetMashMultiQTE`), and Flash keeps that text until the next fill. A device change therefore
  shows at the game's next fill. No invalidation handler of the game's own is known yet. The build run counts the
  calls of `sub_8268ADC8` and `sub_836051C0` a frame to see how long a stale prompt can stay.
- **Still open.**
  - Button3 / Button4 = X / Y: `sub_836049D8` gives runtime handles, not a static mask, so this needs a capture.
  - The game's own swap in `sub_82679A68` (alternate holder, when `sub_82A38DB8` and record +0x24 are set) runs
    after the wrapper's change. With both on, the two swaps compose.
- **Test:** `farcry3_prompts_tests` (ctest), through the ABI. The bindings are called with the title's registers and
  return addresses, on guest memory at the title's addresses, with the title's functions replaced by recorders. The
  glyphs come from the host's own query with a bindings file that swaps A and B.
