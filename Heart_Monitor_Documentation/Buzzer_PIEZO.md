# Buzzer PIEZO

- The Buzzer_PIEZO.c and Buzzer_PIEZO.h files control the sound of the piezo buzzer during different events.  There are currently 4 events: Boot, PPG activated, Alarm and low prorioty events.
 - **`Audio_BOOT`: This is the sound the Buzzer is gonna make when the device is turned on
 - **`Audio_PPG`: This is the sound the Buzzer is gonna make when the device initializes heart rate and SP02 readings
 - **`Audio_Alarm`: This is the sound of the alarm set by a user
 - **`Audio_EVENT`: For low priority events