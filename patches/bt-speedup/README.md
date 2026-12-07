# bt-speedup

Faster Bluetooth for 705P and VS7: the link between the phone and its Bluetooth chip, and the sizes of the stack's packets. It speeds up every Bluetooth profile; OBEX file transfer gains the most.

```
cmake -S patches/bt-speedup -B patches/bt-speedup/build
cmake --build patches/bt-speedup/build
```

The build gives one `bt-speedup_<firmware>.vkp` per supported firmware.

## 705P

The chip (Infineon PMB8753, Bluetooth 2.0+EDR) is connected by H5 without hardware flow control.

| Change | Why |
|---|---|
| EDR 2 and 3 Mbit/s, 3- and 5-slot packets | the firmware hides EDR from the chip |
| Role switch off, and every outgoing connection forbids it | with EDR, the phone stops receiving from the other device once it becomes the master, and the link drops after 30 s |
| Chip UART 1843200 baud instead of 921600 | 921600 baud is slower than the EDR radio; 3250000 baud needs flow control the port does not have |
| HCI and H5 packets 1021 bytes | an EDR packet longer than the stock 343 bytes is dropped by the host, and the H5 link stays dead until the phone restarts |
| L2CAP MTU 1013, RFCOMM frame 1000 bytes | one RFCOMM frame per L2CAP packet, one L2CAP packet per HCI packet |
| L2CAP resend delay 1 ms instead of 100 ms | the delay before the stack retries a send |

The stack parameters are changed in their initial values in flash, so the patch has no code in the stack.

## VS7

The chip (Infineon BlueMoon, Bluetooth 1.2) is connected by H4 with RTS/CTS. It has no EDR.

| Change | Why |
|---|---|
| Chip UART 921600 baud | 460800 baud is slower than the radio |
| UART RTS trigger 6 of 8 FIFO bytes | with the stock 3 bytes, flash writes make the chip reset during a transfer, and Bluetooth stays dead until the phone restarts |
| HCI packets 1021 bytes, L2CAP MTU 1013, RFCOMM frame 1000 bytes, L2CAP resend delay 1 ms | as on 705P |
| Stack's static pool falls back to the heap | the larger buffers do not fit the fixed pool |
