# AISLING 1.14 for the SMK-37 Elite

The website's squares behind every page, in each pack's colours, and a koto on the screen.

## New

- **Squares behind the pages.** The patchwork from AISLING's website, now faintly behind the screen's pages. Each pack has its own
  colours: heather and green for the first eight pieces; green, gold and red for Addis; indigo and cherry for Engawa. Every piece
  lays its squares out differently. They are there on the dark screen and the light one.
- **A koto on the screen** in place of the harp, in a piece whose Sequence is the Koto or the Shamisen: all eight of the Engawa
  pack. As on the harp, there is a string for each layer.

## Changed

- Nothing in the sound. The Cloud effect's memory has moved to a part of the chip that stood empty, which leaves about 17 KB of
  working memory free for what comes next.
- Saved pieces and an installed pack stay as they are.

## Tried

A test build of this code was installed on one SMK-37 Elite. On 29 December 2026 the first eight pieces and the eight Addis pieces were each played
for about 35 seconds, first alone, then with random chords and effects: no dropouts. The processor averaged 82% in the busiest piece, with a
peak of 122%. Aran, played for two and a half minutes with several effects at once while recording over USB, had two dropouts;
1.13 had them there too. The Cloud effect, held on the instrument, sounded smooth. The other packs' screens were looked at in the simulator.
A long session has not been tried, nor has SESH with 1.14.
