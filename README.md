# 🛵 CurveGuard: Smart Curve Distance & Hazard Alert System

**Eliminating blind-curve collisions for two-wheelers and pedestrians through all-weather mmWave detection and distance-aware advance alerts.**

> Road Safety Hackathon | Theme: **Protecting Two-Wheeler Riders and Pedestrians** | 
> Status: simulation and prototyping stage

---

## 📌 Overview

CurveGuard is a rider-mounted, clip-on blind-curve safety unit. It acts like an extra pair of eyes around a blind bend. It spots pedestrians, two-wheelers, four-wheelers and stationary heavy obstacles in the curve zone, and alerts the rider a few meters before the turn with live distance context.

## ❗ Problem

Sharp blind curves on highways, ghat roads, rural corridors and unlit urban bends hide approaching vehicles, stalled obstacles and pedestrians until they are almost on top of the rider. Riders entering the curve get almost zero reaction or braking distance.

- **Two-wheelers** have no protective enclosure, lean into turns with narrow sightlines, and can lose stability under sudden emergency braking.
- **Pedestrians** on the shoulder or waiting to cross near a bend get no cue that a fast vehicle is rounding the corner.

There is a clear need for an off-grid, weather-resilient, low-cost blind-curve safety system that gives distance-aware, multi-modal warnings before the curve.

## 💡 Solution

| Module | Component | What it does |
|---|---|---|
| Early Hazard Spotter | 24 GHz radar (HLK-LD2450 / HLK-LD2410) | Detects oncoming two-wheelers, heavy vehicles/obstacles and pedestrians through fog, rain and night |
| Distance & Type Check | ESP32 | Measures hazard distance in meters and tells it apart from a safe, clear road |
| Cross-Bend Relay | LoRa | Sends the alert around the blind corner when walls, trees or terrain block the view |
| Rider & Walker Cues | OLED + 8-LED WS2812B strip + buzzer | Shows distance (m), signals hazard type by color, and adds a close-range beep |

### LED color code

| Color | Hazard |
|---|---|
| 🔵 Blue | Two-wheeler |
| 🔴 Red | Heavy vehicle / obstacle |
| 🟢 Green | Pedestrian |

### How it works

```
Radar (24 GHz) → ESP32 (distance + hazard type) → LoRa relay → OLED + LED strip + buzzer
```

Detection and rider alerts run locally on the device, so it keeps working in low-connectivity areas.

## ✨ Novelty

- **Rider-mounted and portable:** protection moves with the rider across every unmarked bend, hairpin and narrow lane, with no wait for municipal curve installations.
- **Ahead-of-curve distance context:** shows distance in meters and close-range urgency a few meters before the curve, not a binary on/off blink.
- **All-weather mmWave sensing:** avoids the lighting, glare, fog and rain blind spots of cameras and mirrors.

## 📊 Road Safety Impact and Evidence

**Target outcome:** fewer blind-curve collisions involving two-wheelers and pedestrians, by giving riders time to slow down, yield and hold their lane before entering the blind zone.

Data from the Ministry of Road Transport and Highways (MoRTH), *Road Accidents in India 2025*:

- 1,84,769 road deaths in 5,03,945 accidents in 2025, the highest annual toll on record [[1]](https://www.business-standard.com/india-news/india-s-road-crash-deaths-rise-4-3-to-184-769-in-2025-ministry-data-126121501465_1.html) [[2]](https://www.freepressjournal.in/india/india-records-506-road-deaths-daily-in-2025-highest-annual-toll-ever-morth)
- Two-wheeler users: 88,070 deaths (47.7%). Pedestrians: 37,681 deaths (20.4%). Together 68.1% of all deaths [[2]](https://www.freepressjournal.in/india/india-records-506-road-deaths-daily-in-2025-highest-annual-toll-ever-morth)
- Over-speeding was associated with 70.4% of persons killed [[3]](https://www.autocarindia.com/industry/india-records-504-lakh-accidents-and-185-lakh-fatalities-in-2025-441596)
- Curves, potholes and steep slopes together accounted for 13.6% of accidents [[4]](https://www.autocarpro.in/news/road-accidents-in-india-rise-33-percent-to-504-lakh-in-2025-fatalities-increase-43-percent-to-185-lakh-136594)
- Rural roads accounted for 71.5% of deaths [[3]](https://www.autocarindia.com/industry/india-records-504-lakh-accidents-and-185-lakh-fatalities-in-2025-441596)

### How we measure impact

- Warning lead time and distance before the curve (m)
- Distance error against staged pedestrians, two-wheelers, four-wheelers and heavy obstacles
- Detection rate by hazard type, and false-alarm rate in rain and wind
- Rider approach speed and braking lead time with and without CurveGuard
- Near-miss counts at pilot bends

### Built for diverse Indian terrains

- **Coastal belts (Konkan, Malabar, East Coast):** monsoon rain, sea mist and salt haze degrade cameras and mirrors, but mmWave keeps sensing.
- **Ghat and hilly regions (Western Ghats, Himalayas, Northeast):** hairpin bends and fog leave zero line of sight, and LoRa relays warnings across the turn.
- **Rural and semi-urban roads:** limited street lighting and unmarked pedestrian crossings.

## 🧰 Feasibility

**Who deploys it:** individual two-wheeler riders, daily commuters, delivery and fleet riders, and campus or industrial vehicle operators, using a clip-on or bracket mount with no permanent bike mods.

### Estimated prototype cost (single portable unit)

| Component | Approx. cost |
|---|---|
| ESP32 30-pin CP2102 dev board (Wi-Fi + Bluetooth) | ~₹375 |
| Hi-Link HLK-LD2450 24 GHz radar (or LD2410) | ~₹839 |
| 0.96" I2C OLED display module | ~₹195 |
| 4-bit WS2812B 5050 RGB LED module (or 8-LED stick) | ~₹44 |
| Weather-resistant housing + power adapter | ~₹500–1,000 |
| **Total prototype hardware (incl. buzzer / LEDs)** | **~₹2,000–3,500** |

### Pilot plan

1. **Now:** BenchTwin and breadboard test of ESP32 code, distance logic, colors and buzzer
2. **2–4 weeks:** campus curve test on a quiet internal bend, logging delay, distance accuracy and rain/wind false triggers
3. **Next stage:** local authority demo (traffic police, municipal engineers, highway safety cell) to pitch a small real-road trial

## 📈 Scalability

- **Zero per-curve infrastructure:** works on unmarked, unlit, rural, ghat and urban bends without poles, mirrors or alert boards at every corner
- **Offline-first core operation:** detection and alerts run locally on the device
- **Universal clip-on form factor:** standard clamp mount fits scooters, commuter bikes and EV two-wheelers
- **Affordable and reproducible:** modular off-the-shelf components keep prototype and batch costs low
- **Expansion path:** Road/Campus → District → State and beyond (fleet rollouts, low-cost repeatable BoM, ruggedized housing, optional anonymized blind-spot hotspot mapping)

## 🗺️ Roadmap

**Immediate next steps (PoC and demo readiness)**
- [ ] Complete hardware and firmware integration (sensor mounting angles, distance readout in meters, audio + visual alert thresholds)
- [ ] Run controlled blind-curve tests in a safe, non-live area
- [ ] Record a demo video

**Near-term (post-hackathon)**
- [ ] Phase 1 (Weeks 1–3): vibration-damped, splash-resistant enclosure with quick-clamp mount
- [ ] Phase 2 (Weeks 4–8): closed-course and campus pilot (false-alarm rate, battery runtime, braking lead time)
- [ ] Phase 3 (Months 2–3): small-fleet trial and BoM cost optimization

## 👥 Team: KINETIX

| Name | Department | College |
|---|---|---|
| Keerthana | Electrical & Electronics Engineering | Navodaya Institute Of Technology, Raichur |
| Jeevitha E | Electrical & Electronics Engineering | Navodaya Institute Of Technology, Raichur |
| Ayesha Mahek | Electrical & Electronics Engineering | Navodaya Institute Of Technology, Raichur |
| Pooja Joshi | Electronics & Communication Engineering | Navodaya Institute Of Technology, Raichur |

## 🔗 Links

- Idea submission (PDF): https://drive.google.com/file/d/1ikvW_9zLUTMbwcamvFmVLwgf7Hn9DfnC/view?usp=drive_link

## 📚 Sources

Primary source: Ministry of Road Transport and Highways (MoRTH), *Road Accidents in India 2025*. Figures above are as reported in the linked coverage. 
