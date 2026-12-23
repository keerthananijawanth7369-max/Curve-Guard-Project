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
| ESP32 30-pin CP2102 dev board (Wi-Fi + Bluetooth) | ~₹575 |
| Hi-Link HLK-LD2450 24 GHz radar (or LD2410) | ~₹979 |
| 0.96" I2C OLED display module | ~₹395 |
| 8-bit WS2812B 5050 RGB LED module (or 8-LED stick) | ~₹154 |
| Weather-resistant housing + power adapter | ~₹700–1,500 |
| Additional wiring and other components | ~₹1200-1600 |
| Active Buzzer | ~₹40 |
| **Total prototype hardware (incl. buzzer / LEDs)** | **~₹4,043–5,243** |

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
- Live link of prototype simulation: https://benchtwin.com/#together=NY8DWXU3
- Simulation of prototype: https://benchtwin.com/#view=zxVpdUxtLkv0rdXti74hxqVyfXdXyhQ2MdIEYDARgfMeGcAjUQO9tWlq1BMaG93nen7i_ZCOzqqWW1LI9-zJ-cMjZ2VkfefLkqWp_i0b98aSMOp--RdNsEHWiqRA8otHkaZRGnSgtR0pGNPoSdTiNvkYdTaPxcIL_Go2HozLqfItGw8d0DK-WV9ELjfL-VZpHnah3eqwkEdELrcVW89jDPB340G0tMHhb2dXwtYhHB70uERGNyj-nIUCbJ3E7k9ftx7tski6Opedj3bcfS-mEbI-z4jYMqvyKVMOSamO-O-our8HM45btfCC14T5kiNiWccMuFVFH0OiLwJE5jZ5E1BEGfj0I9Pwio47DJzLqSP9EQjR4ptDlSUUdzfGJguFq8zxdmmQ8n-TV9Gu7fz3JHtJ2cn_fNg9hA8R3pluL_Hb69Ws6hk24pNFjNk49XPphM57NeUSjqwCd5_P9w4hGN3n6BRb959xpq_a4H3U-yZiJhDoW07YyzFxijE9tYZl1VHCmqDBMq0saDcCdMyEoZ0lC25wJCWb0n9uDOW_2zpu9037UEUzTqIw6iiVWGhqNos6nT5xyyi8pRDJUMOUwkr2kn9qCaUk1M2CPNVgUSwQ1LHZgVmCJmUpozJyhlqGLY4mkllmNa0MfIZh21DEVU6GYN2nGLXXMCipiJhO0xSyOKb4vkuCWMBnThHFBpfQmKWCwhHFJpWFKoE0zbeBNQ6VjSqLNMq6pY44qUZkSFivqmHFU6WBTkklJHZOOKlvZNHPUMqep5mEEeGapZTKhWoX5qoQlisYQTsdMGrBpyXRCDUtiqhMmMZzWTEiqGHfUCIbhNKSACmap4SxRl5cvgOkZ0nYPu3Wo-X-uQG33sLtVe45Yc8yqBqwZJvW_DWuJlj-DNZVQzWIBWPNbDnk2LNFUMx0HrAG0JGDNZ8pBkhxYBGdSV2ATgAUNYPMZALQJmjClEG2qQpukCTMxoM1nD34omgC-pWTSVnjTYEsAbz7zHm8JzBbwJiq8gU3HCDhdAQ7gKwUCzlSAA5Q7i4CzFeAAv8oi4mxAnMZCEoC48G4CsMFq07EvBy2ZARByiYCL_3-AO_ujjreTP2QT3s7-2Ko9BkQowaRdhZuBkRFtbbsObTypo01W-EHzKtq8udl7CW1Ox6toiyniK-AWmQ1g5SQVTPgNgrAxFLRiwnm0JZCT2FITUiK4h1EcQ148ihQTWFlC4N8mQEsmiMiECsmMC9jS6CljKELuGUkyg57cUGGZxtelgSJOWKwBmc6j0DEHhZ2oOTIVItMyK6nUzCQBSTamMSBOxsx50o6ZCXCQjslgUgbhIB3jdhkOJwtwOGuGw0mAw9kcDoo5sQoHyYz-98BBM664_ik4CIBDQgUGAThwpBoBcPBocJATIakJ258wn2NFbeiOQjEeg80qzGnV1Tw9ASFJZswCGBKBYBABDLEEY5wgGGwFBj8OoiGRAQ0JcJfW2BZVQEMCjYzHgIbYVGiA7qwQDHEFBvEvgEE9n-_s1NGgztUqGtBrq_YcUgbcJIF0HG1r16h8FgABiY3nDaYCBIe5Vu1FV3hYdc4bnZfYQZllOCCc5njQiBAHcIDcMAW7JhmH4uOGKhQ5CqhZcACMYRYsBjOvvNLTkPiYJY4KDU1OCGYhwy6YHLZhDpGBNjQAyTENcQBCaIKiFsxBgpAtMBS2IAHRhUWbAlRJ51ElkmDTEloQuEmB4SQwnTK-Q0oJ2yMkLie8CoihCXOOauGbCLQ4WIsByyooTrvbdVB0pWgCxWl3e6v2HPOmLGzSMihsgP4qJJo4ol70QtQg0UQRK85LDJG4VUQAp1eIgOoSsFkGVAtnSYwI4MB00lLJbIwAAEkjgFsgeZf0k4XGLBRUc4zJgCLGcjcWtEjs0w2vIUFjRsAWBxs0bM2c8KkVFkhBSPjbWJ9HgUTBDZXcKw5QKKionaRS-dYGZS7BpmOAD9IANG4JU0kSgA8KLqXD9LRGBYN-PlmaWQsKBhlN--1BeaZiZtGmQM4DzmKqEqah42kNcJ-BSnoTNog1oPoZ2auaZG_bB15lmjW6d4k8VI1q7AwqZg3VqBrXLHovcU0sl5XIjGu88E2Qa2LkGjRjquHoZGHXFLOYZzhMCA5CAQ5bsI1IqwqqPfFq1mDPMCEJGAd1ss-6gBMb8o9zABiJBywpPCahOVs4GEnJLLgJyRBlDjWEch6nLq5sIEI9LQHALSgkpTwmhQ2YBAqyTCDGUaQDTh2oW6RLyRlOLjZUh5MYwBltwlAN6webwuZnQKQb4RlSQiJ9YVCj_VT8Wc9D0jh_WgBYY8d1NBYgeeknkOPWIzLWnuplAtUIiIzVii5Wz6c7B4s016CE0Gur9tzTXIIqYAmRNUCu8NwaolMziNV5bg3RLTgvwZHHtoHolqQQ6B-AIwAbmUcB5VhsM15owJk7aBzld98yRKMEhrTGg0p5JhEgTwPPJchpIKKQgoIusqBXhfTZgGN_DL1QYr_zeZRweQD9EUnMeQjAOdGhhkpCIh1eOcDpHxoniicQyBZs3AIbusByCRYBNNjYv6sclqVFOg_w0SLMGNbJfWFoDdcEIoZ4CiQU2CyeKg3DBoukaTiaNABeWYYmFc4CTgE_Yls32DJm_AiTQzyv40f9MxdQuuECCo6cRqMuV_zHF1BtfxoBPW1qxBhTgXCL67RY88sb_BYR6FwiGggRFKKGKAgU2CENW98W_ugD52a4coppW3sGsDCIYQmUEG5bAgvxLglLAoVp4yVcW0ivvoAyNMh5Cn0BT2oCT0ugfNtInssbvtqQGupfL3SkGQFIC9S7sunrCYDrWfHWG5Ked54F8bvonTd7L0odoUxTAgIFzBoS3GfB2Rcy4DsSHniFpG3jKV36w6iVtO2CAACwJ3CBAfuN3cZA4vCOBO9aBGpif-XiaBs6gE-mwxclxVsVi-kUgFabUDjo4NEbNsz6W0VAMx7QhYC2gEdtOG4iWKB1QePkYHOB0vCGD5Os7ArH6-cuFsqc40XD-Qa9tmrPfV3x1fxKIMPGmpqdSwDos_QmcyK39fQueufN3kv1FfMGwSFElV7u04u3alxDEN-LoU8iA7b9Favxd67WQMUZLxxE7E-0gFpUlQIICtjLQNHF4ezi4MjgEgSBCFoWZIuRFC7hhJcIWoYUQR0G2aDWlmH8_GqxB9vV_MTPr7ZqT3EThfCnTxga76aXL6dWMiQDddXaL5eLZdbkmje6Lh88RUP3hTD17osdHBmCY9tE1OO1tvCtloOAEXjlp5iJfcO2sBInaVB5ItwfOLhy9_IIGrFwKNeCxvPXVg7v9mN_W-AlHqZacn-GhfSjmhNwpyBdBQ6B943S4rHG4HsKW1u4TYux4iAI9klvEgncn1AF5LGc4f_95__8mGjRbZVonRdaS2leR7QcOlbtrgmOx1Ab81vu4JA3OCzSqTRumU6572U-u1JDSkCS-etDlPoJNCHu9Wjbn-AkNP3qileDMIZrIrjmTfzNk8HrJCDTpLII3EtU4pcv8L2q6N_DJ7Dr6fghJbfT_hg-OU6zwWHUEVLT6Ho4gOd_yYrrfDpIyW8fsnHK7rYuirlpe9C_GU-zyefd3_9Y9-j0tCsUj9c9PkyHx9mXNMfnF8Xr1-Q0K27ztD3KCnLfH42y4pa0yv59SvoleRpOx-RtWlzfnT1mBXnM4KvlBr6Gn0DPd3ZI-NPeIv47qzpXc4fdw27NYWd4fz8swDj3OO1ur4TYPd4_kqLms3PQ7CPR58MpfFF9S8z5ks_5_iFpmfONBa9qSqvzqTy6-4erYwlFWg9ZnyjFyfDunozTMisnw7EPvo1fNUn4QvlqaZq2wafdMIG3-TQlsOBXTYs1fgJSNk1g9mp73W6fpIN67KXg8feCV6-2m1N5UfxlkN5kRYrZ-vxhv3u2R4R0S_a93v7u3hmJ9ZJ9u9s9IfyL2lmyAzIABYvGnQMCaZ-bT89O9o8_H-8fEqHm1sP37z4f9LqnpDaLtwfve2BEZ2nmD0563bk9rr3w_uPH3ok3WxhzucoIfPlvzVdN6yul5FeoYUraYuNN7d2qBEk5GWejVjVTOl8JJYe9o8-7J2_JK_z1972PjnMIclFkxYTcDwcp2ST8DXn9mvDNnYPe9gklYlO2P-z1ege9E0rk5l5v-_wfr4_enlKiNo973R6E3z68KG7yYX9CBlk5eQdBGL95c1FcDYc5ruboT7JJbvp5mb65KKZFmd0W6YDkw-KW5P1ycpSng3clDt70-KD29KJ4GGYDMhj3H-Gt1gb5dlEQkt2Q1i9-pA0yTifTcYHOBIdn13naH3ezcpT3n1qw5GAv08lZ-mWyM8yH41bY_s8f9vbPeqtOp9nXtCUW7TvTcTkctzglvPZgNM6KSV60LqIdIOZd4GUiP5Bn8nb_772LaCNMDSbtd32T8LCQhjGlD900quQLz2oDQ_b8SI0xxfqY2q2JeZoWAyIokZQoSoZjwqsBXkial2m1gOu7_vhvBFoT2SQX0d72x-2T7kUUgtYXLTbmbjOYNXrKmucMg42equZZA2gU9vxf218RN-4FDLCxPuD3NleuBmxdRN2snHTIUr78QywpSsSapJD7OZ6aBjR6o2k7ya-_hmL9bZMoxm9m8GuA0tFpj3w8OuyR1m-bivH7jV_mM11M_crL28fHJ0fbO3v7h7tk5_3Jea_2JiJnVjSDWnW-zOq8TCfvhoO0BQRVpI_wmxLPNUX6CNsWJh7YK_jgEBUZBcewSYPsNpv08w_jbJK26uRNF3D5n2Rvf3ePdMjB0YeNNysv1sidLqB0-b31dY5E7ZmpVe2Jt5V3w8eZaXG-s95B5xMj5DQdZ_28tu3vjrq9TU6QBciz7wHk6PffgYIwBPxjqXqXCvPb90ILMitX0tLM3G9A5IP3PbKzt33a-9lh5A-GkWRW66QlAXnkGfrqyiiH3xlE_WAQReY0QVqKSRxl96TXO_zeagKaZn1oGbbTUdWbwrBX6W1WtIQwsuq6hIyyAuG9iMOj92fH78_8OJXHAuCaHOrQqD__Dt5_AtrNLg0wBB88XPhlVlqLzgTWvD-iGMCa975V3z39sH-2s7ezfXy-s0PnKq6K7mvDv-KDhWpJJ2_H2e3dpEjLspXw-rN6dS3VFphevyZC8vuSlJP-eDIdkas0HZHJkDyk4-zmiVx5Ve1PKN_dBSj6sFEpsJioOvPP7FtFciAjgIrf1FAzB-tJb7v7D9Imx-O0LJv68Bx--XA4Q9-inCqGj2ST3Gd5npX1bThJ-9cTkhXlpF9M8ifYgxKPcOTP9KmzNFqgtDDD_kM_y_tXedraIFs1fgMZQK7JJmnBr43gPU77gxm3QZRrqNG_ir9uzLZBUKKZuamcZgXtPWXNU1IiZxu24qlqnooSxeQ6T17zXEjCy2yD3o8G_Uk6O83BwQUBRdKHdPxEBAcYtUbj9CEtJiUps_tp3p8Mx-R63C_vXud9OOHWWsEvm4RDE25BRto1mbu1CcE2ZttYF8DF8DEsYJoVEyU_T8j1MCebAdtexkpjQBjOJOmK5Fp9BZSOBjlpzMoO1Wi08UUJQ9kZoxECrdr_f9yDdADphxW-Jq3FLik4Jx0iHKz0P2YHq4U22Nga0wkec_zws2EozK1R6NR0TVOEeQg4FVXHuzZs03xWC9Ff1nTqOVTCWXw0zcu0JMMifyKPd2nhJUpWEklQ1PWL6zSoL3K_CI7vK7S1lNIKWy0Mh-nLoDdWpcyiaPuxwnip8cTNOC3v_A3KKB1nw0F23c_zJ_Jf0xIIhFz3y7RazBzb4YS3tUkM5wvYnp395uBeaKrzVovE6nn1JcL_y30bdYppntPoCm6Tos4nAx_fjIGvb1ExnOD_5b6k0UN_HH6N0_-e_brJ7mcB-qNR1IngayETSfTyfw

## 📚 Sources

Primary source: Ministry of Road Transport and Highways (MoRTH), *Road Accidents in India 2025*. Figures above are as reported in the linked coverage. 
