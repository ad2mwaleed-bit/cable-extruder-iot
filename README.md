# 🏭 Cable Extrusion Line IoT & AI Monitoring System

An end-to-end Industrial IoT simulation and monitoring pipeline for **Cable Extruder Line 1**, integrating **ESP32 (Wokwi)**, **MQTT**, **Node-RED** real-time dashboards, **Excel** statistical analysis, and automated AI quality reporting via **n8n + Google Gemini**.

---

## 📁 Project Structure

    cable-extruder-iot/
    ├── wokwi/
    │   ├── diagram.json              # ESP32 hardware wiring & alert indicators
    │   └── extruder_esp32.ino        # Firmware reading temperature, speed, thickness & publishing via MQTT
    ├── node-red/
    │   └── extruder_flow.json        # Node-RED dashboard & CSV data logging flow
    ├── n8n/
    │   └── ai_report_workflow.json   # n8n workflow reading shift logs & generating Gemini AI quality reports
    ├── data/
    │   ├── extruder_log.csv          # Raw telemetry log file
    │   └── extruder_analysis.xlsx    # Statistical KPIs & temperature trend charts
    └── README.md

---

## 🚀 Setup & Run Instructions

### 1. Run Hardware Simulation (Wokwi)

1. Open the `wokwi/` folder in **VS Code** using the **Wokwi Simulator** extension (or upload `diagram.json` and `extruder_esp32.ino` to [Wokwi.com](https://wokwi.com)).
2. Start the simulation to verify that the ESP32 connects to `broker.hivemq.com` and publishes telemetry to `factory/extruder/line1`.

### 2. Run Live Dashboard & Data Logger (Node-RED)

1. Open a terminal in the project root directory and start Node-RED:
   `node-red`
2. Open `http://localhost:1880` in your browser, go to **Menu -> Import**, and import `node-red/extruder_flow.json`.
3. Click **Deploy**, then open the live dashboard at `http://localhost:1880/ui`.
   _(Telemetry is automatically logged using a relative path to `data/extruder_log.csv`)._

### 3. Generate AI Quality Report (n8n + Gemini)

1. Copy the telemetry CSV file into n8n's default allowed local directory using PowerShell:
   `mkdir "$env:USERPROFILE\.n8n-files" -Force; copy "data\extruder_log.csv" "$env:USERPROFILE\.n8n-files\extruder_log.csv"`
2. Start the local n8n server in a separate terminal:
   `npx n8n`
3. Open `http://localhost:5678`, create a new workflow, and import `n8n/ai_report_workflow.json`. In the **Read Extruder Log** node, replace `YOUR_USERNAME` in the file path with your Windows username.
4. Add your **Google Gemini API Key** in the **Google Gemini Chat Model** node, then click **Execute workflow** to generate the shift quality analysis report.
