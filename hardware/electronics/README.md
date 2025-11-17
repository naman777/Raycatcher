# Electronics & Circuits

## System Architecture

```
┌─────────────┐      ┌──────────────┐      ┌─────────────┐
│  LDR        │─────▶│              │      │             │
│  Sensors    │      │ Microcontroller  ─▶  │   Motor     │
│  (4x)       │      │  (Arduino/ESP32) │  │   Driver    │
└─────────────┘      └──────────────┘      └─────────────┘
                            │                      │
                            │                      ▼
                            │               ┌─────────────┐
                            │               │  Servo/DC   │
                            │               │   Motor     │
                            │               └─────────────┘
                            │
                            ▼
                     ┌──────────────┐
                     │  LCD Display │
                     │  (Optional)  │
                     └──────────────┘
```

## Components List

### Microcontroller
- **Recommended**: Arduino Nano, Uno, or ESP32
- **Why**: Easy programming, sufficient I/O pins, community support
- **Pins required**:
  - 4 analog inputs (LDR sensors)
  - 2-3 digital outputs (motor control)
  - 2 digital I/O (optional LCD/display)

### Light Sensors
- **Type**: LDR (Light Dependent Resistor) or photodiode modules
- **Quantity**: 4 (for differential tracking) or 2 (for basic tracking)
- **Configuration**: Voltage divider with 10kΩ resistors
- **Purpose**: Detect sun direction by comparing light intensity

### Motor & Driver
- **Option 1: Servo Motor** (Recommended for beginners)
  - Model: MG996R or similar (high-torque)
  - Voltage: 5-6V
  - Torque: 10-15 kg·cm
  - Control: PWM signal from Arduino

- **Option 2: DC Motor + Gear System**
  - Motor: 12V DC with gearbox
  - Driver: L298N H-Bridge module
  - Feedback: Potentiometer for position sensing

### Power Supply
- **Main power**: 12V DC adapter (2A minimum)
- **Voltage regulation**:
  - 7805 regulator for 5V (Arduino)
  - Buck converter for efficiency (recommended)
- **Solar panel**: 5-20W panel for testing

### Additional Components
- Resistors: 10kΩ (for LDR divider), 220Ω (for LEDs)
- Capacitors: 100µF (power smoothing), 0.1µF (decoupling)
- Diodes: 1N4007 (reverse polarity protection)
- LEDs: Status indicators
- Push buttons: Manual override, reset
- PCB or breadboard
- Jumper wires

## Circuit Schematic

### LDR Sensor Circuit (per sensor)
```
VCC (5V) ─── LDR ─┬─── Analog Pin (A0-A3)
                  │
                  └─── 10kΩ ─── GND
```

### Servo Motor Connection
```
Arduino Pin 9 (PWM) ───── Signal (Orange/Yellow)
VCC (5-6V) ────────────── Power (Red)
GND ───────────────────── Ground (Brown/Black)
```

### DC Motor with L298N (if used)
```
Arduino Pin 10 (PWM) ───── ENA (Speed control)
Arduino Pin 11 ──────────── IN1 (Direction)
Arduino Pin 12 ──────────── IN2 (Direction)
12V Supply ──────────────── 12V Input
Motor ───────────────────── OUT1, OUT2
```

## Pin Mapping Table

| Component | Arduino Pin | Type |
|-----------|-------------|------|
| LDR Sensor 1 (East) | A0 | Analog Input |
| LDR Sensor 2 (West) | A1 | Analog Input |
| LDR Sensor 3 (North) | A2 | Analog Input (optional) |
| LDR Sensor 4 (South) | A3 | Analog Input (optional) |
| Servo Signal | D9 | PWM Output |
| Status LED | D13 | Digital Output |
| Manual Override Button | D2 | Digital Input (with pull-up) |

## Wiring Guidelines

### Best Practices
1. **Color coding**:
   - Red: VCC (+5V, +12V)
   - Black: GND
   - Yellow/White: Signal lines
   - Blue: Sensor inputs

2. **Power distribution**:
   - Use thick wires for motor power (20 AWG or larger)
   - Separate power rails for logic and motors
   - Add bulk capacitors near motor driver

3. **Signal integrity**:
   - Keep sensor wires short (<30cm if possible)
   - Twist sensor signal and ground wires together
   - Add 0.1µF capacitors near each sensor

4. **Protection**:
   - Flyback diodes across motor terminals
   - Reverse polarity protection diode at power input
   - Fuse on main power line (2A)

## PCB Design (Optional)

For a permanent installation, design a custom PCB with:
- Screw terminals for external connections
- Surface-mount components for compactness
- Proper ground plane
- Mounting holes aligned with enclosure
- Test points for debugging

Files to create:
- `raycatcher_schematic.pdf` - Full schematic
- `raycatcher_pcb.kicad_pcb` - PCB layout (KiCad format)
- `gerber_files/` - For PCB manufacturing

## Testing Procedures

### 1. Power Test
- Verify all voltage rails (5V, 12V) with multimeter
- Check for shorts before connecting Arduino
- Measure idle current draw

### 2. Sensor Test
- Read sensor values in Serial Monitor
- Cover/uncover sensors to verify response
- Calibrate threshold values

### 3. Motor Test
- Test motor movement without load
- Verify smooth rotation and position control
- Check for overheating

### 4. System Integration
- Test tracking algorithm with flashlight
- Verify panel moves toward light source
- Check for oscillation or instability

## Troubleshooting

| Problem | Possible Cause | Solution |
|---------|----------------|----------|
| Motor not moving | Insufficient power | Use separate power supply for motor |
| Erratic sensor readings | Electrical noise | Add capacitors, shorten wires |
| Arduino resets randomly | Voltage drop | Use voltage regulator, check connections |
| Motor jitters | Poor PID tuning | Adjust control algorithm thresholds |

## Safety Notes
⚠️ **Important Safety Considerations**:
- Never connect motors directly to Arduino pins (use driver)
- Ensure proper heat sinking for voltage regulators
- Use appropriate wire gauge for current levels
- Add emergency stop button for prototype testing
- Protect electronics from weather in outdoor deployment

## Future Enhancements
- [ ] Add current sensor for power monitoring
- [ ] Implement Wi-Fi/Bluetooth for remote monitoring
- [ ] Add real-time clock for time-based backup tracking
- [ ] Include voltage/current sensors on solar panel output
- [ ] Add temperature sensors for thermal monitoring
