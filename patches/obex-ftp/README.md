# obex-ftp

OBEX FTP over Bluetooth to the phone's file systems, for 705P and VS7.

```
cmake -S patches/obex-ftp -B patches/obex-ftp/build
cmake --build patches/obex-ftp/build
```

The build gives one `obex-ftp_<firmware>.vkp` per supported firmware.

## What a client sees

- The root lists every storage device of the phone's file system (`ffs`, `ram`, `mmc`, …). With the [mystuff-unlimited](../mystuff-unlimited/README.md) patch it also lists `pfe`, My Stuff.
- `x-obex/capability` gives the free bytes of each storage device.
- A PUT that does not fit gets `Request Entity Too Large`, and the old file stays. A PUT that ends with an error, an abort or a disconnect leaves no file behind.
- A client that connects with the PC Suite target gets the firmware's own server, with the My Stuff categories as folders.

OBEX knows nothing about the devices it serves: it reads and writes files through the root file system, so every device works the same way.

## Transfer speed

| Setting | Value | Why |
|---|---|---|
| OBEX packet | 32 KB | fewer round trips |
| RFCOMM credits | grant 192 when 63 remain | the sender never waits for credits; the 705 RFCOMM rejects a server whose threshold plus grant exceeds 255 |
| GOEP and OBEX buffers | 32 KB, from the heap | the stock buffers hold one 2 KB packet |
| PUT buffers | two, a multiple of the device's cluster size up to 32 KB | the next packet is received while the previous one is written |
| New file | created empty | FFS fills a file created at full size with records: 23 s for 2 MB, and it fails above that |

The radio and the chip link are set by the [bt-speedup](../bt-speedup/README.md) patch. With both patches a 705P does about 65 KB/s PUT, limited by the flash, and 110 KB/s GET, limited by the radio; a VS7 does about 50 KB/s each way.

## Limits

- On VS7 the GOEP resend delay (200 ms) and maximum packet (1316 bytes) stay at their stock values, so the VS7 speed above is not reached.
- On VS7 a PUT into `pfe` fails: the VS7 My Stuff can only save a file whose size is known when it is created, and OBEX creates files empty.
