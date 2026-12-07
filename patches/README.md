# Firmware patches

## Free flash

Patches installed together must not overlap.

Erased flash:

| Firmware | Start | End |
|---|---|---|
| 705PVA57 | 0xA198029E | 0xA1E80000 |
| 705PVA58 | 0xA198027E | 0xA1E80000 |
| VS7VQ21A | 0xA0EE689C | 0xA0FA0000 |

Taken by patches:

| Firmware | Patch | Origin | Length |
|---|---|---|---|
| 705PVA57 | obex | 0xA1981000 | 0x8000 |
| 705PVA58 | obex | 0xA1981000 | 0x8000 |
| VS7VQ21A | obex | 0xA0EE7000 | 0x8000 |
| 705PVA57 | storage-fixes | 0xA1989000 | 0x2000 |
| 705PVA58 | storage-fixes | 0xA1989000 | 0x2000 |
| VS7VQ21A | storage-fixes | 0xA0EEF000 | 0x1000 |
| 705PVA57 | bt-speedup | 0xA198B000 | 0x1000 |
| 705PVA58 | bt-speedup | 0xA198B000 | 0x1000 |
| VS7VQ21A | bt-speedup | 0xA0EF0000 | 0x800 |
| 705PVA57 | mystuff-unlimited | 0xA198C000 | 0x4000 |
| 705PVA58 | mystuff-unlimited | 0xA198C000 | 0x4000 |
| VS7VQ21A | mystuff-unlimited | 0xA0EF0800 | 0x4000 |
