# Lightweight Process Scheduling & Isolation Simulator for Edge Systems

## 📌 Overview
This project simulates process scheduling and isolation in resource-constrained edge environments. It demonstrates how different scheduling strategies impact system performance while maintaining lightweight design principles.

---

## 🎯 Objectives
- Implement CPU scheduling algorithms (Priority Scheduling, Dynamic Selection)
- Simulate process isolation using memory constraints
- Evaluate system performance using standard OS metrics
- Maintain a lightweight design suitable for edge systems

---

## ⚙️ Features
- Dynamic scheduler (auto-selects best algorithm)
- Priority-based scheduling
- Process isolation using memory constraints
- Performance metrics:
  - Average Waiting Time
  - Average Turnaround Time
  - CPU Utilization
- Gantt chart visualization (text-based)
- Demo mode and user input mode
- Structured dashboard-style output

---

## 🧠 System Design

### Modules:
- `main.c` → User interaction and dashboard
- `process_manager.c` → Scheduling logic
- `memory_manager.c` → Memory allocation & isolation

---
