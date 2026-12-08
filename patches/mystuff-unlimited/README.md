# mystuff-unlimited

My Stuff without its limits, and My Stuff as the storage device `pfe` of the root file system, for 705P and VS7.

## pfe

| Path | Content |
|---|---|
| `/` | the categories `Pictures`, `Sounds`, `Videos`, and on 705P `Games` and `Templates` |
| `/<category>` | files and user folders of the category |
| `/<category>/<folder>` | files of a user folder |

Files can be read, written and deleted. User folders can be created and deleted. A written file gets a thumbnail and appears in the My Stuff menu.

The free bytes of `pfe` are what My Stuff still accepts by its own count, not the free flash of `ffs`.

Every application that uses the root file system sees `pfe`.

If the FAT devices fail to register, the phone no longer restarts: `RootFileSystem::SetupPermanentStorageDevices` (a101dd9a on 705PVA58, a101ddce on 705PVA57, a08f3c74 on VS7VQ21A) returns the failure.

## Limits lifted

- Files of any type up to the limit of the My Stuff database: 0xFF00000 bytes (255 MB) on 705P, 0xFF0000 (16320 KB) on VS7.
- The viewer opens files of any size.
- The viewer opens pictures larger than 1600×1200 and decodes them in software: a 2000×4000 photo takes about 25 s. Such pictures get a thumbnail too.
- The software JPEG decoder uses the main heap instead of its own small heap, for the camera and MMS too.

## Thumbnails after the save

A picture is saved without waiting for its thumbnail, so a save or transfer ends sooner.

- 705P: the thumbnail is made right after the save. Pictures with DRM, videos and templates get it during the save, as before.
- VS7: the thumbnail is made in the background. Until then the file is not listed, cannot be deleted, and the viewer waits for it.

## Limits

- A file written to `pfe` is saved as a plain file, even a DRM message.
- An empty file cannot be written to `pfe`.
- On 705P a picture read while its thumbnail is written keeps an empty thumbnail.
