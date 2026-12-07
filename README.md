
# 30-Track-RFID-Card-Triggered-MP3-Player
Plays up to 30 audio files each one triggered by presenting a pre-programmed RFID card.  
PLATFORM: Arduino Uno and Arduino IDE  
CODE: RFID_CARD_TRIGGERED_MP3_PLAYER_V1.0.ino  
November 2026  
by Oldmaker49  
<img width="682" height="739" alt="MP3 PLAYER copy" src="https://github.com/user-attachments/assets/8f75fda6-9a83-4fcd-8bdd-4f170418b782" />

## INTRODUCTION
The RFID PLAYER enables mp3 (or wav) audio files to be played when standard RFID cards are touched on the device.  
The unit is able to up to play 30 audio tracks each one selectable by a RFID card. Each audio track is assigned to a corresponding RFID Unique Identification Number (UID) and played when that card is touched on the unit.  
The RFID cards are programmed in sequence (1 up to 30) by presenting each card in turn to the unit card reader and assigned to audio files in the order they are programmed.    
The audio files are stored on a SD card and numbered according to the index number assigned to each card.  
The player is also able to play the stored files in random order.  

## HARDWARE  
MPU: Arduino UNO or any ATmega328P development board.  

MP3 player: DY - HV20T - 8 input Triggerable with audio amplifier. (see DY-HV20T- 8 input triggered MP3 Player.pdf)
<img width="992" height="509" alt="DY-HV20T MP3 Player" src="https://github.com/user-attachments/assets/f53c4e76-547d-4acd-ba2c-4fe257c973c7" />

RFID  card reader: RC 522 RFID card reader breakout module 
for use with RFID Cards ISO 14443A 13.56MHz M1 S50.  
Audio file storage: Micro SD card up to 32GB.  
Stereo phono output.  
Mono speaker output (4ohm/20W 8ohm/10W)
Power Supply: 9v - dc adapter

## SOFTWARE  
Arduino IDE 2.3.11  
Arduino Boards Manger - AVR Boards 1.8.8  
Additional Libraries:  
MFRC522.h 1.4.12  
NoDelay.h 2.2.0  
Button2.h 2.7.0  


## MAIN FEATURES  
Plays up to 30 audio tracks stored on the MP3 player SD Card.   
Tracks to be played are selected using pre-programmed standard RFID cards. Corresponding audio tracks to be played are held on the MP3 player SD card with file names 00001.mp3 to 00030.mp3  
RFID UIDs are programmed by placing the cards on the unit one by one when in PROGRAM MODE. The first card to be programmed will be assigned to audio file number 00001.mp3, the second to file number 00002.mp3 and so on.  
The card information is held in EEPROM and is retained when the unit is switched off.  
The player can also play the stored audio files in random order.  
The player is powered using a 9v dc adapter.  
The player has a stereo phono output and a mono speaker output  

## OPERATING INSTRUCTIONS  

### 1. START UP  
Power up the unit by plugging the 9v adapter - the GREEN LED indicated that the player is ready to play audio files when selected by the RFID cards. If the unit has no cards programmed then it will enter PROGRAMM MODE and the RED LED will flash. To PROGRAM the cards see 3) below.

### 2. PLAYING A TRACK  In PLAY MODE  
The GREEN LED is displayed on power up indicating that it is ready to play tracks when the cards are presented. They must be programmed first (see 3) below. To play a track hold the pre-programmed card on the player and the RED LED will light momentarily to indicate that the card has been read correctly. The YELLOW - PLAYING LED will switch on and will turn off at the end of the track. If another card is presented while the current track is playing will be interrupted and the new track will play. To STOP the currently playing track before the end click the RESET/STOP button. 

### 3. PROGRAMMING the CARDS  
To assign the RFID cards to the tracks to be played PROGRAM - MODE must be selected.
To select PROGRAM MODE - press and hold the PROG BUTTON while pressing and releasing the RESET BUTTON - When the RED Program LED switches on release the PROGRAM Switch. 
The RED PROGRAM MODE LED will flash - it is now ready to read the RFID cards in order of track Number 1 to 30.
Hold the card to be programmed over the reader and the RED LED will stop flashing momentarily to indicate that             the card has been programmed.
The RED LED will flash again ready for the next card to be presented and read.
Repeat for all of the cards you want to program in the order 1, 2, 3 ----- 30. Not all tracks need to be programmed if not required.
Click the STOP/RESET button to exit PROGAM MODE and start playing tracks. 
If 30 cards have been programmed the unit will automatically stop programming and enter PLAY MODE

### 4. ORGANISING AUDIO FILES ON THE SD CARD  
The audio files of the tracks to be played are held on the SD card. Make sure that file numbers match the order in which the cards were programmed. i.e. the first card to be programmed will play file 00001.mp3 the second card to be programmed will play file 00002.mp3 etc.  
#### IMPORTANT The file 00031.mp3 (provided in the build) should always be stored on the SD card. It is a short blank track selected when the currently playing track is to be terminated before it has finished playing.
Power off the unit before removing the memory card power up the unit after re-inserting.

### 5. RANDOM PLAY  
To start playing click the PROG/RANDOM button when the player is in PLAY MODE and not currently playing a track. This will play the stored files in random order. This order is changed each time RANDOM PLAY is selected. The GREEN LED will flash when in RANDOM MODE.
To STOP playing and return to PLAY MODE click the RESET/STOP BUTTON. 
When all the tracks have been played the player returns to PLAY MODE.

## TECHNICAL DETAILS
### IMPORTANT:  
### The MP3 audio files to be played are selected using the trigger inputs of the DY-HV20T MP3 Player module set to I/O INTEGRATED MODE 0.  This mode is selected on the MP3 player module by switching the 3 DP switches to OFF (0).

Audio files 1 to  31 are selected using trigger inputs I/O 0 (lsb) to I/O 4 connected to D3(lsb) to D7 of the Arduino UNO respectively.
These inputs are  active Low. Inputs 5 to 7 are held HIGH by leaving them disconnected. 
The trigger signal are held LOW momentarily in order to play the corresponding track.
MPU outputs  D3 (LSB) to D7 (MSB) are controlled via the MPU PORTD register

