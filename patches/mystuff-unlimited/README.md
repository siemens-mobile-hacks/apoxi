# mystuff-unlimited

My Stuff without its limits, and My Stuff as a storage device `pfe` of the root file system, for 705P and VS7.

```
cmake -S patches/mystuff-unlimited -B patches/mystuff-unlimited/build
cmake --build patches/mystuff-unlimited/build
```

The build gives one `mystuff-unlimited_<firmware>.vkp` per supported firmware.

## pfe

`pfe` registers at boot, so every application that uses the root file system sees My Stuff, OBEX among them. The registration takes the place of the last assert of `RootFileSystem::SetupPermanentStorageDevices` (a101dd9a on 705PVA58, a101ddce on 705PVA57, a08f3c74 on VS7VQ21A): if the FAT devices fail to register, the phone no longer restarts there, and the function returns the failure.

| Path | Content |
|---|---|
| `/` | the categories `Pictures`, `Sounds`, `Videos`, and on 705P `Games` and `Templates` |
| `/<category>` | the files of the category and its user folders |
| `/<category>/<folder>` | the files of a user folder |

A file can be read, written and deleted, and a user folder can be created and deleted in a category. Files are written through the firmware's own My Stuff saving, so they get a thumbnail and appear in the My Stuff menu.

The free bytes of `pfe` are what My Stuff still accepts, by its own count; they can differ from the free flash of `ffs`.

## Limits lifted

- My Stuff accepts files of any type up to the limit of its database: 0xFF00000 bytes on 705P, 0xFF0000 on VS7.
- The viewer opens files of any size, and pictures larger than 1600×1200, which are decoded in software. A 2000×4000 photo takes about 25 s.
- Such pictures also get a thumbnail.
- The software JPEG decoder takes its memory from the main heap instead of a small separate heap, for the camera and MMS too.

## Thumbnails after the save

A picture is saved without waiting for its thumbnail, so a transfer ends sooner.

- 705P: the firmware makes the thumbnail right after the save, in the same application. Pictures with DRM, videos and templates get it during the save, as before.
- VS7: the thumbnail is made in the background. Until it is done, the file is not listed and cannot be deleted, and the viewer waits for it.

## Limits

- VS7: `pfe` cannot write a file whose size is unknown when it is created, which is how OBEX writes. Its free and used bytes are unknown.
- A file written to `pfe` is saved as a plain file, even if it is a DRM message.
- On 705P a picture that is read while its thumbnail is written keeps an empty thumbnail.
