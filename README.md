# 🏭 Cable Extrusion Line — IoT & AI Monitoring System

![ESP32](https://img.shields.io/badge/ESP32-Wokwi-E7352C?logo=espressif&logoColor=white)
![MQTT](https://img.shields.io/badge/MQTT-HiveMQ-660066?logo=mqtt&logoColor=white)
![Node-RED](https://img.shields.io/badge/Node--RED-Dashboard-8F0000?logo=nodered&logoColor=white)
![Excel](https://img.shields.io/badge/Excel-Power%20Query-217346?logo=microsoftexcel&logoColor=white)
![n8n](https://img.shields.io/badge/n8n-Workflow-EA4B71?logo=n8n&logoColor=white)
![Gemini](https://img.shields.io/badge/Google-Gemini-4285F4?logo=googlegemini&logoColor=white)

![Project cover](docs/images/cover.png)

An end-to-end **Industrial IoT** simulation and monitoring pipeline for **Cable Extruder Line 1**.
Sensor data travels from an **ESP32** (simulated in Wokwi) over **MQTT** to a real-time **Node-RED** dashboard, is logged to CSV, analysed in **Excel**, and finally turned into an **AI-generated shift quality report** by **n8n + Google Gemini**.

---

## 🧭 Architecture

```mermaid
flowchart LR
    A["ESP32 (Wokwi)<br/>Temp · Speed · Thickness<br/>Alarm LED"] -- "MQTT JSON / 1.5 s" --> B(("HiveMQ<br/>Broker"))
    B --> C["Node-RED<br/>Live Dashboard"]
    C --> D[("extruder_log.csv")]
    D --> E["Excel<br/>KPIs & Trend Charts"]
    D --> F["n8n Workflow"]
    F --> G["Google Gemini<br/>AI Quality Report"]
```

## ✨ Features

- **Edge logic on the ESP32**: reads 3 process signals, evaluates quality limits locally and drives an alarm LED, even if the network is down.
- **Real-time dashboard**: gauges with colour zones that match the alarm limits, a colour-coded line-status banner and a 5-minute thermal-stability trend.
- **Data logging**: every reading is stored as a timestamped CSV row for traceability.
- **Statistical analysis**: Excel / Power Query workbook with KPIs and temperature trend charts.
- **AI shift report**: n8n sends the shift log to Gemini, which writes an engineering report in Arabic covering the performance summary, alarm root-cause analysis and setup recommendations.

## 📸 Screenshots

| Live dashboard — normal | Live dashboard — quality alert |
|---|---|
| ![Dashboard normal](docs/images/dashboard_normal.png) | ![Dashboard alert](docs/images/dashboard_alert.png) |

| ESP32 circuit (Wokwi) | Node-RED flow |
|---|---|
| ![Wokwi circuit](docs/images/wokwi_circuit.png) | ![Node-RED flow](docs/images/nodered_flow.png) |

## ⚙️ Process Parameters & Alarm Logic

| Parameter | Signal (ESP32 pin) | Range | Alarm condition |
|---|---|---|---|
| Extruder temperature | GPIO 34 | 160 – 240 °C | `> 215 °C` |
| Line pulling speed | GPIO 35 | 20 – 120 m/min | — (monitored) |
| Insulation thickness | GPIO 32 | 0.80 – 2.50 mm | `< 1.10 mm` or `> 2.10 mm` |
| Alarm LED | GPIO 26 | — | ON while status = `ALERT` |

**MQTT topic:** `factory/extruder/line1`

```json
{ "temp": 201.4, "speed": 68.2, "thick": 1.55, "status": "NORMAL" }
```

## 📊 Sample Session Results (`data/extruder_log.csv`)

| KPI | Value |
|---|---|
| Readings logged | 676 |
| Avg. temperature | 178.8 °C (σ = 26.0) |
| Avg. line speed | 57.3 m/min |
| Avg. insulation thickness | 1.19 mm |
| Readings in ALERT | 236 (34.9 %) |

> These values come from a manual test session, where the potentiometers were swept on purpose to trigger every alarm case.

---

## 📁 Project Structure

    cable-extruder-iot/
    ├── wokwi/
    │   ├── diagram.json              # ESP32 hardware wiring & alert indicators
    │   └── extruder_esp32.ino        # Firmware: reads temperature, speed, thickness & publishes via MQTT
    ├── node-red/
    │   └── extruder_flow.json        # Node-RED dashboard & CSV data logging flow
    ├── n8n/
    │   └── ai_report_workflow.json   # n8n workflow: reads shift log & generates Gemini AI quality report
    ├── data/
    │   ├── extruder_log.csv          # Raw telemetry log file
    │   └── extruder_analysis.xlsx    # Statistical KPIs & temperature trend charts
    ├── docs/images/                  # Screenshots used in this README
    └── README.md

---

## 🚀 Setup & Run Instructions

### 1. Run Hardware Simulation (Wokwi)

1. Open the `wokwi/` folder in **VS Code** using the **Wokwi Simulator** extension (or upload `diagram.json` and `extruder_esp32.ino` to [Wokwi.com](https://wokwi.com) and add the `PubSubClient` library).
2. Start the simulation to verify that the ESP32 connects to `broker.hivemq.com` and publishes telemetry to `factory/extruder/line1`.

### 2. Run Live Dashboard & Data Logger (Node-RED)

1. Install the dashboard nodes once: `npm install node-red-dashboard` (inside your Node-RED user directory), or via **Menu -> Manage palette**.
2. Open a terminal in the project root directory and start Node-RED:
   `node-red`
3. Open `http://localhost:1880` in your browser, go to **Menu -> Import**, and import `node-red/extruder_flow.json`.
4. Click **Deploy**, then open the live dashboard at `http://localhost:1880/ui`.
   _(Telemetry is automatically logged using a relative path to `data/extruder_log.csv`)._

### 3. Generate AI Quality Report (n8n + Gemini)

1. Copy the telemetry CSV file into n8n's default allowed local directory using PowerShell:
   `mkdir "$env:USERPROFILE\.n8n-files" -Force; copy "data\extruder_log.csv" "$env:USERPROFILE\.n8n-files\extruder_log.csv"`
2. Start the local n8n server in a separate terminal:
   `npx n8n`
3. Open `http://localhost:5678`, create a new workflow, and import `n8n/ai_report_workflow.json`. In the **Read Extruder Log** node, replace `YOUR_USERNAME` in the file path with your Windows username.
4. Add your **Google Gemini API Key** in the **Google Gemini Chat Model** node, then click **Execute workflow** to generate the shift quality analysis report.

> [!NOTE]
> The project uses the **public** HiveMQ broker for demo purposes. For a real plant, use a private broker with authentication and TLS.

---

## 🛣️ Future Improvements

- Compute KPIs in an n8n Code node and send only the summary to the LLM (cheaper and more accurate)
- Schedule the AI report at the end of every shift and deliver it by email / Telegram
- Low-temperature alarm, alarm hysteresis and non-blocking firmware (`millis()`)
- Time-series database (InfluxDB) + Grafana for long-term history

## 👤 Author

**Adam Waleed** · [GitHub](https://github.com/ad2mwaleed-bit)
