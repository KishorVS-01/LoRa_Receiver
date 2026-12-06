# 📡 LoRa Receiver (Host)

A simple **LoRa receiver** for the **ESP8266 (NodeMCU)** and an SX1276/SX1278 LoRa module (433 MHz). It listens for LoRa packets and prints the received text to the Serial Monitor. Use it as the host/base station of a LoRa link.

## Features

- Receives LoRa packets at 433 MHz
- Prints each received message to the Serial Monitor (9600 baud)
- Reports `LoRa Error` and halts if the module is not detected
- Small and easy to extend (log data, forward to Wi-Fi/MQTT, drive displays)

## Hardware Required

| Component | Qty |
|-----------|-----|
| NodeMCU ESP8266 (or compatible) | 1 |
| LoRa module SX1276/SX1278 (e.g. Ra-02, 433 MHz) | 1 |
| 433 MHz antenna | 1 |
| Jumper wires, breadboard | – |

You also need a transmitter (another LoRa node) sending on the same frequency. A minimal example is included in `examples/Transmitter_example`.

## Wiring

| LoRa module | NodeMCU | GPIO |
|-------------|---------|------|
| VCC | 3V3 | – |
| GND | GND | – |
| NSS | D8 | 15 |
| RST | D0 | 16 |
| DIO0 | D4 | 2 |
| SCK | D5 | 14 |
| MISO | D6 | 12 |
| MOSI | D7 | 13 |

See [docs/wiring.md](docs/wiring.md) for important notes (3.3 V only, antenna, boot pins).

## Software Requirements

- [Arduino IDE](https://www.arduino.cc/en/software)
- ESP8266 board package (add `http://arduino.esp8266.com/stable/package_esp8266com_index.json` in *Preferences → Additional Boards Manager URLs*, then install **esp8266** from Boards Manager)
- Library (Library Manager): **LoRa** by Sandeep Mistry

## Installation

1. Clone the repository:
   ```bash
   git clone https://github.com/<your-username>/LoRa_Receiver.git
   cd LoRa_Receiver
   ```
2. Open `Receiver/Receiver.ino` in the Arduino IDE.
3. Select **Tools → Board → NodeMCU 1.0 (ESP-12E Module)** and the correct port.
4. Upload, then open the Serial Monitor at **9600 baud**.
5. You should see `Receiver Host`. When a transmitter sends a packet, `Receiving Data: <message>` appears.

## Testing

Flash `examples/Transmitter_example/Transmitter_example.ino` to a second board with a LoRa module. It sends `Hello <n>` every 2 seconds, and the receiver prints each message.

## Configuration

| Setting | Where | Default |
|---------|-------|---------|
| Frequency | `LoRa.begin(433E6)` | 433 MHz |
| Chip select / reset / DIO0 pins | `#define SS / RST / DIO0` | 15 / 16 / 2 |
| Serial baud rate | `Serial.begin(9600)` | 9600 |

Use the frequency allowed in your country and keep it identical on the transmitter and receiver.

## Troubleshooting

| Problem | Fix |
|---------|-----|
| `LoRa Error` on start | Check wiring, 3.3 V power and the NSS/RST/DIO0 pins. |
| Nothing received | Same frequency on both nodes? Antennas attached? Nodes within range? |
| Upload or boot fails | Temporarily disconnect the wires on D8 and D4 (boot pins). |
| Garbled characters | Set the Serial Monitor to 9600 baud. |

## Project Structure

```
LoRa_Receiver/
├── Receiver/
│   └── Receiver.ino                  # Receiver sketch
├── examples/
│   └── Transmitter_example/
│       └── Transmitter_example.ino   # Minimal test transmitter
├── docs/
│   └── wiring.md                     # Wiring guide
├── .gitignore
├── LICENSE
└── README.md
```

## Future Improvements

- Show signal strength (`LoRa.packetRssi()`) and SNR with each packet
- Add a sync word or packet addressing to ignore other networks
- Forward received data to Wi-Fi, MQTT or a web dashboard
- Show messages on an LCD/OLED display

## License

Released under the [MIT License](LICENSE).
