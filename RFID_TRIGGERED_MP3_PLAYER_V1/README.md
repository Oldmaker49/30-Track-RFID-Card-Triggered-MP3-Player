RFID_CARD_TRIGGERED_MP3_PLAYER_V1.0

30 TRACK RFID CARD TRIGGERED MP3 PLAYER

Also included in the Code Folder:
00031.mp3 - blank audio file - must be included on the MP3 Player SD card in the list of audio files to be played
Schematic.pdf - Wiring diagram
DY-HV20T- Data Sheet.pdf - Data sheet and operating instuctions for the MP3 Player Module

INTRODUCTION

The RFID PLAYER enables mp3 (or wav) audio files to be played when standard RFID cards are touched on the device.
The unit is able to up to play 30 audio tracks each one selectable by a RFID card. Each audio file is assigned to a corresponding RFID Unique Identification Number (UID) and played when that card is touched on the unit.
The RFID cards are programmed in sequence (1 up to 30) by presenting each card in turn to the unit card reader and assigned to audio files in the order they are programmed. 
The audio files are stored on a SD card and numbered according to the index number assigned to each card.
The player is also able to play the stored files in random order.

HARDWARE
MPU: Arduino UNO or any ATmega328P development board.
MP3 player: DY - HV20T - 8 input Triggerable with audio amplifier. (see DY-HV20T- 8 input triggered MP3 Player.pdf)
RFID  card reader: RC 522 RFID card reader breakout module 
for use with RFID Cards ISO 14443A 13.56MHz M1 S50
Audio file storage: Micro SD card up to 32GB
Stereo phono output.
Mono speaker output (4ohm/20W 8ohm/10W)
Power Supply: 9v - dc adapter

SOFTWARE
Arduino IDE 2.3.11
Arduino Boards Manager - AVR Boards 1.8.8
Additional Libraries:
MFRC522.h 1.4.12
NoDelay.h 2.2.0
Button2.h 2.7.0


MAIN FEATURES
Plays up to 30 audio tracks stored on the MP3 player SD Card. 
Tracks to be played are selected using pre-programmed standard RFID cards. Corresponding audio tracks to be played are held on the MP3 player SD card with file names 00001.mp3 to 00030.mp3
RFID UIDs are programmed by placing the cards on the unit one by one when in PROGRAM MODE. The first card to be programmed will be assigned to audio file number 00001.mp3 , the second to file number 00002.mp3 and so on.   -  
The card information is held in EEPROM and is retained when the unit is switched off.
The player can also play the stored audio files in random order.
The player is powered using a 9v dc adapter.
The player has a stereo phono output and a mono speaker output

OPERATING INSTRUCTIONS

START UP
1) Power up the unit by plugging the 9v adapter - the GREEN LED indicated that the player is ready to play audio files when selected by the RFID cards. If the unit has no cards programmed then it will enter PROGRAMM MODE and the RED LED will flash. To PROGRAM the cards see 3) below.

PLAYING A TRACK
2) In PLAY MODE -The GREEN LED is displayed on power up indicating that it is ready to play tracks when the cards are presented. They must be programmed first (see 3) below. To play a track hold the pre-programmed card on the player and the RED LED will light momentarily to indicate that the card has been read correctly. The YELLOW - PLAYING LED will switch on and will turn off at the end of the track. If another card is presented while the current track is playing will be interrupted and the new track will play. To STOP the currently playing track before the end click the RESET/STOP button. 

PROGRAMMING the CARDS
3) To assign the RFID cards to the tracks to be played PROGRAM - MODE must be selected.
To select PROGRAM MODE - press and hold the PROG BUTTON while pressing and releasing the RESET BUTTON - When the RED Program LED switches on release the PROGRAM Switch. 
The RED PROGRAM MODE LED will flash - it is now ready to read the RFID cards in order of track Number 1 to 30.
Hold the card to be programmed over the reader and the RED LED will stop flashing momentarily to indicate that the card has been programmed.
The RED LED will flash again ready for the next card to be presented and read.
Repeat for all of the cards you want to program in the order 1, 2, 3 ----- 30. Not all tracks need to be programmed if not required.
Click the STOP/RESET button to exit PROGAM MODE and start playing tracks. 
If 30 cards have been programmed the unit will automatically stop programming and enter PLAY MODE

ORGANISING AUDIO FILES ON THE SD CARD
The audio files of the tracks to be played are held on the SD card. Make sure that file numbers match the order in which the cards were programmed. i.e. the first card to be programmed will play file 00001.mp3 the second card to be programmed will play file 00002.mp3 etc.
The file 00031.mp3 (provided in the build) should always be stored on the SD card. It is a short blank track selected when the currently playing track is to be terminated before it has finished playing.
Power off the unit before removing the memory card power up the unit after re-inserting.

RANDOM PLAY
To start playing click the PROG/RANDOM button when the player is in PLAY MODE and not currently playing a track. This will play the stored files in random order. This order is changed each time RANDOM PLAY is selected. The GREEN LED will flash when in RANDOM MODE.
To STOP playing and return to PLAY MODE click the RESET/STOP BUTTON. 
When all the tracks have been played the player returns to PLAY MODE.

TECHNICAL DETAILS

The MP3 audio files to be played are selected using the trigger inputs of the DY-HV20T MP3 Player module set to I/O INTEGRATED MODE 0.
This mode is selected on the MP3 player module by switching the 3 DP switches to OFF (0 ).

Files 1 to  31 are selected using trigger inputs I/O 0 (lsb) to I/O 4 connected to D3(lsb) to D7 of the Arduino UNO respectively.
These inputs are  active Low. Inputs 5 to 7 are held HIGH by leaving them disconnected. 


MP3 PLAYER TRIGGER INPUTS
MSB                                 LSB
7    6     5     4    3    2    1    0    HEX   Song Number  Audio File Name
----------------------------------------------------------------------
1    1     1     1    1    1    1    0     FE     1           00001.mp3      
1    1     1     1    1    1    0    1     FD     2           00002.mp3
1    1     1     1    1    1    0    0     FC     3           00003.mp3
-    -     -     -    -    -    -    -            -
-    -     -     -    -    -    -    -            -
-    -     -     -    -    -    -    -            -
1    1     1     0    0    0    0    0     E0     31          00031.mp3 (reserved for  blank track)



The trigger signal are held LOW momentarily in order to play the corresponding track.

MPU outputs  D3 (LSB) to D7 (MSB) are controlled via the PORTD register
When sending data to the register the PORTD 0, 1, and 2 (DIO 0,1,2,3) must not be altered as they may be used for other purposes.

The PORTD Data Direction Register is set for PD0 , PD1, PD2 PD3 not to be changed and PD3 to PD7 to be set as OUTPUT.



PIN MAP
-----------------------

Arduino UNO	MP3 Player 
		  DY HV20T
D7		IO4 (msb)
D6		IO3
D5		IO2
D4    IO1
D3		IO0 (lsb)
D8	  Busy (OUTPUT FROM MP3 PLAYER)

Arduino
UNO   rc522 RFID READER
D13		SCK 
D12   MISO	
D11		MOSI
D10		RST
D9		SS (SDA)
D8		Busy/Playing LED (yellow)-(active LOW)

A0		PROGRAM / RANDOM PLAY SWITCH 	- Used  in conjection with REST/STOP SWITCH to enter PROGRAM MODE or to start the RANDOM PLAY of tracks
A1		PLAY LED (green)  (active LOW) - Steady when in PLAY MODE - Flashes when in programme mode
A2		PROGRAM STATUS LED (red)-(Active LOW) - flashes when ready to read RFID card then steady when card has been programmed.
A3    BUSY/PLAYING 	LED	 (yellow)	- (Active LOW) ON when MP3 Player is 	BUSY playing an audio file	

RESET RESET/STOP SWITCH  	- Used to STOP the currenly playing Track	and used in conjunction with the PROGRAM SWITCH to start the PROGRAM MODE 							
