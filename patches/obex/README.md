# obex

OBEX FTP over Bluetooth to the phone's file systems, for 705P and VS7. On VS7 the patch also changes the phone outside OBEX.

```
cmake -S patches/obex -B patches/obex/build
cmake --build patches/obex/build
```

The build gives one `obex_<firmware>.vkp` per supported firmware.

## What a client sees

- The root lists the storage devices (`ffs`, `ram`, …) and `pfe`, the My Stuff categories.
- `x-obex/capability` gives the free and used bytes of each storage device.
- A PUT that does not fit gets `Request Entity Too Large`, and the old file stays. A PUT that ends with an error, an abort or a disconnect leaves no file behind.

## VS7 only

These changes apply to the whole phone:

- FFS is one pool, so any file can use all free flash. Stock FFS leaves about 3.7 MB for files in `ffs`. No file type has guaranteed space any more: when the flash is full, the phone cannot save settings, messages or contacts either.
- My Stuff accepts files of any type up to 0xFF0000 bytes, the limit of its database. Stock limits are 1 MB, and 300 KB for Java.
- Pictures larger than 1600×1200 or 1 MB get a thumbnail and open in the viewer. Above 1600×1200 they are decoded in software, which takes about 25 s for a 2000×4000 photo.
- The software JPEG decoder takes its memory from the main heap instead of a 158 KB heap, for the camera and MMS too.
- My Stuff makes thumbnails in the background after the save. Until the thumbnail is done, the file is not listed and cannot be deleted, and the viewer waits for it.

### Transfer speed

About 50 KB/s each way: GET is limited by the Bluetooth 1.2 radio, PUT by the flash.

| Setting | Value | Why |
|---|---|---|
| OBEX packet | 32 KB | fewer round trips |
| L2CAP MTU, RFCOMM frame | 1013, 1000 bytes | one RFCOMM frame per L2CAP packet |
| RFCOMM credits | grant 192 when 64 remain | the sender never waits for credits |
| PUT buffers | two of 32 KB | the next packet is received while the previous one is written |
| FFS file | created empty | creating it at full size takes 23 s for 2 MB and fails above that |
| Chip UART | 921600 baud | 460800 baud is slower than the radio |
| UART RTS trigger | 6 of 8 FIFO bytes | with the stock 3 bytes, flash writes make the chip reset during a PUT, and Bluetooth stays dead until the phone restarts |
