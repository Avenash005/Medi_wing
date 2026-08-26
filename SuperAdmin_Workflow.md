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




### USER/PATIENT WORKFLOW

                         USER / PATIENT
                               │
                               ↓
                       REGISTER / LOGIN
                               │
                               ↓
                     CONNECT SMART WATCH
                               │
                               ↓
                         ESP32 WATCH
                               │
              ┌────────────────┼────────────────┐
              ↓                ↓                ↓
          MAX30102          MPU6050          DS18B20
              │                │                │
              ↓                ↓                ↓
        Heart Rate +       Motion +         Temperature
            SpO₂          Fall Detection
              │                │                │
              └────────────────┼────────────────┘
                               ↓
                         SENSOR DATA
                               │
                               ↓
                        ANDROID APP
                               │
                    ┌──────────┴──────────┐
                    ↓                     ↓
              NORMAL STATE           WARNING STATE
                    │                     │
                    ↓                     ↓
             Keep Monitoring        Notify User
                                          │
                                          ↓
                                  Continue Monitoring
                                          │
                                          ↓
                                  EMERGENCY STATE
                                          │
                         ┌────────────────┼────────────────┐
                         ↓                ↓                ↓
                     GPS LOCATION     SENSOR DATA       EMERGENCY TYPE
                         │                │                │
                         └────────────────┼────────────────┘
                                          ↓
                                  EMERGENCY REPORT
                                          │
                                          ↓
                                      FIREBASE
                                          │
                                          ↓
                                   HOSPITAL SYSTEM
