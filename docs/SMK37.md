# AISLING on the SMK-37 Elite

**Status.** This is 1.13.1. It is 1.13 with the website's squares behind the pages, in each pack's colours, and a koto on the screen in the pieces that play one. Nothing in the sound has changed. Its identity is `SMK-37 Elite_3531131`. Under it is 1.13, the FM-1's 1.13 on the Elite: music from Addis Ababa beside the Irish, Turkish, Punjabi and Japanese, with the Vibes (a vibraphone, on the Lead and on the Sequence), the Tumbao (Sequence 2's congas, with a bass under them and a xylophone on the screen), two Ethiopian five-note scales, Bati and Anchihoye, and the Addis pack of eight pieces, which needs 1.13; and gnomes in the quilt. A test build of it was installed on one Elite with the Addis pack on 27 December 2026, with its own saved pieces checked before and after, and played one piece for half a minute with no dropouts. Its identity is `SMK-37 Elite_3531130`. Under it is 1.12, the FM-1's 1.12 on the Elite: Japanese music beside the Irish, Turkish and Punjabi, with the Koto and the Shamisen (the Sequence's voices), the Taiko (Sequence 2's festival drum, with its matsuri beat), two five-note scales, Miyako and Hirajoshi, and the Engawa pack of eight pieces, which needs 1.12. A test build of it was installed on one Elite with the Engawa pack on 23 December 2026, and played with no dropouts. Under it is 1.11.1: 1.11 with the kanun better to play by hand at a session, a key held on it trembling and a hand on the Sequence in front of its pattern; it is installed on one Elite. Under it is 1.11, the FM-1's 1.11 on the Elite: the Darbuka, the Dhol and the Tumbi, four Turkish modes, a bar of nine, just intonation, and the Bosphorus and Mela packs; K3 became PRESETS and K4 ALGORITHM, the other way round from before. It was installed on one Elite with the Mela pack by 21 December 2026, and led a session at SESH with two FM-1s that day. Under it is 1.10. It is 1.9.1 with the Elite as a session's mixer: when it leads at SESH its four faders are the other musicians' volumes and K1 is its own, each one a pint on the page; and the quilt comes up after twenty seconds untouched, where it was ten. It was installed on one Elite on 18 December 2026, from a computer, with its saved pieces checked before and after. Under it is 1.9.1, the FM-1's 1.9.1 on the Elite: a wind chime (the Atmosphere's Chimes, and the Wind Chimes sound pack, which needs 1.9.1); a Bouzouki that plays a triplet on the beat while a key is held at a session; and harp notes on the keys that ring on under the patterns. It was installed on one Elite on 12 December 2026, from a computer, with its saved pieces checked before and after. Under it is 1.9: SESH, devices that play together as a session band from the SESH page (https://sesh.stephen8n.com/), one leading and the others following its chords and beat as their own instruments (the Elite can take any seat); the bodhrán's groove, a reel's or a jig's (Sequence 2's Bodh Reel and Bodh Jig); and a softer Fiddle. It was installed on one Elite on 10 December 2026, from a computer, with its saved pieces checked before and after, and played in a session with two FM-1s on 11 December: following, and leading them. Under that is 1.8.2:

1.8.2 is the FM-1's 1.8.2 look on the Elite's screen: the harp on the main screen, its strings the layers' meters; torcs, a triskele, purple for Sequence 2, a more Celtic quilt. Only the look changed. It was installed on one Elite on 7 December 2026, from a computer: it started, reported its identity, and its screens were looked at. Under it is 1.8.1:

1.8.1 is the FM-1's AISLING 1.8 on the Elite's controls (section 2 has what 1.7 and 1.8 added, and
1.5, 1.6, 1.4 and 1.4.1 before them), with Screen on Setup as well and 1.3.2's shorter identity (section 8). 1.8's package was installed on one Elite on 3 December 2026, from a computer, over 1.6: it started, reported its identity and played with no dropouts, the saved pieces were the same bytes before and after, and the Elite still reported the Saints & Sinners pack installed. Its screens and RUN4's mode were not looked at then: nobody has yet recorded them on an Elite, and RUN4's mode has not been tried with RUN4. 1.8.1, the same with the pads' lights in the screen's four colours (orange, green, dark blue, white), was installed on that Elite the same day, over 1.8, with the saved pieces and the pack as they were; the lights' new colours were not recorded as looked at. 1.6 had been tested on that Elite by 26 November 2026, all OK. The keys,
buttons, knobs, pads, faders, lights, screen and sound were each checked by hand with 1.3.1, installed over M-VAVE's
V016 firmware in November 2026, played, taken off again with M-VAVE's own package, and installed again. Section 12 says
what was checked and what is still open. It is one unit's evidence, so take the backup in section 11 before a first
install.

The Elite has the FM-1's chip and its audio path, so AISLING's whole app runs on it as it is: the same engine, the same
eight pieces, the same pages and screen, saved the same way. What differs is the panel: 37 keys, more buttons, knobs
that turn without end, pads, faders and wheels. One switch, `AISLING_BOARD_SMK37`, puts a board layer for the Elite
under the FM-1's interfaces. Without it the same tree builds the FM-1's firmware exactly as before, to the byte.

It is for the **SMK-37 Elite** only, its layout read from M-VAVE's V016 firmware for it: not the SMK-37 Pro, and not
the MKE-P37.

The site for the Elite is [aisling.stephen8n.com/smk37](https://aisling.stephen8n.com/smk37/), with the
[controls](https://aisling.stephen8n.com/smk37/controls/) on a page of their own. The package is in the
[releases](https://github.com/stephencummins/smk37-aisling/releases/latest). Everything AISLING does is in the FM-1
version's [manual](https://aisling.stephen8n.com/manual/).

---

## Contents

1. What differs from the FM-1
2. The controls
3. Volume
4. The keys
5. The pads and the faders
6. The flash
7. The pins
8. Building
9. Testing
10. The simulator
11. Installing, and going back
12. Settled on an Elite, and still open
13. The files
14. Credits

---

## 1. What differs from the FM-1

| | FM-1 | SMK-37 Elite |
| --- | --- | --- |
| Keys | 27, lit | 37, unlit; AISLING plays the middle 27, F3 to G5 |
| MASTER | a pot | K1, a knob that turns without end: half volume at each power-on |
| Knobs | 7 more | K2 to K8, the same 7 jobs |
| Buttons | 14 | 14 doing the FM-1's jobs; FADER BANK, < and > work the pads and faders; KNOB BANK does nothing yet |
| Pads | none | 16: an effect each while held (section 5) |
| Faders | none | 4: the mix, or with FADER BANK the master actions |
| Wheels | none | pitch and mod, read but not used yet |
| MIDI in | USB and the TRS jack | USB only |
| Screen | 240×240 | the same picture, wired differently; the backlight always on |
| Calibration | the panel's | none: the Elite's buttons have fixed codes |
| Identity | `FM-1_353XXYYZZ` | `SMK-37 Elite_353XYZ` |

## 2. The controls

Each of the Elite's buttons does the job of an FM-1 button. The manual, the cheat sheet and the screen use the FM-1's
names; this is what they mean on the Elite:

| Elite | FM-1 |
| --- | --- |
| PATCH | HOME |
| SCALE | SEL |
| CHORD | ENV |
| NOTE REPEAT | LFO |
| PARA | EDIT |
| GLOBE | GLO |
| BT | SAVE |
| SEQ PLAY | PLAY |
| SEQ REC | REC |
| ARP, FX, SEQ | ARP, FX, SEQ |
| OCTAVE− and OCTAVE+ | OCT− and OCT+ |
| FADER BANK, <, > | the pads and faders (section 5) |
| KNOB BANK | nothing yet |
| K1 | MASTER |
| K2, K3, K4 | SELECT, PRESETS, ALGORITHM |
| K5 to K8 | K1 to K4 |

Two buttons held together work as on the FM-1, by their Elite names: OCTAVE− with OCTAVE+ for five seconds, for
instance, is the update mode. PARA has no light: the FM-1's EDIT has none either. The screen's hints still name the FM-1's buttons: TAP REC on the effects page means SEQ
REC.

The site's [controls page](https://aisling.stephen8n.com/smk37/controls/) has what each one does.

### What 1.7 and 1.8 added, on the Elite

Built and run in the Elite's simulator (section 10), and installed on one Elite (section 12).

| 1.6.1, 1.7, 1.8 | On the Elite |
| --- | --- |
| 1.8's screens: the colours and Fraunces, the dial while a knob turns, the Key and Chords pages on a keyboard, the Sequence pages as step bars, the REC grid, the quilt | The same picture. A pad or a fader moved is a touch, as a key is |
| 1.7's RUN4 controller mode: OCT− and OCT+ tapped together | OCTAVE− and OCTAVE+ tapped together; held five seconds they are still the update mode. The buttons go to RUN4 by their FM-1 jobs, K2 to K8 as the FM-1's seven knobs, K1 as MASTER, and the middle 27 keys as its notes. The keys have no lights, so RUN4's key lights have nowhere to show. The pads, faders, wheels, the four more buttons and the outer keys are not sent to RUN4. The FM-1's simulated RUN4 session passes in the Elite's simulator; not tried with RUN4 itself |
| 1.6.1's screen start-up (M-VAVE's voltages and gamma for the FM-1's panel) | Not on the Elite: its screen starts as it has since 1.3.1 (`lcd.c`). That table has not been on an Elite's panel |
| RAM | RUN4's state leaves 1,724 B of the RAM area spare, so the build's guard for the Elite is 1.5 KiB (2 KiB until 1.8). The stacks are elsewhere |

### What 1.5 and 1.6 added, on the Elite

| 1.5, 1.6 | On the Elite |
| --- | --- |
| Sound packs: eight more pieces, installed over USB | The same pack files. `python3 tools/fm1_link.py --port DUB-1 pack FILE.aispack` installs one, `pack remove` takes it off, `pack` alone says what is there. Saints & Sinners has been on one Elite |
| PRESETS, turned past the eighth piece, enters the pack | K3. Program changes 8 to 15 choose the pack's pieces, over USB |
| Screen: Auto, Dark or Light: the Journey page's KNOB 3 | K7 there, and Setup's K8: the same three |
| The Blues scale, the Lead's Slide, the Lead's rhythms in threes, Patch voices | The same engine and the same pages |
| The plugin, and pieces added one at a time on the Packs page | Made with the FM-1 in mind; not tried with an Elite as far as the record shows |
| The update screen | Not on the Elite: its update loader draws nothing |
| Where the pack is kept | Four more sectors of the stock presets, 0xC6000–0xC9FFF, after AISLING's first four (section 6); the unit's backup restores them |

### What 1.4 and 1.4.1 added, on the Elite

Each was read in the code and run in the Elite's simulator (section 10); 1.4.1 was then played and checked by hand on one Elite (16 November 2026), without a note of each row.

| 1.4, 1.4.1 | On the Elite |
| --- | --- |
| The journey's stay: SELECT on Setup | K2 on GLOBE's page. A pad, a fader moved and a knob thrown from a pad are each a touch, as a key is: the stay starts again |
| The Journey page: GLO a third time | GLOBE a third time; Piece, In set, Screen and Day are K5 to K8, and the stay is K2 there too |
| The day and the weather: the Journey page's KNOB 4 | K8 there. Its shower gives way to a pad holding the same effect, as to a key |
| An effect's CC is its amount (64 to 127) | The same, over USB (the Elite has no MIDI jack). A pad is a hand: its effect is full whatever a CC last said, and the flash shows no bar for it; the CC's amount is back when the pad is up |
| Screen, dark or light: the Journey page's KNOB 3 | K7 there, and Setup's K8 as well: the Elite's Setup has Screen where the FM-1's has Save |
| The main page's letters, numbers and dividers | The same picture |
| Setup's KNOB 4, Save | Not on the Elite: BT held saves (the FM-1's SAVE or GLO held; GLOBE held saves too) |

Not on the Elite, as before 1.4: a note or CC by a MIDI jack, the keys' lights (PERFORM's map is on the screen only),
and the outer ten keys, which stay silent. The wheels and KNOB BANK still do nothing. Two things to know with the
journey: the faders stay where they are when it changes the piece, so a fader takes the new piece's level only when
it is next moved (as when PRESETS changes it); and a knob thrown from a pad that is still held across the change goes
back, when the pad is let go, to where that master action was before the throw, not to the new piece's.

## 3. Volume

The FM-1's MASTER is a pot, which stays where it was left. The Elite's K1 turns without end, so AISLING keeps the level
itself. At each power-on it is half (−6 dB). One click of the knob moves it a
step, and 43 clicks take it from silence to full. The steps follow the same curve as the FM-1's pot, so the quiet end
has room. The level isn't saved.

## 4. The keys

The Elite's 37 keys run from C3 to C6. AISLING plays the middle 27, F3 to G5, which are the FM-1's 27: the white keys
give the Lead, and the black keys do what the FM-1's do. The five below them (C3 to E3) and the five above (G♯5 to
C6) are silent for now.

A key sounds near the bottom of its travel and stops when it is nearly back up. AISLING doesn't use velocity, as on
the FM-1.
The Elite's keys have no lights, so the FM-1's lit key for the note the Lead sounds has no place to show.

## 5. The pads and the faders

**The 16 pads** are PERFORM's sixteen effects, on any page, each on while its pad is down, and several together:

| | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Top row | Stutter | Half time | Gate | Roll | Repeat | Macalla | Tape stop | Reverse |
| Bottom row | Reverb | Shimmer | Freeze | Wash | Flange | Phaser | Drive | Crush |

- **Latch:** hold > and hit a pad, and its effect stays on; the same again lets it go. > is lit while any is latched.
- **Let go of everything:** tap <. It also learns the pads' resting levels again, which frees one that has stuck.
- **A throw:** with a pad down, turn K5, K6, K7 or K8 for Filter, Wet, Energy or Duck. They go back to where they were
  when the last pad is up.

- **Their lights:** each pad glows in its group's
  colour, the screen's four: orange for the rhythm effects (Stutter to Roll), green for the echoes (Repeat to Reverse), dark blue for
  the space (Reverb to Wash) and white for the colour (Flange to Crush). (Until 1.8.1 they were orange, sea green, heather and yellow.) A pad is bright while it is held and beats
  while it is latched. They are dark while the instrument sleeps.

**The 4 faders** are the mix, left to right: the Drone, the Sequence, Sequence 2 and the Lead. FADER BANK (lit) makes
them the master actions instead: Filter, Wet, Energy and Duck. A fader does nothing until it is moved, so a piece's own
mix holds, and the screen names what it sets. The Atmosphere is on no fader: it is on the MIX page. The mix is saved
with the piece. Filter, Wet, Energy and Duck are not, on either bank or knob: they start in the middle each time the
instrument is switched on.

**Leading a session (SESH).** With the Elite seated as the lead on the SESH page, the page tells it how many
musicians sit with it, and the faders become their volumes: the first fader the leftmost of them in the page's pub, and so on to the right, up to four
(the page decides whose each is; before 18 December 2026 it went by who sat down first). The
screen says so, and FADER BANK's light is lit. FADER BANK then goes round three stops: the table, the mix, the master
actions. Each fader moved is sent to the page (channel 16, CC 95 to 98, with MIDI out on), which sets that
musician's volume, whatever they play through; a fader for an empty chair does nothing. K1 is still the Elite's own
MASTER, and it is the lead's own volume on the page too (K1 turned is said on channel 16 as CC 99, and the page can
put it somewhere the same way), so K1 and the four faders are the whole table's mixer. When the lead leaves the stage the faders are the mix
again. From 1.10.

**Not used yet:** the pitch and mod wheels and the pedal (read, with no job), KNOB
BANK, the outer keys (C3 to E3 and G♯5 to C6), TRS MIDI out and Bluetooth.

## 6. The flash

The Elite's flash holds 1 MiB. Its regions are M-VAVE's own, read from M-VAVE's SMK-37 Elite V016 update package.
AISLING writes three parts of it and never writes the rest:

| Range | What it holds | AISLING |
| --- | --- | --- |
| 0x00000–0x03FFF | the head: the first-stage loader, its settings, the chip's key | never written |
| 0x04000–0x9CFFF | the app | the app |
| 0x9D000–0xBFFFF | the stock firmware's settings | an update's staging, in the top five sectors (0xBB000–0xBFFFF) |
| 0xC0000–0xC0FFF | Bluetooth pairings | never written |
| 0xC1000–0xC1FFF | the keys' velocity calibration, made for each unit | never written |
| 0xC2000–0xEAFFF | the stock presets | AISLING's saved pieces and panel, 0xC2000–0xC9FFF (the sound pack in the upper half, from 1.6) |
| 0xEB000–0xF3FFF | (not in the package) | not written |
| 0xF4000–0xFDFFF | the stock firmware's resources | never written |
| 0xFE000–0xFFFFF | (not in the package), and the key and address at 0xFF000 | never written |

The velocity calibration matters most: it was made for each Elite in the factory, and without a backup of that unit it
can't be put back. AISLING's saved pieces sit over the start of the stock presets, so a full backup taken before the
first install is what restores those: `tools/fm1_rescue.py --write --presets BACKUP.bin` (section 11).

The map is in `firmware/hal/smk37/smk_flash_map.h`. Its `_Static_assert`s keep every window the firmware writes off the
protected ranges; at run time the flash driver refuses a write that would touch one; and `tests/smk_flash_test.c`
checks the saved pieces, the update and the update loader against each range, byte by byte. The FM-1's own map would
cross three of those ranges on an Elite, which is why the Elite has its own.

## 7. The pins

The Elite wires the same chip's pins to other things: PH8, the FM-1's TRS MIDI in, is a row of the Elite's button
matrix, for instance, so the Elite has no MIDI in on its jack. The FM-1's drivers would set pins up wrongly here, so:

- The Elite build never touches PB1 (the charger's status line: held low for eight seconds, it resets the chip), PC7
  (TRS MIDI out). PA8, PC9 and PA10, the pads', faders' and wheels' three analog lines, are inputs only.
- The pads' lights are sixteen colour LEDs on one data line, PC10, fed from the screen's SPI port switched to its
  other set of pins for the 0.8 ms a frame takes, between the screen's own transfers. That set's clock pin is PC9,
  the bottom row of pads' analog line; it stays an input, so the clock never reaches it.
- Every pin it does set up is in one table, `firmware/hal/smk37/smk_pins.h`. Each driver sets up its own rows from it,
  inputs first, and an output's level before its direction.
- The build fails if any of the FM-1's hardware headers (`fm1_input.h`, `fm1_adc.h`, `fm1_lcd_hw.h`, `fm1_uart.h`) is
  among the includes of any part of the Elite's firmware, by any path.

## 8. Building

The toolchain and the SDK are the FM-1's ([BUILDING.md](../BUILDING.md)). Then:

```
./build.sh --board smk37                    # build/smk37/amb.fwsc
./build.sh --board smk37 --release 1.0      # build/smk37/aisling-smk37-elite-1.0.fwsc
```

The default board is the FM-1: `./build.sh` makes the same bytes it always has, in `build/`. The Elite's build goes
into `build/smk37/` with the same file names (`amb.bin`, `loader/ota.bin`, the package), and its own checks: the app
must fit the Elite's app area (0x4000–0x9CFFF), leave at least 1.5 KiB of RAM (2 KiB until 1.8) and 8 KiB of the pool spare, and pass the
pin guard. A release's identity is `SMK-37 Elite_353` and the version's three numbers, one digit each (1.4.1 is
`SMK-37 Elite_353141`, 1.6 `SMK-37 Elite_353160`, 1.8 `SMK-37 Elite_353180`, 1.8.1 `SMK-37 Elite_353181`, 1.8.2 `SMK-37 Elite_353182`, 1.9 `SMK-37 Elite_353190`, 1.9.1 `SMK-37 Elite_353191`; from 1.10 the middle number may have two, so 1.10 is `SMK-37 Elite_3531100`, the full 20, 1.11 `SMK-37 Elite_3531110`, 1.11.1 `SMK-37 Elite_3531111`, 1.12 `SMK-37 Elite_3531120`, 1.13 `SMK-37 Elite_3531130` and 1.13.1 `SMK-37 Elite_3531131`): a package's identity holds 20 characters, the 20 marker blocks M-VAVE's own Elite package
has. (1.3.1's, `SMK-37 Elite_353010301` in 36 blocks, was cut short by tools that read 20.)

`tools/mini_build.sh --board smk37` does the same on another Mac over ssh and fetches the package back.

After a change to shared code, build the FM-1 too and check that `build/amb.bin`, `build/loader/ota.bin` and its
package are unchanged.

## 9. Testing

`tests/run_tests.sh` runs the Elite's tests with the FM-1's. Each control must fail:

| Test | What it checks |
| --- | --- |
| `usb-desc-smk` | the Elite's USB names |
| `smk-flash` | the flash map's guards; the control builds it with the FM-1's map |
| `smk-input` | the key and button matrix, simulated: every key, button and knob by its code; the control swaps OCTAVE− and OCTAVE+ |
| `smk-hw` | the screen's and the battery's setup, on fake registers |
| `smk-pins` | every driver's pin setup, from four starting states; the control rotates the ports |
| `pin-guard` | that the build's guard catches an FM-1 header by any path |
| `package` | the Elite's package format, against M-VAVE's own |
| `installer` | that the installers refuse one model's package on the other |
| `ota-entry-smk37` | the update's way in, with an Elite package (needs a `build/smk37` package) |
| `update-loader-smk37` | the update loader, staging and record on the Elite's map (also needs the SDK) |
| `smk37-<scenario>` | all 34 of the FM-1's simulator scenarios, renamed to the Elite's controls, must give the FM-1's screens and sound byte for byte |
| `smk37-own-*` | the Elite's own scenarios (`tests/scenarios_smk37/`): MASTER on K1, the outer keys, the four more buttons, the pads and faders, the battery |
| `smk37-control` | an FM-1 script, and a script that sets MASTER, must be refused by the Elite's simulator |

## 10. The simulator

`sh host/build_host.sh` builds `build/host/amb_host_smk37` beside the FM-1's `amb_host`. It runs the same scripts (the
command list is at the top of `host/amb_host.c`), with the Elite's controls by their printed names, underscores for
spaces:

- **Buttons:** FX, SCALE, CHORD, NOTE_REPEAT, PARA, GLOBE, PATCH, BT, ARP, SEQ, SEQ_PLAY, SEQ_REC, OCT- and OCT+, and
  KNOB_BANK (nothing yet), FADER_BANK, < and >.
- **Pads and faders:** `pad N down`, `pad N up`, `tappad N` (0 to 7 the top row, 8 to 15 the bottom); `fader N V`
  (0 to 3, V 0 to 1023).
- **Knobs:** K1 to K8. K1 is MASTER, turned like the others (`turn`, `spin`), so `master N` is refused.
- **Keys:** 0 to 36 (C3 to C6), or w0 to w21 for the white keys and b0 to b14 for the black.
- **The battery:** `battery N` sets its reading.

`tests/smk37_scenario.py` renames an FM-1 script for it:

```
sh host/build_host.sh
python3 tests/smk37_scenario.py tests/scenarios/pages.amb > build/pages_smk37.amb
build/host/amb_host_smk37 build/pages_smk37.amb build/pages_smk37
```

## 11. Installing, and going back

Done on one Elite with `tools/fm1_install.py`, in both directions; the web installer (`web/fm1ota.js`) uses the same
protocol but has not yet been tried on an Elite.

**First, a backup of the whole flash.** It holds that unit's velocity calibration and its stock presets, and nothing
else can bring those back:

```
python3 tools/fm1_install.py build/smk37/aisling-smk37-elite-1.4.1-dryloader.fwsc --uboot --port "SMK-37 Elite"
sudo python3 tools/fm1_rescue.py --location LOCATION "SMK-37 Elite_016.fwsc"
```

The first starts a loader that writes nothing and leaves the chip in its own update mode; the second, with no
`--write`, reads the flash to a file. Switch the Elite off and on afterwards. Keep the file private: it is that unit's.

**Installing:** `python3 tools/fm1_install.py aisling-smk37-elite-1.13.1.fwsc --port "SMK-37 Elite"`; over an AISLING
already on the Elite, use `--port "DUB-1"` (1.6's package went on one Elite this way on 23 November 2026, and 1.8's on 3 December; the installs
over M-VAVE's firmware were 1.3.1's). The backup's dry loader above is in the
[1.4.1 release](https://github.com/stephencummins/smk37-aisling/releases/tag/v1.4.1). On M-VAVE's
firmware the Elite has three MIDI ports and the installer uses the one ending "-Private"; under AISLING it has one,
"DUB-1 SMK-37 Elite". The installers refuse a package made for the other model.

**Going back:** the same command with M-VAVE's own `SMK-37 Elite_016.fwsc`. The Elite then runs V016 again, makes its
sounds, and its controls work. Its first presets hold AISLING's saved pieces, though: a fader showed a stale value
until it was moved. `tools/fm1_rescue.py --write --presets BACKUP.bin` puts the eight preset sectors AISLING uses
(0xC2000–0xC9FFF) back from the unit's own backup; it checks the flash chip's ID and that the backup's bootloader area
and velocity calibration equal the flash's, and writes only the app area and those sectors. That route has not been
needed yet, so it is untried on an Elite.

M-VAVE's own SMK37 OPEN firmware changes three sectors AISLING never writes (the Bluetooth record at 0xC0000, the end
of the resources at 0xFD000, and 0xFE000). AISLING installed and ran over V016 afterwards all the same.

> Installing AISLING on your Elite is at your own risk. It has run on one unit.

## 12. Settled on an Elite, and still open

Settled, on one Elite on V016 (November 2026):

- **The matrix.** The shift registers' bit order is the guide's. The rows read belong to the column after the one the
  guide gives, so `fm1_input_tick` files them there (`smk_input.h`); with the guide's column every button and knob read
  as its neighbour.
- **The knobs** turn the right way, all eight, and K1 is the volume.
- **The buttons and their lights**, each by its name. The keys: F3 to G5 sound.
- **The pads and faders:** the pads' order and effects, latch, < and a throw; the faders left to right, at rest 0 and
  at the top 1023.
- **The stock loader's USB name,** "ota-SMK-37 Elite_016": AISLING started it, and M-VAVE's package went back on.
- **The flash chip's ID,** 856014. EB6014 was read on an SMK-37 Pro; both are on the list, and any other part runs
  from RAM and saves nothing until it has been read and added.
- **Saving, and running on the battery.** A piece saved with BT held came back after a power-off, started from the
  battery with no cable; the icon showed three bars and Setup 76.
- **The pads' lights:** their order, their colours, bright while held, beating while latched.
- **The protected ranges.** After two installs and a return to stock, the bootloader area, the velocity calibration
  and the key at 0xFF000 equalled the backup taken before the first.
- **A long run.** An hour playing (13 November 2026, 18:39 to 19:40, read every five minutes over USB): no dropouts,
  no missed conversions in the analog scan; the heaviest audio block took 96% of its time.

Still open:

- **1.8 on an Elite.** 1.8's package was installed on one Elite on 3 December 2026, from a computer, over 1.6: it started, reported its identity and played with no dropouts, the saved pieces were the same bytes before and after, and the Elite still reported the Saints & Sinners pack installed. Its screens and RUN4's mode were not looked at then: nobody has yet recorded them on an Elite, and RUN4's mode has not been tried with RUN4. (`SMK-37 Elite_353180`; the copy of the saved pieces was taken over the link just before.) 1.8.1, the same with the pads' lights in the screen's four colours (orange, green, dark blue, white), was installed on that Elite the same day, over 1.8, with the saved pieces and the pack as they were; the lights' new colours were not recorded as looked at.

- **1.6 on an Elite.** 1.6's package was installed on one Elite on 23 November 2026, from a computer, over a 1.5 build that was never released: it started and reported its identity, and the saved pieces were the same bytes before and after. By 26 November 2026 it had been tested on that Elite, all OK, and the Elite reported the Saints & Sinners pack installed. Not recorded: an install straight over 1.4.1, a pack kept through a power-off, a
  flash read showing that only the pack's four sectors are newly written, and the Packs web page with an Elite.

- **1.4.1 on an Elite.** Its package (the shorter identity, the Screen setting, and all of 1.4: the journey, the
  day, the effects' amounts) has passed the simulator's tests and the package checks, and was
  installed on one Elite on 16 November 2026, over 1.3.1, from a computer: it started, reported its identity and played, and the saved pieces were the same bytes before and after. It was then played and checked by hand on that Elite. 1.3.2's was never on one.

- **The update record:** whether the Elite's first-stage loader finds it at the top of the settings area (0xBFF00), so
  that a cable pulled mid-update resumes. No update has been interrupted on purpose.
- **The battery's percentage:** its span (`BATT_PCT_LO`) is a guess; it read 76 on a battery not known to be full or
  part used.
- **The web installer** on an Elite, and the presets' restore (section 11).

## 13. The files

| File | What |
| --- | --- |
| `firmware/src/board_caps.h` | what each board has (keys, outer keys, pads, faders, wheels), so the Elite's paths compile away on the FM-1 |
| `firmware/src/app/master.h` | MASTER's curve, and MASTER on a knob that turns without end |
| `firmware/hal/fl_map.h` | the flash map, per board |
| `firmware/hal/smk37/smk_flash_map.h` | the Elite's flash, and the ranges never written |
| `firmware/hal/smk37/smk_input.h` | the keys, buttons, knobs and button lights, behind `fm1_input.h`'s interface |
| `firmware/hal/smk37/smk_lcd_hw.h` | the screen's wiring |
| `firmware/hal/smk37/smk_adc.h` | the analog multiplexers: the battery, the pads, the faders and the wheels |
| `firmware/hal/smk37/smk_rgb.h` | the pads' lights |
| `firmware/hal/smk37/smk_pins.h` | every pin the Elite build sets up, in one table |
| `firmware/hal/smk37/smk_reg.h` | the register access, so the tests can fake it |
| `tools/build.py` | the build, per board (`--board`) |
| `tools/fm1pkg_make.py` | the package, per board (`BOARDS`) |
| `tools/make_pages_smk37.py` | the Elite's site |
| `tools/publish_pages_smk37.sh` | puts the site on GitHub Pages |

## 14. Credits

AISLING is by CU_STE ([www.stephen8n.com](https://www.stephen8n.com)). Its board layer for the Elite follows M.
Geisler's (genkigenki) SMK-37 ports on the `smk37` branches of [fm1-amb](https://github.com/genkigenki/fm1-amb/tree/smk37)
and [fm1-fomni](https://github.com/genkigenki/fm1-fomni/tree/smk37) (GPL-3.0), written again for AISLING. The
hardware's facts are from M. Geisler's guide, [FM-1 to SMK-37 Pro](https://github.com/genkigenki/fm1-to-smk37) (CC BY-NC
4.0), cited in each file and not copied. The flash regions were read from M-VAVE's own SMK-37 Elite V016 package, none
of which is in this tree. [LICENSING.md](../LICENSING.md) has the rest.

M-VAVE, FM-1 and SMK-37 are trademarks of their owners. AISLING is not affiliated with M-VAVE, or with the authors of
the ports it follows.
