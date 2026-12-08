# bt-speedup

Faster Bluetooth for 705P and VS7: the UART to the Bluetooth chip and the stack's packet sizes.

## 705P

Chip: Infineon PMB8753, Bluetooth 2.0+EDR, on H5 without flow control.

| Change | Why |
|---|---|
| EDR 2 and 3 Mbit/s, 3- and 5-slot packets | the firmware hides EDR from the chip |
| Role switch off, also for outgoing connections | with EDR, once the phone becomes master it stops receiving and the link drops after 30 s |
| UART 1843200 baud instead of 921600 | 921600 is slower than the EDR radio; 3250000 needs flow control the port does not have |
| HCI and H5 packets 1021 bytes | the host drops an EDR packet longer than the stock 343 bytes, and H5 stays dead until a restart |
| L2CAP MTU 1013, RFCOMM frame 1000 bytes | one RFCOMM frame per L2CAP packet, one L2CAP packet per HCI packet |

## VS7

Chip: Infineon BlueMoon, Bluetooth 1.2, on H4 with RTS/CTS.

| Change | Why |
|---|---|
| UART 921600 baud instead of 460800 | 460800 is slower than the radio |
| RTS at 6 of 8 FIFO bytes instead of 3 | with 3, flash writes make the chip reset during a transfer, and Bluetooth stays dead until a restart |
| HCI packets 1021 bytes, L2CAP MTU 1013, RFCOMM frame 1000 bytes | as on 705P |
| The stack's static pool falls back to the heap | the larger buffers do not fit it |
