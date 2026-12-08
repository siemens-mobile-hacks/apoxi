# obex-ftp

OBEX FTP over Bluetooth to every storage device of the root file system (`ffs`, `ram`, `mmc`, …), for 705P and VS7. With [mystuff-unlimited](../mystuff-unlimited/README.md) the root also has `pfe`, My Stuff.

- `x-obex/capability` gives the free bytes of each device.
- A PUT that does not fit gets `Request Entity Too Large` and keeps the old file. A PUT that fails, is aborted or ends in a disconnect leaves no file.
- The PC Suite target still gets the firmware's own server, with the My Stuff categories as folders.
- The phone accepts a Bluetooth connection without asking, on any screen and with the keypad locked. On 705P Object Push also receives on any screen.

## Speed

The server offers 32 KB OBEX packets instead of 2 KB. With [bt-speedup](../bt-speedup/README.md): 705P about 65 KB/s PUT, limited by the flash, and 110 KB/s GET, limited by the radio; VS7 about 50 KB/s each way.

On Linux a VS7 gets 43-byte RFCOMM frames and about 10 KB/s: `l2cap_mtu_auto` counts only EDR packets, and VS7 has none. No setting fixes it; the kernel needs these lines after the 3-DH1 check in `net/bluetooth/l2cap_core.c`:

```c
	if (conn->pkt_type & HCI_DH3)
		chan->imtu = 183;
	if (conn->pkt_type & HCI_DH5)
		chan->imtu = 339;
```

| Decision | Why |
|---|---|
| GOEP resend delay 1 ms instead of 200 ms | on VS7, 10 ms instead of 200 ms raised a transfer from 36 to 41–44 KB/s |
| RFCOMM grants 192 credits when 63 remain | the sender never waits for credits; 63 + 192 = 255 is the most the 705 RFCOMM accepts |
| A new file is created empty | FFS fills a file created at full size with records: 23 s for 2 MB, and it fails above that |
