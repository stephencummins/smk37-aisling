# RUN4 CTL SDK 0.2.1 (vendored)

Unchanged copies of the RUN4 CTL controller SDK by Eugen Schott, MIT licence (LICENSE-MIT here):
https://github.com/ha1dcre/run4-ctl/releases/tag/sdk-v0.2.1

| File | From the SDK package |
| --- | --- |
| run4ctl.h | sdk/include/run4ctl.h |
| run4ctl.c | sdk/src/run4ctl.c |
| r4p.h | src/r4p.h |
| r4p.c | src/r4p.c |

`shim/string.h` is AISLING's, not the SDK's: the device's toolchain has no C library headers.

They are built as two units of their own (tools/build.py `OS_UNITS`, host/build_host.sh), not in the unity build:
their helpers' names would clash with AISLING's. AISLING's side is firmware/src/app/run4.c.
