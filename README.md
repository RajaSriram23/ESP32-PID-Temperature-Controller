# ESP32 PID Temperature Controller

A closed-loop PID control system simulated on the ESP32 microcontroller.
Models a first-order thermal plant and regulates temperature to a target
setpoint using proportional-integral-derivative (PID) control, with
live MQTT telemetry published over WiFi.

Built as a self-initiated project to demonstrate real-time control systems
and IIoT concepts relevant to Mechatronics Engineering.

---

## How It Works

A virtual room starts at ambient temperature (25°C). A heater — represented
by a PWM-controlled LED — applies heat every 100ms. The PID controller reads
the current temperature and adjusts heater power to maintain exactly 40°C.

### Thermal Plant Model

```
ΔTemp = (heaterOutput × heaterGain − thermalLoss × (T − ambient)) × dt
```

### PID Algorithm

| Term | Symbol | Role |
|------|--------|------|
| Proportional | Kp | Reacts to current error |
| Integral | Ki | Eliminates steady-state error |
| Derivative | Kd | Prevents overshoot |

Final gains: **Kp = 5.0, Ki = 0.1, Kd = 1.5**

---

## P vs PI vs Full PID — Response Comparison

![PID Comparison](images/pid_comparison.png)

| Experiment | Result |
|------------|--------|
| P only | Never fully reaches 40°C — steady-state error remains |
| PI | Reaches 40°C but overshoots before settling |
| Full PID | Smooth rise, settles cleanly at 40°C with no overshoot |

---

## MQTT Telemetry

Topic: `pid/telemetry` via HiveMQ (`broker.hivemq.com:1883`)

```json
{"setpoint":40.0,"temp":38.75,"output":142.3,"error":1.25}
```

---

## Components

| Component | Pin |
|-----------|-----|
| LED (Heater indicator) | GPIO26 |
| Resistor | 220Ω |

## Libraries

| Library | Purpose |
|---------|---------|
| PubSubClient | MQTT client |
| WiFi (built-in) | ESP32 WiFi |

## Tools
- PlatformIO + VS Code
- Wokwi Simulator

## Related Project
[ESP32-IoT-MQTT](https://github.com/RajaSriram23/ESP32-IoT-MQTT)

## Author
Raja Sriram — [GitHub](https://github.com/RajaSriram23)