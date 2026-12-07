# storage-fixes

Fixes in the phone's storage devices, for 705P and VS7. They apply to every application that uses the root file system.

```
cmake -S patches/storage-fixes -B patches/storage-fixes/build
cmake --build patches/storage-fixes/build
```

The build gives one `storage-fixes_<firmware>.vkp` per supported firmware.

## FFS as one pool

Stock FFS reserves flash for each file type and leaves about 3.7 MB for files in `ffs`. With the patch any file can use all free flash.

No file type has guaranteed space any more: when the flash is full, the phone cannot save settings, messages or contacts either.

## Device methods

Stock devices answer some `StorageDevice` methods with an assert that restarts the phone, or with a wrong value. The patch implements them with the firmware's own functions.

| Device | Method | Firmware |
|---|---|---|
| `ffs` | free and used bytes | 705P, VS7 |
| `ffs` | cluster size | 705P |
| `mmc` (FAT) | total bytes | 705P |
| `mmc` (FAT) | volume label read and write | 705P |
| `pmcsd` | used bytes | 705P |

The free and used bytes of `ffs` are those of generic files, so the free bytes match what a file can take.
