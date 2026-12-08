# Firmware patches

| Patch | Name for users | What it does |
|---|---|---|
| [obex-ftp](obex-ftp/README.md) | OBEX FTP | OBEX FTP over Bluetooth to every storage device |
| [bt-speedup](bt-speedup/README.md) | Fast Bluetooth | faster link to the Bluetooth chip, larger stack packets, EDR on 705P |
| [storage-fixes](storage-fixes/README.md) | Storage fixes | FFS as one pool, storage device methods that assert or return wrong values in the firmware |
| [mystuff-unlimited](mystuff-unlimited/README.md) | My Stuff unlimited | My Stuff as the storage device `pfe`, no size limits, large pictures, thumbnails after the save |

Each patch installs alone. Only all four together have been tested on a phone, on 705PVA58 and VS7VQ21A.

```
cmake -S patches/<patch> -B patches/<patch>/build
cmake --build patches/<patch>/build
```

The build gives `<patch>_<firmware>.vkp` for each firmware. To replace a build already on the phone, flash the output of `patches/tools/vkp_combine.py <flashed.vkp> <new.vkp> <out.vkp>`.

## Free flash

### Erased flash

| Firmware | Start | End |
|---|---|---|
| 705PVA57 | 0xA198029E | 0xA1E80000 |
| 705PVA58 | 0xA198027E | 0xA1E80000 |
| VS7VQ21A | 0xA0EE689C | 0xA0FA0000 |

### Taken by patches

| Firmware | Patch | Origin | Length |
|---|---|---|---|
| 705PVA57 | obex-ftp | 0xA1981000 | 0x8000 |
| 705PVA58 | obex-ftp | 0xA1981000 | 0x8000 |
| VS7VQ21A | obex-ftp | 0xA0EE7000 | 0x8000 |
| 705PVA57 | storage-fixes | 0xA1989000 | 0x2000 |
| 705PVA58 | storage-fixes | 0xA1989000 | 0x2000 |
| VS7VQ21A | storage-fixes | 0xA0EEF000 | 0x1000 |
| 705PVA57 | bt-speedup | 0xA198B000 | 0x1000 |
| 705PVA58 | bt-speedup | 0xA198B000 | 0x1000 |
| VS7VQ21A | bt-speedup | 0xA0EF0000 | 0x800 |
| 705PVA57 | mystuff-unlimited | 0xA198C000 | 0x4000 |
| 705PVA58 | mystuff-unlimited | 0xA198C000 | 0x4000 |
| VS7VQ21A | mystuff-unlimited | 0xA0EF0800 | 0x4000 |
