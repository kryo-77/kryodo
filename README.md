# Kryodo

Kryodo is a self balancing, two wheeled robot. It is inpiered by BD-X droid which was made by Disney.

![isometric front view](images/iso_main.png)

![isometric back view](images/iso_back.png)

## What it is

Kryodo is a self balancing robot which has two wheels.

**PCB IS NOT NEEDED**

It is about 35cm tall. It's legs are static with motors at the bottom. It has a moving head using a pan-tilt servo mechanism. 

We can control this robot either using WIFI or having it move around on its own using open-cv. The head has a ESP32-CAM module inside which streams to your PC which takes care of the open-cv.
I plan to make a custom handheld controller to control this bot as well. 

It has an ESP32-DevKit-V1 as the main microcontroller which connects to a MPU6050 which measures angle. It uses two 300rpm motors and wheels of 7cm diameter, which provide enough speed and control to move the bot fast and steady. 

I've used two MG996R servos for pan-tilt mechanism for the bot as it gives the bot a lot of expressions. There are also two more SG90 servos on the back of the head which control the "ears" for even more expressions. I got this idea from BD-X droid made by Disney.


## Why I made it

I had always wanted to make a self balancing robot, but the usual rectangular box looking robots with no enclouser didn't fit my style. A few years ago I saw BD-X droid which looked very cool, and it fit my style. 

I wanted to make something like that but on my own, but it felt too complex the last few years but finally I got the chance to push myself and make this robot for a HackClub event. I wanted to make this for so long but due to its complexity, I procrastinated so much I forgot about it till a few weeks back.

## How it works

A ESP32-DevKit-V1 controls these things:
- 1x MPU6050 - tilt measure
- 2x BTS7960 motor driver
- 2x 300rpm motors.
- 1x PCA9685 - connects with 4 servos (2x MG996R & 2x SG90)
- WS2812b leds - cosmetic
- 0.91in oled - cosmetic
- 1.3in oled - cosmetic

_(Why encoder motors: Motors also have encoders which give me position and proper speed feedback. Normal motors also have slight differeneces from each other which makes tuning more tedious so having proper feedback helps. Also it helps bot stand upright as the MPU6050 can detect it standing up but not if its staying in one place.I plan to use this to make a digital model and have it update real time.)_

The two oleds are on different pins on the devkit so they dont interfere with each other as they share the same address.

![front bot view](images/canva/4.png)

Here's how the back side looks like of the head: 

![head back view](images/canva/3.png)
The SG90servos control ears.

![iso front bot view](images/canva/1.png)

Here's the servo pan tilt mechanism: 

![front bot view](images/canva/2.png)

## File structure

- `images` folder contains all images (extras + readme)
- `cad` folder contains all cad files like .step and .f3z (fusion360).
- `firmware` folder contains two files: `main.ino` for ESP32-DevKit-V1 & `cam.ino` for ESP32-CAM module.

## 3d printing

`cad` folder has a .step file.

Use PETG filament

I would recommend atleast 3 walls for all parts.
The legs need atleast 40-45% infill as they hold the entire body. 

## Assembly
Screws required: (10x) M3 30mm screws, (16x) M2 screws (10-20mm)
**These are screws excluding the ones which come with servo, motors and mount brackets for them.**

### Back side of body (2 parts- body main and body cover)  
4x M2 screws go in the high-lighted area.

<img width="413" height="345" alt="{B161B971-B0EA-4B76-BCDF-6CAD368E4015}" src="https://github.com/user-attachments/assets/6f57600e-34bf-45fc-87aa-b0920dc4abaa" />

### Head (3 parts- head main, head cover, head under)
4x M2 screws go in the highlighted area for head main and head cover parts: 

<img width="1192" height="357" alt="{F569B6D4-77F6-4792-9A29-2EA207DFD8B5}" src="https://github.com/user-attachments/assets/ecbe9669-861b-476b-ae64-ef84b5560b08" />

4x M2 screws go in the highlighted area for head main and head under part:

<img width="1166" height="389" alt="{D978405C-6542-4452-9373-F75AC56F8DFE}" src="https://github.com/user-attachments/assets/8fd869f2-8f00-4986-9246-ef810e08a4cd" />

10x M3 screws (30mm) go in the highlighted area for legs and main body (5x screws left and 5x right side):

<img width="951" height="546" alt="{74CBB777-14DC-40BC-B02D-C502870094EC}" src="https://github.com/user-attachments/assets/67796d6a-e337-4ffa-80c6-aeb84a79989c" />



## Firmware

Proper firmware is remaning as I've not yet assembled the robot physically.

## Wiring schematic

![Wiring schem](images/wiring_schem.png)
![Wiring schem_motors](images/wiring_schem_motors.png.png)

A PCB is optional as I've only used full boards for all the electronic components. They're all connected together using jumper wires.

## BOM

| # | Component | Qty | Use | Price (USD) | Link |
|---|-----------|-----|-----|-------------|------|
| 1 | ESP32 DevKit V1 | 1 | Main microcontroller | ~$5.20 | [Amazon](https://www.amazon.in/ESP32-Board-WiFi-Bluetooth-Development/dp/B0HHMRZ5RJ) |
| 2 | MG996R Servo | 2 | Head pan-tilt movement | ~$3.83 | [Robu](https://robu.in/product/towerpro-mg996r-digital-high-torque-servo-motor/) |
| 3 | Pan Tilt for MG996R | 1 | Head pan-tilt mechanism | ~$1.91 | [Robu](https://robu.in/product/servo-mount-brackets-for-mg995-mg996-servo-motor/) |
| 4 | SG90 Servo | 2 | Ear movement | ~$0.95 | [Robu](https://robu.in/product/towerpro-sg90-9g-mini-servo-9-gram/) |
| 5 | PCA9685 | 1 | Servo control | ~$2.66 | [Robu](https://robu.in/product/16-channel-12-bit-pwmservo-driver-i2c-interface-pca9685-arduino-raspberry-pi/) |
| 6 | ESP32-CAM with MB | 1 | Camera, video stream to PC | ~$7.78 | [Robu](https://robu.in/product/esp32-cam-mb-wifi-bluetooth-development-board-with-ov2640-camera-micro-usb-connection-to-serial/) |
| 7 | 1.3in OLED | 1 | Cosmetic display | ~$3.94 | [Robu](https://robu.in/product/1-3-inch-i2c-iic-oled-4-pin-lcd-module-4pin-with-vcc-gnd-blue/) |
| 8 | 0.91in OLED | 1 | Cosmetic display | ~$2.02 | [Robu](https://robu.in/product/blue-oled-display-module/) |
| 9 | WS2812B LEDs | 1 | Lighting effects | ~$2.69 | [Amazon](https://www.amazon.in/InLightss-Ws2812b-Flexible-Individual-Addressable/dp/B0CXVKBRM8) |
| 10 | 300RPM Motor | 2 | Wheel drive, speed feedback | ~$16.01 | [Robokits](https://robokits.co.in/motors/encoder-dc-servo/high-torque-12v-dc-encoder-motor/dc-12v-300rpm-high-torque-quad-encoder-motor) |
| 11 | BTS7960 Motor Driver | 2 | Motor control | ~$3.52 | [Robokits](https://robokits.co.in/motor-drives-drivers/dc-motor-driver/bts7960-high-power-driver-module-43a?products_id=1859:537de305e941fccdbba5627e3eefbb24/) |
| 12 | MPU6050 | 1 | Orientation, motion sensing | ~$4.80 | [Robu](https://robu.in/product/mpu6050hmc5883lbmp180-10dof-3-axis-gyro-3-axis-acceleration-3-axis-magnetic-field-air-pres/) |
| 13 | 3D Printing | ~10 | Printing legion quote (website is from the printer), ~700g PETG filament used | ~$25.00 | [Printing Legion](https://print.speedhawks.online/slice) |


## To-do
- Work on mounts (!!DONE!!)
- Update wiring schem to include encoder motor wires
- Make a proper controller for the bot (50% done)
