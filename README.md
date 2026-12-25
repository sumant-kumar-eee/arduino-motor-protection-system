# Arduino Motor Protection System

An Arduino-based motor protection system by **Sumant Kumar**, Electrical Engineer, that protects a single-phase motor or water pump against overload, underload/dry-run, and over-temperature, with relay trip, LCD display, and buzzer alarm.

## Why Motor Protection Matters

Motors fail early when they run overloaded, run dry (pumps without water), or overheat. In homes, farms, and facilities, a burnt pump motor means repair cost and water supply disruption. This system continuously monitors motor current and temperature and disconnects the motor when a fault persists — like a simple electronic version of an overload relay plus dry-run protection.

## Protection Features

| Fault | Detection | Action |
|---|---|---|
| Overload | Current above set limit (default 8 A) | Trip after 3 s delay |
| Dry run / underload | Current below set limit (default 1.5 A) after starting | Trip after 3 s delay |
| Over-temperature | LM35 above 80 °C on motor body | Trip after 3 s delay |

- **Start delay (5 s):** ignores high starting current so the motor can start normally.
- **Fault delay (3 s):** avoids nuisance tripping on momentary fluctuations.
- **Manual reset:** push button to restart after checking the fault — no auto-restart into a fault.

## Components

| Component | Purpose |
|---|---|
| Arduino Uno | Controller and protection logic |
| ACS712 current sensor (30A) | Motor current measurement |
| LM35 temperature sensor | Motor body temperature |
| Relay module + contactor | Disconnects motor supply on trip |
| 16x2 LCD | Current, temperature, status and fault display |
| Buzzer | Audible fault alarm |
| Push button | Manual reset |

## Settings

Adjust in `motor_protection.ino` to your motor nameplate:

```cpp
const float OVERLOAD_AMPS = 8.0;    // about 110-125% of full-load current
const float UNDERLOAD_AMPS = 1.5;   // below normal running current
const float MAX_TEMP_C = 80.0;
```

## Safety Warning

Mains voltage is dangerous. The relay should drive a properly rated contactor, wiring must be insulated and fused, and installation should be done or supervised by a qualified electrician. This project supplements — and does not replace — standard protection devices (MCB, overload relay) required by electrical codes.

## Future Scope

- Single-phasing and voltage unbalance protection for three-phase motors
- ESP32 Wi-Fi alerts on trip
- Data logging of trip history with cause and time
- Auto-restart with limited attempts for water-level based pump control

## About the Author

**Sumant Kumar** — Electrical Engineer, Bihar, India. See also my [Arduino Smart Energy Meter](https://github.com/sumant-kumar-eee/arduino-smart-energy-meter) and [Arduino Underground Cable Fault Locator](https://github.com/sumant-kumar-eee/arduino-underground-cable-fault-locator).

- GitHub: https://github.com/sumant-kumar-eee
- LinkedIn: https://www.linkedin.com/in/sumant-kumar-8698633a0/

## License

Open source under the [MIT License](LICENSE).
