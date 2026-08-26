# MEDI_WING

> **ESP32 + Smartwatch + Android + Firebase emergency monitoring
> platform**

Smart Medical Watch is an educational/startup prototype that connects a
wearable device and ESP32-based sensor system to an Android application
and Firebase backend.

The system continuously receives health and activity telemetry,
classifies the patient's current state into **GREEN, YELLOW, or RED**,
and provides different levels of response.

The central idea is **early intervention**:

``` text
SMARTWATCH / SENSORS
        ↓
       ESP32
        ↓
   Firebase Backend
        ↓
 Health State Engine
        ↓
 ┌──────┼───────┐
 ▼      ▼       ▼
GREEN  YELLOW   RED
Normal Warning Emergency
         │        │
         ▼        ▼
      Hospital   Hospital
      Monitoring Emergency
                   │
             ┌─────┴─────┐
             ▼           ▼
          🚁 Drone     🚑 Ambulance
```

------------------------------------------------------------------------

# 1. Project Vision

Smart Medical Watch is designed to demonstrate how a connected wearable
can help identify potentially dangerous situations before they become
critical.

The system monitors:

-   Heart rate
-   Blood oxygen (SpO₂)
-   Temperature
-   Movement/activity
-   Fall detection
-   GPS location
-   Device battery
-   Device connectivity

The application then presents the information to three different roles:

### Patient / User

Can monitor their own device and health information and trigger SOS.

### Hospital / Emergency Control

Can monitor assigned patients, especially patients entering the **YELLOW
warning stage**, and initiate a drone or ambulance response when a
patient reaches a critical state.

### Administrator

Can manage the overall platform, users, hospitals, devices, emergencies,
and response operations.

------------------------------------------------------------------------

# 2. Technology Stack

## Mobile Application

-   Android Studio
-   Kotlin
-   Jetpack Compose
-   Android Architecture Components
-   Coroutines
-   Firebase Android SDK

## Backend

-   Firebase Authentication
-   Cloud Firestore
-   Firebase Realtime Database where low-latency state is useful
-   Cloud Functions
-   Firebase Cloud Messaging (FCM)
-   Firebase Storage if file/document storage is required

## Hardware

-   ESP32
-   Smartwatch / wearable interface
-   MAX30102
-   MPU6050
-   DS18B20
-   GPS module

## Communication

Possible wearable-to-backend flow:

``` text
Wearable
   ↓
ESP32
   ↓
Wi-Fi / BLE gateway
   ↓
Backend
   ↓
Firebase
   ↓
Android application
```

The exact smartwatch-to-ESP32 communication method can be finalized
according to the selected hardware.

------------------------------------------------------------------------

# 3. System Architecture

``` text
                         ┌─────────────────────┐
                         │ SMART MEDICAL WATCH │
                         │     WEARABLE        │
                         └──────────┬──────────┘
                                    │
                             BLE / Sensors
                                    │
                                    ▼
                         ┌─────────────────────┐
                         │       ESP32         │
                         │  Device Controller  │
                         └──────────┬──────────┘
                                    │
                                  Wi-Fi
                                    │
                                    ▼
                    ┌──────────────────────────────┐
                    │          FIREBASE            │
                    │                              │
                    │ Authentication               │
                    │ Firestore                    │
                    │ Realtime Database            │
                    │ Cloud Functions              │
                    │ Cloud Messaging             │
                    └──────────────┬───────────────┘
                                   │
                    ┌──────────────┼──────────────┐
                    ▼              ▼              ▼
              USER APP       HOSPITAL APP      ADMIN APP
                    │              │              │
                    │              │              │
                    ▼              ▼              ▼
              Own Health      Patient List    System Control
              Device          Yellow Alerts   Users
              SOS             Red Alerts      Hospitals
                              Location        Devices
                              Response        Emergencies
                                   │
                              ┌────┴────┐
                              ▼         ▼
                           DRONE     AMBULANCE
```

------------------------------------------------------------------------

# 4. Application Roles

The application uses three main roles.

``` text
USER
HOSPITAL
ADMIN
```

Every authenticated account should have an associated role.

The role must be enforced by the backend and Firebase security rules,
not only by hiding screens in the Android application.

------------------------------------------------------------------------

# 5. User / Patient Application

## 5.1 Login

The user logs in using Firebase Authentication.

Possible authentication methods:

-   Email/password
-   Phone authentication
-   Google authentication, if required later

After authentication, the user is redirected to the User Dashboard.

------------------------------------------------------------------------

# 6. User Dashboard

The user should see only information related to their own account and
wearable.

Main sections:

``` text
SMART MEDICAL WATCH

Device Status
Health Status
Live Vitals
Activity
GPS
Battery
Recent Alerts
Emergency SOS
```

Example:

``` text
SMART MEDICAL WATCH

WATCH
● CONNECTED

ESP32
● ONLINE

BATTERY
87%

GPS
● LOCKED


HEART RATE
72 BPM
NORMAL

SpO₂
98%
NORMAL

TEMPERATURE
36.8°C
NORMAL

ACTIVITY
Walking

FALL DETECTION
No Fall


SYSTEM STATUS
● NORMAL
```

------------------------------------------------------------------------

# 7. Green / Yellow / Red Health State

The system has three prototype states.

## GREEN --- NORMAL

The system currently has no detected warning condition.

Example:

``` text
SYSTEM STATUS
GREEN

No abnormal event detected.
```

The user remains in normal monitoring.

------------------------------------------------------------------------

## YELLOW --- WARNING

This is one of the most important features of the project.

Yellow means the system has detected a potentially concerning pattern or
abnormal reading that has not yet reached the prototype's emergency
threshold.

Example:

``` text
SYSTEM STATUS
YELLOW — WARNING

Possible abnormal health/activity pattern detected.

Hospital monitoring:
ACTIVE
```

The hospital/control dashboard should receive this warning.

The purpose is to allow **early intervention before RED**.

------------------------------------------------------------------------

## RED --- EMERGENCY

Red means the system has detected a critical prototype condition or the
user has manually activated SOS.

Example:

``` text
SYSTEM STATUS
RED — EMERGENCY

Immediate assistance may be required.

Emergency event:
Possible Fall

Location:
13.0827, 80.2707
```

The hospital receives a high-priority alert.

------------------------------------------------------------------------

# 8. Health-State Logic

The exact thresholds should be configurable rather than permanently
hardcoded into the application.

Conceptual state machine:

``` text
                ┌───────────────┐
                │     GREEN     │
                │    NORMAL     │
                └───────┬───────┘
                        │
                 Warning pattern
                        │
                        ▼
                ┌───────────────┐
                │     YELLOW    │
                │    WARNING    │
                └───────┬───────┘
                        │
                Condition worsens
                 / critical event
                        │
                        ▼
                ┌───────────────┐
                │      RED      │
                │   EMERGENCY   │
                └───────────────┘
```

Possible triggers include:

-   Elevated heart rate
-   Low SpO₂
-   Abnormal temperature
-   Fall detection
-   Unusual movement
-   Multiple abnormal readings together
-   Manual SOS

These are **prototype decision rules**, not clinical diagnostic rules.

------------------------------------------------------------------------

# 9. Yellow-State Hospital Monitoring

The hospital dashboard should prioritize patients in YELLOW.

Example:

``` text
PATIENT MONITORING

PATIENT       STATE       HR      SpO₂
---------------------------------------
USER-001      GREEN       72      98%
USER-002      YELLOW      108     94%
USER-003      RED         125     89%
```

Yellow patients should be visually noticeable without creating
unnecessary alarm.

The hospital operator can open the patient.

Patient details:

``` text
PATIENT: USER-002

STATE
YELLOW

Heart Rate
108 BPM

SpO₂
94%

Temperature
37.4°C

Activity
Unusual

Fall Detection
No Fall

GPS
13.0827, 80.2707

Device
CONNECTED

Battery
78%
```

------------------------------------------------------------------------

# 10. Hospital Dashboard

The hospital/emergency-control application is responsible for monitoring
assigned patients.

Main sections:

``` text
Hospital Overview
Patients
Live Monitoring
Warnings
Emergencies
GPS
Drone
Ambulance
History
```

The hospital should receive realtime updates without manually refreshing
the application.

------------------------------------------------------------------------

# 11. Hospital Warning Workflow

Example:

``` text
Patient
   ↓
Sensor data changes
   ↓
Backend evaluates state
   ↓
YELLOW
   ↓
Firebase update
   ↓
Hospital receives realtime warning
   ↓
Hospital opens patient
   ↓
Hospital monitors condition
```

If the condition returns to normal:

``` text
YELLOW → GREEN
```

If it becomes critical:

``` text
YELLOW → RED
```

------------------------------------------------------------------------

# 12. Red Emergency Workflow

When a patient becomes RED:

``` text
RED DETECTED
     ↓
Emergency Event Created
     ↓
Hospital Notified
     ↓
Latest Health Data Captured
     ↓
GPS Location Captured
     ↓
Hospital Opens Emergency
     ↓
Response Selected
     ├───────────────┐
     ▼               ▼
  DRONE           AMBULANCE
```

The emergency screen should display:

-   Patient ID
-   Emergency type
-   Detection time
-   Heart rate
-   SpO₂
-   Temperature
-   Activity
-   Fall status
-   GPS
-   Device status
-   Battery
-   Latest sensor update

------------------------------------------------------------------------

# 13. Drone Response

The hospital can select:

**DISPATCH MEDICAL DRONE**

Prototype workflow:

``` text
AVAILABLE
    ↓
DISPATCH REQUESTED
    ↓
DISPATCHED
    ↓
EN ROUTE
    ↓
APPROACHING PATIENT
    ↓
ARRIVED
    ↓
SUPPLY DELIVERED
    ↓
MISSION COMPLETE
```

Drone information:

``` text
DRONE STATUS
EN ROUTE

Battery
82%

Distance
6.2 km

ETA
04:32

Location
Current coordinates

Mission
Emergency Supply Delivery
```

The drone feature is a prototype response workflow unless a real drone
system is integrated.

------------------------------------------------------------------------

# 14. Ambulance Response

The hospital can alternatively select:

**REQUEST AMBULANCE**

Prototype workflow:

``` text
REQUESTED
    ↓
DISPATCHED
    ↓
EN ROUTE
    ↓
ARRIVING
    ↓
AT PATIENT LOCATION
    ↓
RESPONSE COMPLETE
```

Display:

-   Ambulance status
-   ETA
-   Patient location
-   Emergency type
-   Dispatch time
-   Response status

This is simulated in the prototype unless connected to a real emergency
service.

------------------------------------------------------------------------

# 15. Admin Dashboard

The Admin has system-level access.

Admin overview:

``` text
TOTAL USERS
TOTAL HOSPITALS
TOTAL DEVICES
ONLINE DEVICES

GREEN
YELLOW
RED

ACTIVE EMERGENCIES

DRONES AVAILABLE
AMBULANCES ACTIVE
```

------------------------------------------------------------------------

# 16. Admin User Management

Admin can:

-   View users
-   Create users
-   Disable users
-   View user profiles
-   Assign devices
-   Assign patients to hospitals
-   View account status

Admin should not casually modify historical sensor readings.

------------------------------------------------------------------------

# 17. Admin Hospital Management

Admin can:

-   Register hospitals
-   Manage hospital accounts
-   Assign hospital staff
-   Assign patients
-   View hospital activity
-   Enable/disable hospital accounts

------------------------------------------------------------------------

# 18. Admin Device Management

Admin can monitor:

``` text
DEVICE ID
DEVICE TYPE
ASSIGNED USER
STATUS
BATTERY
LAST SEEN
FIRMWARE
SENSOR STATUS
```

Example:

``` text
ESP32-001
Patient: USER-001
CONNECTED
Battery: 87%
Sensors: 4/4
Last Seen: 2 seconds ago
```

------------------------------------------------------------------------

# 19. Admin Emergency Management

Admin can view:

-   Active emergencies
-   Resolved emergencies
-   SOS events
-   Yellow-to-red transitions
-   Hospital notifications
-   Drone dispatches
-   Ambulance requests
-   Response times
-   Emergency history

An audit trail should record important administrative actions.

------------------------------------------------------------------------

# 20. Firebase Architecture

Firebase services:

## Firebase Authentication

Handles:

``` text
Login
Registration
Session
Role identity
Account state
```

------------------------------------------------------------------------

## Cloud Firestore

Use Firestore as the primary structured database.

Suggested collections:

``` text
users
hospitals
patients
devices
sensor_readings
health_states
alerts
emergency_events
drone_missions
ambulance_requests
notifications
audit_logs
```

------------------------------------------------------------------------

## Firebase Realtime Database

Use Realtime Database for state that benefits from very fast updates,
such as:

``` text
deviceOnline
currentHeartRate
currentSpO2
currentTemperature
currentActivity
currentLocation
currentHealthState
droneStatus
ambulanceStatus
```

Firestore can remain the historical source of record.

This separation prevents the database from becoming unnecessarily
complicated.

------------------------------------------------------------------------

# 21. Suggested Firestore Data Model

## users

``` text
users/{userId}

name
email
role
phone
hospitalId
createdAt
status
```

Role:

``` text
USER
HOSPITAL
ADMIN
```

------------------------------------------------------------------------

## patients

``` text
patients/{patientId}

userId
patientCode
hospitalId
deviceId
currentHealthState
createdAt
```

------------------------------------------------------------------------

## hospitals

``` text
hospitals/{hospitalId}

name
address
latitude
longitude
status
createdAt
```

------------------------------------------------------------------------

## devices

``` text
devices/{deviceId}

deviceCode
deviceType
patientId
status
battery
firmwareVersion
lastSeen
createdAt
```

------------------------------------------------------------------------

# 22. Sensor Data

Suggested sensor reading document:

``` json
{
  "deviceId": "ESP32-001",
  "patientId": "PATIENT-001",

  "heartRate": 72,
  "spo2": 98,
  "temperature": 36.8,

  "accelX": 0.12,
  "accelY": 0.08,
  "accelZ": 9.72,

  "gyroX": 0.01,
  "gyroY": 0.02,
  "gyroZ": 0.04,

  "activity": "walking",
  "fallDetected": false,

  "latitude": 13.0827,
  "longitude": 80.2707,
  "gpsAccuracy": 8,

  "battery": 87,

  "recordedAt": "server_timestamp"
}
```

------------------------------------------------------------------------

# 23. Health State Document

Do not mix the raw sensor readings with the final health state.

Example:

``` json
{
  "patientId": "PATIENT-001",
  "state": "YELLOW",
  "reason": "Abnormal sensor pattern",
  "confidence": 0.82,
  "createdAt": "server_timestamp"
}
```

Possible values:

``` text
GREEN
YELLOW
RED
```

------------------------------------------------------------------------

# 24. Alerts

Example:

``` json
{
  "patientId": "PATIENT-001",
  "severity": "WARNING",
  "type": "HEALTH_STATE_CHANGE",
  "message": "Patient entered YELLOW state",
  "status": "ACTIVE",
  "createdAt": "server_timestamp"
}
```

Severity:

``` text
INFO
WARNING
CRITICAL
```

------------------------------------------------------------------------

# 25. Emergency Events

Example:

``` json
{
  "patientId": "PATIENT-001",
  "type": "POSSIBLE_FALL",
  "severity": "RED",

  "heartRate": 118,
  "spo2": 94,
  "temperature": 37.1,

  "fallDetected": true,

  "latitude": 13.0827,
  "longitude": 80.2707,

  "status": "ACTIVE",

  "createdAt": "server_timestamp"
}
```

------------------------------------------------------------------------

# 26. Drone Mission

Example:

``` json
{
  "emergencyId": "EMG-001",
  "patientId": "PATIENT-001",

  "status": "EN_ROUTE",

  "battery": 82,
  "distanceKm": 6.2,
  "etaSeconds": 272,

  "createdAt": "server_timestamp"
}
```

------------------------------------------------------------------------

# 27. Ambulance Request

Example:

``` json
{
  "emergencyId": "EMG-001",
  "hospitalId": "HOSPITAL-001",

  "status": "EN_ROUTE",

  "latitude": 13.0827,
  "longitude": 80.2707,

  "etaSeconds": 480,

  "createdAt": "server_timestamp"
}
```

------------------------------------------------------------------------

# 28. Firebase Cloud Functions

Cloud Functions should handle backend logic that should not be trusted
to the Android client.

Potential functions:

``` text
processSensorReading()
evaluateHealthState()
createWarningAlert()
createEmergency()
sendHospitalNotification()
createDroneMission()
createAmbulanceRequest()
updateEmergencyStatus()
```

Example flow:

``` text
ESP32
  ↓
Backend ingestion
  ↓
processSensorReading()
  ↓
evaluateHealthState()
  ↓
GREEN / YELLOW / RED
  ↓
Create alert if necessary
  ↓
Send FCM notification
```

The exact deployment approach can be finalized during implementation.

------------------------------------------------------------------------

# 29. Firebase Cloud Messaging

Use FCM for notifications.

### User

Examples:

``` text
Your device entered WARNING state.
```

``` text
Emergency SOS activated.
```

### Hospital

Examples:

``` text
Patient USER-002 entered YELLOW state.
```

``` text
CRITICAL: Patient USER-003 entered RED state.
```

``` text
Emergency response required.
```

### Admin

Examples:

``` text
New critical emergency detected.
```

``` text
Device ESP32-001 went offline.
```

------------------------------------------------------------------------

# 30. Authentication and Authorization

Use Firebase Authentication for identity.

Do not trust a role supplied by the Android client.

A user's role should be stored securely and enforced by backend security
rules/claims.

Basic permission model:

  Feature                      User   Hospital   Admin
  ----------------------- --------- ---------- -------
  Own health data                 ✓          ✗       ✓
  Assigned patient data           ✗          ✓       ✓
  Own device                      ✓          ✗       ✓
  Hospital patients               ✗          ✓       ✓
  Yellow warnings               Own          ✓       ✓
  Red emergencies               Own          ✓       ✓
  Dispatch drone                  ✗          ✓       ✓
  Request ambulance               ✗          ✓       ✓
  User management                 ✗          ✗       ✓
  Hospital management             ✗          ✗       ✓
  Device management         Limited   Assigned       ✓
  System analytics                ✗   Hospital       ✓

------------------------------------------------------------------------

# 31. Firebase Security

Security is important because health information is sensitive.

Implement:

-   Firebase Authentication
-   Firestore Security Rules
-   Realtime Database Security Rules
-   Role-based authorization
-   Hospital-to-patient authorization
-   HTTPS
-   Server timestamps
-   Backend validation
-   Audit logs

A normal user must never be able to query another patient's health
information simply by changing a patient ID in the application.

A hospital user should only access patients assigned to that hospital.

Admin access should be restricted to authorized administrator accounts.

------------------------------------------------------------------------

# 32. Android Architecture

Recommended architecture:

``` text
UI
 ↓
ViewModel
 ↓
Repository
 ↓
Firebase SDK
 ↓
Firestore / Realtime Database
```

Suggested package structure:

``` text
com.smartmedicalwatch
│
├── auth
│   ├── LoginScreen
│   ├── RegisterScreen
│   └── AuthViewModel
│
├── user
│   ├── UserDashboard
│   ├── LiveMonitoring
│   ├── UserEmergency
│   └── UserHistory
│
├── hospital
│   ├── HospitalDashboard
│   ├── PatientList
│   ├── PatientMonitoring
│   ├── EmergencyScreen
│   ├── DroneScreen
│   └── AmbulanceScreen
│
├── admin
│   ├── AdminDashboard
│   ├── UserManagement
│   ├── HospitalManagement
│   ├── DeviceManagement
│   └── EmergencyManagement
│
├── data
│   ├── models
│   ├── repositories
│   └── firebase
│
├── notifications
│
├── location
│
└── common
    ├── components
    ├── theme
    └── utils
```

------------------------------------------------------------------------

# 33. Demo Mode

The first working version should support **DEMO MODE**.

This allows the complete application to work before the physical ESP32
is connected.

Example:

``` text
DEMO MODE
SIMULATED SENSOR DATA
```

The demo engine can generate:

``` text
Heart rate
SpO₂
Temperature
Activity
Fall events
GPS
Battery
```

Demo scenarios should include:

### Scenario 1 --- Normal

``` text
GREEN
HR: 72
SpO₂: 98%
Temp: 36.8°C
```

### Scenario 2 --- Warning

``` text
YELLOW
HR: 108
SpO₂: 94%
Temp: 37.4°C
```

Hospital receives:

``` text
WARNING — PATIENT ENTERED YELLOW STATE
```

### Scenario 3 --- Emergency

``` text
RED
Fall detected
HR: 125
SpO₂: 89%
```

Hospital receives:

``` text
CRITICAL EMERGENCY
```

Hospital chooses:

``` text
DISPATCH DRONE
```

or:

``` text
REQUEST AMBULANCE
```

This makes the entire project demonstrable even without the hardware.

------------------------------------------------------------------------

# 34. ESP32 Integration

The ESP32 should eventually provide actual sensor telemetry.

Possible data:

``` text
MAX30102
├── Heart Rate
└── SpO₂

MPU6050
├── Accelerometer
├── Gyroscope
└── Fall Detection

DS18B20
└── Temperature

GPS
├── Latitude
├── Longitude
├── Accuracy
└── Speed

ESP32
├── Battery
├── Wi-Fi
├── Connection
└── Device ID
```

The backend should distinguish:

``` text
DEMO DATA
```

from:

``` text
LIVE DEVICE DATA
```

Never display simulated values as real patient measurements.

------------------------------------------------------------------------

# 35. Real-Time Data Flow

Recommended conceptual flow:

``` text
ESP32
   ↓
Sensor packet
   ↓
Secure backend ingestion
   ↓
Validate data
   ↓
Store reading
   ↓
Evaluate health state
   ↓
Update current state
   ↓
Realtime update
   ↓
Android applications
```

Hospital screens should update automatically.

For example:

``` text
09:41:02
GREEN

09:41:05
Heart Rate = 94

09:41:08
Heart Rate = 108

09:41:09
YELLOW

09:41:10
Hospital receives warning

09:41:25
Condition worsens

09:41:26
RED

09:41:27
Hospital receives emergency

09:41:35
Hospital dispatches drone
```

------------------------------------------------------------------------

# 36. GPS

GPS information should be associated with sensor/emergency data.

Store:

``` text
latitude
longitude
accuracy
speed
timestamp
```

During emergencies, the latest known valid location should be attached
to the emergency event.

The hospital dashboard should show:

``` text
PATIENT LOCATION

Latitude
13.0827

Longitude
80.2707

Accuracy
±8 m

Last Update
2 seconds ago
```

------------------------------------------------------------------------

# 37. Emergency Timeline

Every emergency should have a timeline.

Example:

``` text
12:42:01
Possible fall detected

12:42:02
Sensor pattern evaluated

12:42:03
Patient entered RED

12:42:04
GPS acquired

12:42:05
Hospital notified

12:42:18
Hospital acknowledged

12:42:25
Drone dispatched

12:46:57
Drone arrived

12:48:20
Supply delivered

12:55:00
Emergency resolved
```

This timeline is useful for both the hospital dashboard and admin
dashboard.

------------------------------------------------------------------------

# 38. User Experience

## User should answer:

"Am I okay?"

The dashboard should immediately show:

``` text
GREEN
YELLOW
RED
```

along with current vitals.

## Hospital should answer:

"Which patient needs attention right now?"

The dashboard should prioritize:

``` text
RED
↓
YELLOW
↓
GREEN
```

## Admin should answer:

"Is the entire platform operating correctly?"

The dashboard should show:

``` text
Users
Hospitals
Devices
Connectivity
Warnings
Emergencies
Drone missions
Ambulances
System health
```

------------------------------------------------------------------------

# 39. Design Direction

The Android UI should not look like a generic AI-generated healthcare
app.

Avoid:

-   excessive glass cards
-   excessive gradients
-   excessive neon
-   purple AI aesthetics
-   unnecessary animations
-   giant cards
-   random charts
-   decorative medical icons
-   generic hospital stock imagery

The design should feel:

-   professional
-   technical
-   calm
-   trustworthy
-   hardware-oriented
-   modern
-   responsive

The wearable is the central product.

------------------------------------------------------------------------

# 40. Medical Safety / Prototype Disclaimer

The system is an educational/prototype project.

It must not claim:

-   medical certification
-   clinical diagnostic accuracy
-   guaranteed emergency detection
-   autonomous medical treatment
-   autonomous medication administration
-   guaranteed ambulance dispatch
-   guaranteed drone operation

Health-state rules and AI predictions are prototype decision-support
features.

Recommended application disclaimer:

> **Smart Medical Watch is an educational/prototype project and is not a
> certified medical device. Sensor readings, health-state
> classifications, and AI predictions are for demonstration and
> development purposes only and must not be used as a substitute for
> professional medical diagnosis or treatment.**

------------------------------------------------------------------------

# 41. Complete System Workflow

``` text
                    SMARTWATCH
                        │
                        ▼
                      ESP32
                        │
                        ▼
                 SENSOR TELEMETRY
                        │
                        ▼
                     FIREBASE
                        │
                        ▼
                HEALTH STATE ENGINE
                        │
          ┌─────────────┼─────────────┐
          ▼             ▼             ▼
       GREEN         YELLOW          RED
       Normal        Warning       Emergency
                        │             │
                        ▼             ▼
                   HOSPITAL        HOSPITAL
                   MONITORING      ALERT
                        │             │
                        │       ┌─────┴─────┐
                        │       ▼           ▼
                        │     DRONE      AMBULANCE
                        │       │           │
                        └───────┴───────────┘
                                │
                                ▼
                         RESPONSE TRACKING
                                │
                                ▼
                        EMERGENCY RESOLVED
```

------------------------------------------------------------------------

# 42. Development Phases

## Phase 1 --- Firebase Foundation

-   Create Firebase project
-   Configure Android app
-   Firebase Authentication
-   Firestore
-   Security Rules
-   Initial user roles

## Phase 2 --- User App

-   Login
-   User profile
-   Dashboard
-   Live health metrics
-   Device status
-   SOS
-   History

## Phase 3 --- Hospital App

-   Hospital login
-   Patient list
-   Green/Yellow/Red states
-   Live patient monitoring
-   Warning notifications
-   Emergency screen

## Phase 4 --- Admin App

-   Admin login
-   System overview
-   User management
-   Hospital management
-   Device management
-   Emergency management

## Phase 5 --- Realtime

-   Realtime sensor state
-   Firebase listeners
-   Notifications
-   Yellow alerts
-   Red alerts

## Phase 6 --- Emergency Response

-   GPS
-   Drone workflow
-   Ambulance workflow
-   Response tracking
-   Emergency timeline

## Phase 7 --- Hardware

-   ESP32
-   MAX30102
-   MPU6050
-   DS18B20
-   GPS
-   Live telemetry

## Phase 8 --- Testing

-   Authentication tests
-   Security rule tests
-   Demo-mode tests
-   Sensor-data tests
-   Yellow transition tests
-   Red transition tests
-   Hospital notification tests
-   Drone/ambulance workflow tests
-   Offline/reconnection tests

------------------------------------------------------------------------

# 43. MVP

The first demonstration does NOT need every advanced feature.

The minimum viable prototype should be:

``` text
Firebase Login
      ↓
User Dashboard
      ↓
Simulated Sensor Data
      ↓
GREEN / YELLOW / RED
      ↓
Hospital Dashboard
      ↓
Hospital sees YELLOW
      ↓
Condition becomes RED
      ↓
Hospital receives alert
      ↓
Hospital chooses:
    Drone / Ambulance
      ↓
Response workflow
      ↓
Emergency resolved
```

Once this works reliably, connect the physical ESP32.

------------------------------------------------------------------------

# 44. Definition of Done

The prototype can be considered functional when:

-   [ ] User can authenticate.
-   [ ] Hospital can authenticate.
-   [ ] Admin can authenticate.
-   [ ] Roles are enforced.
-   [ ] User sees only their own data.
-   [ ] Hospital sees authorized patients.
-   [ ] Admin can see system-level information.
-   [ ] Demo sensor data updates automatically.
-   [ ] Patient can enter GREEN state.
-   [ ] Patient can enter YELLOW state.
-   [ ] Hospital receives YELLOW warning.
-   [ ] Patient can enter RED state.
-   [ ] Hospital receives RED emergency.
-   [ ] Emergency includes latest sensor data.
-   [ ] Emergency includes GPS location.
-   [ ] Hospital can dispatch prototype drone.
-   [ ] Hospital can request prototype ambulance.
-   [ ] Response status updates in realtime.
-   [ ] Emergency can be resolved.
-   [ ] Emergency history is stored.
-   [ ] Device status is displayed.
-   [ ] Firebase security rules prevent unauthorized access.
-   [ ] Demo data is clearly labeled.
-   [ ] Live ESP32 integration can replace demo data.

------------------------------------------------------------------------

# 45. Final Product Story

The final product should communicate one simple idea:

> **The Smart Medical Watch watches over the patient continuously,
> identifies a potential problem early, gives the hospital a chance to
> intervene during the YELLOW stage, and escalates to a RED emergency
> response when necessary.**

The complete story is:

``` text
MONITOR
   ↓
UNDERSTAND
   ↓
WARN
   ↓
INTERVENE
   ↓
ESCALATE
   ↓
RESPOND
   ↓
RESOLVE
```

The smartwatch is the data source.

The ESP32 is the device controller.

Firebase is the backend infrastructure.

The Android application is the interface.

The hospital is the human decision-maker.

The drone and ambulance are prototype emergency-response options.

The system is designed to assist emergency response, not replace medical
professionals.
