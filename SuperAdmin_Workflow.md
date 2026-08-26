                    SUPER ADMIN
                         │
       ┌─────────────────┼─────────────────┐
       │                 │                 │
    HOSPITALS           USERS             DEVICES
       │                 │                 │
       ↓                 ↓                 ↓
    Hospital A          Patient 01        ESP32-001
    Hospital B          Patient 02        ESP32-002
    Hospital C          Patient 03        ESP32-003
       │
       └───────────────┐
                       ↓
                EMERGENCY EVENTS
                       │
              ┌────────┴────────┐
              ↓                 ↓
           DRONE             AMBULANCE
