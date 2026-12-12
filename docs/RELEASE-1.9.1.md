# AISLING 1.9.1 (candidate, not released)

1.9 with the strings better to play by hand at a session. For the FM-1 and the SMK-37 Elite.

## Changed

- **A harp note held on the keys rings on.** The patterns used to take the voice a key was sounding before one of
  their own, so with the keys on the Harp nearly every note was cut short by the pattern's next. Now they take their
  own first. The same for the Bouzouki and the Dulcimer; the bodhrán is as it was.
- **The Bouzouki's paired strings chorus.** The two strings of a note are further apart, about 1.6 beats a second (up
  to 6 cents either side on low notes, 2 on high ones; 2 everywhere before). Aran's Sequence, a bouzouki, sounds a
  little different for it.
- **A note held on the Bouzouki plays a triplet**, TU-tu-tu, on every beat: a full pick on the beat, two light ones
  after. A key pressed on the beat, or a little either side, is that beat's full pick, so a new note each beat plays the
  whole figure. It keeps the lead's beat when following, and the Tempo when stopped. A quick tap is one note. Only with the keys
  on a Sequence (CC 91), as the SESH page sets them.

Nothing saved changes, and the other pieces sound as they did in 1.9.

## Tried

The test builds were installed on two FM-1s and an SMK-37 Elite, their saves unchanged. The harp was heard and liked;
the Bouzouki's triplet was heard too, and took practice to time,
so a key on the beat now starts the figure itself (that change not yet heard).

## To release

1. Merge `aisling-1.9.1` into `main` in both repositories.
2. Build with `tools/mini_build.sh --release 1.9.1` (and `--board smk37 --release 1.9.1`).
3. Bump the version in the README, `fmhub.json` and the site; tag, attach the packages, publish the site.
