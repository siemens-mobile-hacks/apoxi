# Firmware patches

## Free flash

Patches installed together must not overlap.

Erased flash:

| Firmware | Start | End |
|---|---|---|
| 705PVA57 | 0xA198029E | 0xA1E80000 |
| 705PVA58 | 0xA198027E | 0xA1E80000 |

Taken by patches:

| Firmware | Patch | Origin | Length |
|---|---|---|---|
| 705PVA57 | obex | 0xA1981000 | 0x8000 |
| 705PVA58 | obex | 0xA1981000 | 0x8000 |
