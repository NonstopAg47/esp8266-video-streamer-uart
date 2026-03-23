# ESP8266 - PC to TFT OLED ST7735 Video Streamer (TFT_eSPI)
#### Program runs on an ESP8266 and streams images over UART from a pc to a 1.8" TFT OLED ST7735 screen.
## SETUP
* Install [Python 3.9.5](https://www.python.org/downloads/release/python-395/)

* Install [Arduino IDE 2.1.1](https://github.com/arduino/arduino-ide/releases/tag/2.1.1)

* Arduino IDE -> File -> Preferences -> Additional boards manager URLs -> https://arduino.esp8266.com/stable/package_esp8266com_index.json

* Arduino IDE -> Tools -> Board -> esp8266 -> NodeMCU 1.0 (ESP-12E Module)

* Arduino IDE -> Tools -> Upload Speed -> 912600

* Arduino IDE -> Tools -> CPU Frequency -> 160 MHz

* Arduino IDE -> Sketch -> Include Libraries -> Manage Libraries ->
	* Install `TFT_eSPI by Bodmer`

* Arduino IDE -> File -> Preferences -> Sketchbook location -> Go to that directory -> libraries ->
	* TFT_eSPI -> Replace `User_Setup_Select.h`
	* Add `TFT_eSPI_NonstopAG47_Setups/` inside libraries

* Setup and activate env if preferred

## MAIN
### PREPROCESSING
* Run `./preprocess.sh "path_to_input_video" "path_to_temp_dir" "interval" "path_to_output_dir"`

    * Eg: `./preprocess.sh "C:/Users/Desktop/project/ironman.mp4" "C:/Users/Desktop/project/temp_dir" "20" "C:/Users/Desktop/project/"`

* Edit `stream.py` with correct COM port (can be viewed from device manager)

* Run `video_streamer/video_streamer.ino` and `stream.py`

## NOTE
> I use git bash on windows to run .sh
>
> Interval alters FPS and speed of video
>
> Path to output dir is project path
>
> Delete temp directory after running `preprocess.sh`