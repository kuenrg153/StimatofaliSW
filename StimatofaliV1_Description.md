# Stimatofali SW

## Description
Stimatofali V1 is a small circuit board that is able to share electrical power with other Stimatofali units.
It is powered by a single 3.7V lithium battery cell.
It has two sharing connections (SC) ; these connections can either deliver 24V, 0.5A from a small lithium battery or receive 24V, 0.5A and charge the same battery.
It has a solar input to charge from a 9W, 6V solar panel.
It is controlled by a ESP32-S3 which monitors the voltages and currents and transmits this data via WiFi to an external computer.
The entire board has a common ground.

## Hardware Components

### MCU
Name: ESP32-S3  
Module Datasheet: https://github.com/shpegun60/ESP32-S3-N16R8/blob/main/doc/YD-ESP32-S3-SCH-V1.4.pdf  
Quantity: 1
GPIO Connections:  
1: Output from HP4067 Analog multiplexer  
42: SC1 Reset  
41: SC1 Set  
40: SC2 Reset  
39: SC2 Set  
0: HP4067 Enable
15: HP4067 Address 0  
48: HP4067 Address 1  
47: HP4067 Address 2  
21: HP4067 Address 3  
8: SDA
9: SCL  
3V3: 3V3  
5Vin: 5V  
GND: GND

### Li-Ion Charger
Name: TPS4056  
IC Datasheet: https://datasheet.lcsc.com/lcsc/1809261820_TOPPOWER-Nanjing-Extension-Microelectronics-TP4056-42-ESOP8_C16581.pdf  
Module Datasheet: https://www.javanelec.com/stfiles/getappdocument/1/true/6e203fe4-c888-446f-a2ec-e0751e0fd167.pdf  
Module Guide: https://easyelecmodule.com/tp4056-charging-module-the-ultimate-guide-for-beginners-pros/  
Quantity: 2  
#### Unit 1 Connections:
Input: 5V from Output of MP1584 Unit 1  
Output: Pin 6 of Relay 1  
#### Unit 2 Connections:  
Input: 5V from Output of MP1584 Unit 2  
Output: Pin 6 of Relay 2   

### 24->5V Step-down
Name: MP1584  
IC Datasheet: https://www.monolithicpower.com/en/documentview/productdocument/index/version/2/document_type/Datasheet/lang/en/sku/MP1584EN-LF-Z/document_id/204/  
Module Datasheet: https://buybestelectronic.com/part-image/18407/datasheet/18407.pdf  
Quantity: 2  
#### Unit 1 Connections:  
Input: Pin 11 of Relay 1  
Output: Input of TPS4056 Unit 1  
#### Unit 2 Connections:  
Input: Pin 11 of Relay 2  
Output: Input of TPS4056 Unit 2  

### Step-up
Name: MT3608  
IC Datasheet: https://www.olimex.com/Products/Breadboarding/BB-PWR-3608/resources/MT3608.pdf  
Module Datasheet: https://www.javanelec.com/stfiles/getappdocument/1/true/5f6eb0ed-6e41-472b-9479-adabb33d6e53.pdf  
Module Guide: https://www.instructables.com/DC-DC-Boost-Converter-MT3608/
Quantity: 4 
#### Unit 1 Connections:   
Input: Pin 8 of Relay 1  
Output: Pin 9 of Relay 1  
#### Unit 2 Connections:   
Input: Pin 8 of Relay 2  
Output: Pin 9 of Relay 1  
#### Unit 3 Connections:  
Input: VN3+ of INA3221-0x41  
Output: 5V rail for Stimatofali_V1  
#### Unit 4 Connections:
Input: VN3- of INA3221-0x40
Output: External Load

### Latching Relay
Name: HFD2-003-W-L2-D  
Datasheet: https://source.hongfa.com//pdf/web/viewer.html?file=/Uploads/Product/PDF/HFD2_en.pdf  
Quantity: 2  
#### Unit 1 Connections: 
Pin 1 & 2: 3.3V
Pin 6: Output of TPS4056 Unit 1  
Pin 8: Input of MT3608 Unit 1  
Pin 11: Input of MP1584 Unit 1  
Pin 9: Output of MT3608 Unit 1  
Pin 13: SC 1  
Pin 4: VN1+ of INA3221-0x41  
#### Unit 2 Connections: 
Pin 1 & 2: 3.3V
Pin 6: Output of TPS4056 Unit 2  
Pin 8: Input of MT3608 Unit 2  
Pin 11: Input of MP1584 Unit 2  
Pin 9: Output of MT3608 Unit 2  
Pin 13: SC 2  
Pin 4: VN2+ of INA3221-0x41  

### Solar Charging
Name: MCP73871  
IC Datasheet: https://ww1.microchip.com/downloads/en/DeviceDoc/MCP73871-Data-Sheet-20002090E.pdf  
Module Guide: https://docs.cirkitdesigner.com/component/3c9da063-9259-47b5-a2ab-3a483028b44b/mcp73871  
Quantity: 1  
Connections:  
PWR: VN1+ of INA3221-0x40  
LOAD: VN3+ of INA3221-0x40  
BATT: VN2+ of INA3221-0x40  
GND: GND  

### Current & Volt Sensor
Name: INA3221  
IC Datasheet: https://www.ti.com/lit/ds/symlink/ina3221.pdf  
Module Datasheet: https://www.javanelec.com/stfiles/getappdocument/1/true/8cdd0f72-27b9-4e82-af56-2fb13220acb5.pdf  
Module Guide: https://docs.cirkitdesigner.com/component/add2aaff-6aad-4fc9-53ed-4bfe23e67442/ina-3221-power-monitor
Quantity: 2
#### Unit 1 (INA3221-0x40) Connections:  
3V3: 3V3  
VPU: 3V3
SCL: SCL  
SDA: SDA  
VN3+: LOAD of MCP73871  
VN31: Input of MT3608 Unit 4  
VN2+: BATT of MCP73871, VN1/2/3- of INA3221-0x41
VN2-: Battery+  
VN1+: PWR of MCP73871  
VN1-: SolarPanel+  
  
#### Unit 2 (INA3221-0x41) Connections:  
3V3: 3V3  
VPU: 3V3
SCL: SCL  
SDA: SDA  
VN3+: Input of MT3608 Unit 3
VN2+: Relay Unit 2, pin 4  
VN1+: Relay Unit 1, pin 4  
VN1/2/3-: VN2+ of INA3221-0x40, BATT of MCP73871  

### Analog Multiplexer
Name: HP4067  
IC Datasheet: https://www.ti.com/lit/ds/symlink/cd74hc4067.pdf  
Module Datasheet: https://www.codrey.com/arduino-projects/analog-multiplexer-demultiplexer-primer/  
Module Guide: https://adam-meyer.com/arduino/CD74HC4067
Quantity: 1  
Connections:  
C15: 5V - 50k/50k (Rtop & Rbottom) resistor divider  
C14: 3V3 - 50k/50k resistor divider  
C6: Shared connection 1, LO - VN1+ on INA3221-0x41 with 50k/50k resistor divider  
C5: Shared connection 1, HI - Relay Unit 1 pin 13 with 100k/10k resistor divider  
C4: Shared connection 2, LO - VN2+ on INA3221-0x41 with 50k/50k resistor divider  
C3: Shared connection 2, HI - Relay Unit 2 pin 13 with 100k/10k resistor divider  
C2: Solar Panel - VN1- on INA3221-0x40 with 50k/10k resistor divider
C1: Battery - VN2- on INA3221-0x40 with 50k/50k resistor divider  
C0: External Load - Output of MT3608 Unit 4 with 50k/10k resistor divider  
VCC: 3V3  
GND: GND  
EN: ESP32-S3 Pin 0  
S0: ESP32-S3 Pin 15  
S1: ESP32-S3 Pin 48  
S2: ESP32-S3 Pin 47  
S3:  ESP32-S3 Pin 21  
S16: ESP32-S3 Pin 1  

### Display
Name: GME12864-78  
Module Datasheet: https://galopago.github.io/assets/pdf/096-i2c-oled-display.pdf  
Module Guide: https://www.instructables.com/Monochrome-096-i2c-OLED-display-with-arduino-SSD13/
Quantity: 1  
Connections:
VCC: 3V3  
GND: GND  
SDA: SDA  
SCL: SCL  

## Software Description
The software should be compatible with ESP-IDF or Visual Studio.  
  
The software on the ESP-32 needs to perform the following functions:

### Monitoring
- Monitor the voltages on the HP4067 Analog multiplexer. Scale these readings according to the resistor divider values. This includes 2 High voltage inputs from the sharing connections, 2 Low voltage inputs from the sharing connections, the external load, battery, solar, 5V, and 3.3V 
- Monitor the voltages and currents from the two INA3221 modules; the first is at I2C Address 0x40, the second is at 0x41

### Control
- The Stimatofali_V1 unit should default to recieving power from the sharing connections. If it detects that the High voltage on a sharing connection is less than 12V AND the battery voltage is greater than 4.1V then it should enable that sharing connection by setting the relay. If the battery voltage falls below 4.0V then the relay for that sharing connection should be reset so that the connection is ready to receive power.  

### Display
The OLED display should show the following information:
- If the unit has a valid connection to WiFi and InfluxDB  
- Current and voltage of each sharing connection from VN1 & VN2 on INA3221-0x41. Positive current is receiving, negative current is sending.  
- Current and voltage of the solar connection VN1 on INA3221-0x40  
- Current and voltage of the external load VN3 on INA3221-0x40  

The following data points are monitored but NOT displayed:  
- Current and voltage of internal load VN3 on INA3221-0x41  
- Current and voltage of battery VN2 on INA3221-0x40  
- All voltages from HP4067  

### Logging
All monitored data points should be sent via line protocol to the Influx DB.
This includes:  

- Current and voltage of each sharing connection from VN1 & VN2 on INA3221-0x41. Positive current is receiving, negative current is sending.  
- Current and voltage of the solar connection VN1 on INA3221-0x40  
- Current and voltage of the external load VN3 on INA3221-0x40  
- Current and voltage of internal load VN3 on INA3221-0x41  
- Current and voltage of battery VN2 on INA3221-0x40  
- All voltages (nine in total) from HP4067 - see schematic

Internal ESP-32-S3 data including WiFi RSSI value and total run time.

