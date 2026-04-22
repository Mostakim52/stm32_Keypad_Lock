<p align="center">
	<img src="assets/main_image.png" alt="STM32 keypad lock prototype" width="860">
</p>

<h1 align="center">STM32-Based Digital Keypad and IR Remote Lock System</h1>

<p align="center">
	A portfolio-style showcase of a microcontroller-based access control system built around the STM32F103C8T6.
</p>

<p align="center">
	<a href="https://www.linkedin.com/posts/mostakimhossain_smartlock-embeddedsystems-stm32-ugcPost-7351867408078295040-_zPv?utm_source=share&utm_medium=member_desktop&rcm=ACoAAEnBS-8B08NrFQceW0ElAyQM3RtseJUoj84">Live demo on LinkedIn</a>
</p>

## Project Snapshot

This project was developed as part of CSE331 and documented in the project report as an embedded security system that combines keypad authentication, servo-based locking, persistent password storage, display feedback, buzzer alerts, sonar-based wake-up behavior, and IR-based remote unlock control.

| Item | Details |
| --- | --- |
| Platform | STM32F103C8T6 "Blue Pill" |
| Core input | 4x4 keypad |
| Core output | 16x2 LCD, buzzer, servo lock |
| Persistent storage | EEPROM / flash password slots |
| Sensors | IR receiver, ultrasonic sonar sensor |
| Report context | North South University, CSE331, Spring 2025 |

## What It Does

The system starts in a locked state and prompts the user for a passcode. When the correct password is entered, the servo rotates to unlock the mechanism and the display confirms access. The interface also supports password updates, audible feedback for each action, and a proximity-triggered wake-up flow so the LCD is only active when needed.

## Key Highlights

- Password-based access control through a 4x4 keypad
- Persistent password storage across power cycles
- Servo-driven physical locking and unlocking
- LCD status feedback for normal use, success, update, and error states
- Buzzer feedback for keypresses and alerts
- IR-based manual unlock / lock behavior
- Ultrasonic sensor used to wake the display and keypad interface
- Password change mode after successful authentication

## Hardware Stack

| Component | Role |
| --- | --- |
| STM32F103C8T6 | Main controller for logic and peripheral control |
| 4x4 keypad | User password input |
| SG90 servo | Physical lock actuation |
| 16x2 LCD | Status display and user prompts |
| Buzzer | Audio feedback |
| EEPROM | Stores passwords persistently |
| IR sender and receiver | Remote unlock path |
| Ultrasonic sonar sensor | Proximity detection and interface activation |
| Regulated power supply | Stable 5V / 3.3V operation |

## System Flow

1. The lock powers up in a secure state and shows an enter-password prompt.
2. The user enters a stored passcode on the keypad.
3. The system checks the entered value against the saved EEPROM slots.
4. If the match is valid, the servo unlocks and the display confirms success.
5. After unlocking, the user can relock the system or change the password.
6. The IR path and proximity sensing add convenience without changing the core access-control logic.

## Results Reported

- Accurate keypad authentication with real-time feedback
- Reliable servo motion for lock and unlock actions
- Automatic display timeout after inactivity to reduce power use
- Persistent password storage after power loss
- Successful IR-based remote unlocking in the tested setup
- Proximity-based interface activation for better usability

## Limitations And Future Scope

The report also notes a few realistic constraints: fixed-length passwords, limited IR range, SG90 load capacity, and sonar sensitivity in noisy or reflective environments. Good next steps would be multi-user support, stronger remote-authentication logic, and a more robust locking mechanism for heavier doors or enclosures.

## Photo Gallery

| Setup | Interaction |
| --- | --- |
| ![Full setup](assets/main_image.png) | ![Password entry mode](assets/normal_enter_password_mode.jpg) |
| ![Lock hardware](assets/keypad_lock.jpg) | ![Password updated](assets/password_update.jpg) |
| ![IR unlock demo](assets/remote_ir_unlock.jpg) |  |

## Demo

If you want to see it working live, check out the LinkedIn post below:

[Open the LinkedIn demo post](https://www.linkedin.com/posts/mostakimhossain_smartlock-embeddedsystems-stm32-ugcPost-7351867408078295040-_zPv?utm_source=share&utm_medium=member_desktop&rcm=ACoAAEnBS-8B08NrFQceW0ElAyQM3RtseJUoj84)

## Project File

- Main sketch: [stm32_Keypad_Lock.ino](stm32_Keypad_Lock.ino)