# Saccade-Painting
Using DotStar light strips to create images that can only be seen while saccading across the LED strip.
Hardware

## Core Hardware

| Item                             | Cost               | Count | Relevant Specs                                                                                                                                                                                                     |
| -------------------------------- | ------------------ | ----- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| Arduino UNO R3            | \$27 (Provided)    | 1     | Hardware SPI: Yes<br><br>I/O Voltage: 5v<br><br>DC Current Per I/O Pin: 20mA<br><br>Clock Speed: 16MHz                                                                                                             |
| Adafruit Dotstar 144 LED/m | \$49.95 (Provided) | 1     | Density: 144 LEDs/meter<br><br>Max Draw Per LED: ~60mA<br><br>I/O Type: SPI<br><br>Data Clock Rate Max: 32MHz<br><br>PWM Rate: 20KHz<br><br>Individual LED: APA103<br><br>Memory: 2KB SRAM, 32KB FLASH, 1KB EEPROM |
| 5v 10A External Power Supply     | ?? (Provided)      | 1     | Voltage: 5v<br><br>Amps: 10A                                                                                                                                                                                       |

## Connections
Data and clock were connected via hardware SPI to pins 11 and 13 on the Arduino UNO respectively. Since the Adafruit Dotstar LEDs draw more power than the Arduino can handle, an external power supply was required. The external power supply was wired after the Arduino and before the LED strip, sharing the same ground as both. The Adafruit DotStar LEDs Learn page was used as a reference for the wiring.

## Image Pre-Processing
Image Format and Pre-processing
Due to the speed and space constraints I did not have the time allowance or the space allowance to store multiple images nor unprocessed images in the program. The stimuli are stored in individual header files. They are stored in a PROGMEM array of FastLED CRGB objects containing their 24bit RRGGBB hex values. The process of converting any image into the compatible format is as follows:
1.	Select an image
2.	Rotate the image to the right (so that the columns will be row-wise)
3.	Use a converter to convert the image into 72px wide C array of 24bit RGB values
a.	I personally used this converter: https://github.com/notisrac/FileToCArray
4.	Place output into a header file with includes for <avr/pgmspace.h> and <FastLED.h>
5.	Change array to PROGMEM so it populates into flash memory
6.	Change array type to CRGB
7.	Use search and replace to replace “0x” with “CRGB(0x” and “,” with “),” to add the conversion to CRGB structures
a.	Make sure to scroll to the end and add the last remaining closing parenthesis
8.	Include the header file in the sketch and replace the values for X, Y, and IMG with the values from the header

## Resources
- R. Schweitzer, T. Watson, J. Watson, and M. Rolfs, “The joy of retinal painting: A build-it-yourself device for intrasaccadic presentations,” Perception, vol. 48, no. 10, pp. 1020–1025, Aug. 2019. doi:10.1177/0301006619867868 
- https://github.com/richardschweitzer/IntrasaccadicRetinalPainting/blob/master/persistence_of_vision_interface.py
- https://docs.arduino.cc/hardware/uno-rev3/#tech-specs
- https://www.adafruit.com/product/2241#technical-details
- https://learn.adafruit.com/adafruit-dotstar-leds/power-and-connections#step-3004675
- https://github.com/adafruit/Adafruit_DotStar
- https://github.com/FastLED/FastLED
- https://github.com/notisrac/FileToCArray



Inspired by https://github.com/richardschweitzer/IntrasaccadicRetinalPainting/blob/master/persistence_of_vision_interface_onestrip.py
