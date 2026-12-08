# storage-fixes

Storage device fixes for 705P and VS7.

## FFS as one pool

Stock FFS reserves flash for each file type and leaves about 3.7 MB for files in `ffs`. With the patch any file can use all free flash. A full flash then also blocks saving settings, messages and contacts.

## Device methods

Stock devices answer these `StorageDevice` methods with an assert that restarts the phone, or with a wrong value. The patch implements them with the firmware's own functions.

| Device | Method | Firmware |
|---|---|---|
| `ffs` | free and used bytes, as a generic file can take them | 705P, VS7 |
| `ffs` | cluster size | 705P |
| `mmc` (FAT) | total bytes | 705P |
| `mmc` (FAT) | volume label read and write | 705P |
| `pmcsd` | used bytes | 705P |
