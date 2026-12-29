# 🅿️ Smart Parking Slot Counter

A Digital Electronics and Logic Design (DELD) project that counts cars entering and leaving a car park and shows the parking status without manual counting.

## Hardware Model
- Arduino Uno
- 2 × IR sensors (entry and exit)
- SG90 micro servo as the gate barrier
- 16×2 LCD showing the slots left
- Breadboard and jumper wires

The IR sensors detect vehicles, the servo operates the barrier and the LCD updates the number of free slots. The model has 4 parking slots.

![Hardware model](Smart_parking_slot_counter_image_.jpeg)

## Web Simulation
`Smart_parking_slot_counter.html` simulates a 9-bay car park built with digital logic ICs:
- 74LS192 up/down counter
- 74LS47 seven-segment decoder
- Logic gates that stop the count going above 9 or below 0
- FULL indicator and buzzer

It includes a live car park view, event log, K-map and logic equations. Download the file and open it in a browser.

## Demo
[Watch the video](Smart_parking_slot_counter_video.mp4)

## Team
- Kunal Gandhakte
- Omkar Parekar
- Yash Kalmegh
- Kiran Patil

First year, Software Engineering, MIT AOE, Puneng, MIT AOE, Pune
