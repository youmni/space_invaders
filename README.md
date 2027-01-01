# Space Invaders

**The retro game from past**


## Overview

For the course 'Structuur van Computerprogramma's 2' I had to develop my own implementation of Space Invaders. It is playable on an ESP32 M5StickC controller. 

---

## Core Capabilities

- **Spaceship**  
  - Can fully move on the screen using accelerometer
  - Can shoot bullets while pressing the A button

- **Enemies**  
  - 4 different types of enemies
  - Each enemy has its own speed, shooting speed, lives and reward.
  - Big boss that appears when the spaceship has defeated 10 enemies

- **Persistence**  
  - **Save:** the current state is saved to the EEPROM
  - **Load:** the current state is overwritten with what was saved to the EEPROM by a previous save

---

## Persistence

- **56 bits**  
  - saved: 1 bit
  - stage: 2 bits
  - enemy kill count: 4 bits
  - spawn counter: 8 bits
  - spaceship x: 8 bits
  - spaceship y: 8 bits
  - spaceship lives: 4 bits
  - spaceship score: 16 bits
  - enemy length: 5 bits

- **29 bits** for each enemy
  - enemy x: 8 bits
  - enemy y: 8 bits
  - enemy timer: 8 bits
  - enemy type: 2 bits
  - enemy lives: 3 bits

## Author

**Youmni Malha**  
[@Youmni](https://github.com/Youmni)
