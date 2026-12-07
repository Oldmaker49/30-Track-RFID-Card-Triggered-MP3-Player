
/* RFID_TRIGGERED_MP3_PLAYER_V1.0.ino
   NOVEMBER 2026
	 by Oldmaker
	 See README for full details of hardware, software and operating instuctions		
   ********************* IMPORTANT	*******************************
	 The DY - HV20T MP3 Player Module must be set to INDEPENDENT MODE: 0		
	 by setting the 3 DIP switches on the module to OFF		
	 *****************************************************************									
*/

#include <SPI.h>
#include <MFRC522.h>
#include <EEPROM.h>
#include <NoDelay.h>
#include <Button2.h>


#define RST_PIN 10  // MFRC 522 RFID Card Reader Configurable
#define SS_PIN 9    // MFRC 522 RFID Card Reader Configurable
#define MP3_BUSY 8  // Input from MP3 Player LOW when audio file is being played

#define PROGRAM_SWITCH A0   //  Program/PLAY mode switch input.  LOW (ON) during Power-Up/Reset = PROGRAM MODE. HIGH (OFF) during Power-Up = PLAY MODE. \
	                          //  Click button in PLAY MODE - start RANDOM PLAY.
#define PLAY_LED A1         //  Green  LED  - LOW = LED ON - PLAY MODE - continuous, RANDOM PLAY MODE - flashing
#define PROG_STATUS_LED A2  // RED LED - when in PROGRAM mode flashes rapidly when ready to accept card - momentary continuous to indicate card is read. \
	                          // If number of cards read is less than MAX_NUM_SONGS returns to flashing to indicate ready for next card - stays continuous \
	                          // if number of cards read is equal to MAX_NUM_SONGS and then returns to PLAY MODE\
	                          // When in  PLAY MODE - indicites song playing by flashing ON momentarily
#define BUSY_LED A3         // Yellow LED ON when MP3 Player is playing audio file.

#define MAX_NUM_SONGS 30       // maximum number up to 30 - song numbers 1 to 30
#define MAX_SONG_NUMBER 30     // song number maximum 30 - corresponds to audio file number 00030.mp3
#define BLANK_TRACK_NUMBER 31  // this file is reserved for the blank track - file number 00031.mp3


MFRC522 rfid(SS_PIN, RST_PIN);

Button2 button;

int uidIndexNumber = 0;  // 0 to MAX_NUM_SONGS - 1
int songNumber = 0;      // 1 to MAX_NUM_SONGS

byte RFID_UIDs[MAX_NUM_SONGS][4];   // holds the track number and the associated UID for tha respective RFID card
int randomPlayList[MAX_NUM_SONGS];  // the list of songs to be played in random order

byte noOfCardsProgrammed;
bool ledState = LOW;
bool statusLedState = LOW;
bool progMode;
bool playMode;



noDelay progLedFlash(1000);       //Creates a noDelay varible set to 5000ms
noDelay progStatusLedFlash(100);  // Creates a noDelay variable set to 500ms - PROG_PLAY_SATUS_LED - flash

//************** FUNCTIONS *****************

void playRandomPlayList() {

	int i = 0;
	while (i < noOfCardsProgrammed) {
		if (progLedFlash.update())  //Checks to see if set time has past
		{
			// if the LED is off turn it on and vice-versa:
			if (ledState == LOW)
				ledState = HIGH;
			else
				ledState = LOW;

			// set the LED with the ledState of the variable:
			digitalWrite(PLAY_LED, ledState);  // Flash the green LED when in RANDOM PLAY  mode
		}
		bool notPlaying = digitalRead(MP3_BUSY);  // HIGH when not playing
		digitalWrite(BUSY_LED, notPlaying);       //ON when notPlaying is LOW
		if (notPlaying) {                         // high if not playing
			playSongNumber(randomPlayList[i] + 1);  // play next song in the list
			Serial.print("random Play song No: ");
			Serial.println(randomPlayList[i] + 1);
			i++;
		}
	}
}

void createRandomPlayList() {
	// creates a list of integer numbers between 0 and the number of cards programmed
	// in random order. the maximum range is 0 to 29
	bool numberRepeated = false;

	for (int x = 0; x < noOfCardsProgrammed; x++) {  // reset array
		randomPlayList[x] = 0xFF;
	}

	int i = 0;
	while (i < noOfCardsProgrammed) {
		//Serial.print (" i = "); Serial.println(i);
		numberRepeated = false;
		randomSeed(random(analogRead(A5)));
		int randomNumber = random(0, noOfCardsProgrammed);

		//Serial.print("Random Number: "); Serial.println(randomNumber);

		int j = 0;
		while (j < noOfCardsProgrammed) {

			if (randomPlayList[j] == randomNumber) {
				numberRepeated = true;
			}
			j++;
		}

		if (!numberRepeated) {
			randomPlayList[i] = randomNumber;
			i++;
		}
	}

	for (int k = 0; k < noOfCardsProgrammed; k++) {
		Serial.print("[ ");
		Serial.print(k);
		Serial.print(" ] = ");
		Serial.println(randomPlayList[k]);
	}
}

void playSongNumber(int songNum) {
	int n = songNum;
	PORTD = PORTD & ~(n * 8);  // // set to LOW
	Serial.print("SONG NUM : ");
	Serial.print(~(n * 8), BIN);
	Serial.print("  PORTD : ");
	Serial.println(PORTD, BIN);
	delay(500);                 //momentary held low
	PORTD = PORTD | B11111000;  //all outputs HIGH
}

void click(Button2& btn) {  // initiates RANDOM PLAY MODE
	createRandomPlayList();
	playRandomPlayList();
}

//******************* SETUP() *****************************
void setup() {
	Serial.begin(115200);  // Initialize serial communications with the PC
	while (!Serial)
		;                              // Do nothing if no serial port is opened (added for Arduinos based on ATMEGA32U4)
	SPI.begin();                     // Init SPI bus
	rfid.PCD_Init();                 // initialise MFRC522
	delay(4);                        // Optional delay. Some board do need more time after init to be ready, see Readme
	rfid.PCD_DumpVersionToSerial();  // Show details of PCD - MFRC522 Card Reader details
	Serial.println(F("Scan PICC to see UID, SAK, type, and data blocks..."));

	button.begin(PROGRAM_SWITCH);  // default INPUT PULLUP
	button.setClickHandler(click);

	noOfCardsProgrammed = EEPROM.read(MAX_NUM_SONGS * 4);  // reads the value of the number of cards previousley programmed

	progMode = !digitalRead(PROGRAM_SWITCH) || (noOfCardsProgrammed == 0);  // If PROGRAM_SWITCH is held low duing RESET or if no Cards have been previously
	                                                                        // programmed then start PROGRAM MODE
	playMode = !progMode;                                                   // Otherwise start PLAY_MODE

	pinMode(PLAY_LED, OUTPUT);            //Connected to Green LED
	digitalWrite(PLAY_LED, HIGH);         // led OFF
	pinMode(PROG_STATUS_LED, OUTPUT);     //Connected to Red LED
	digitalWrite(PROG_STATUS_LED, HIGH);  // led OFF
	pinMode(BUSY_LED, OUTPUT);            //Connected to Playing yellow LED
	digitalWrite(BUSY_LED, HIGH);         // led OFF
	pinMode(MP3_BUSY, INPUT);             // Output from MP3 payer - LOW when playing a song
	DDRD = DDRD | B11111000;              // set D3 to D7 as output -
	PORTD = PORTD | B11111000;            // Set D3 to D7 HIGH - all MP3 Player Trigger Inputs HIGH


	if (playMode) {
		//Serial.println("write EEPROM array into RFID_UIDs array");
		//

		Serial.println("******PLAY MODE******");
		// Get the stored RFID UIDs from  EEPROM and Store in volatile memory array RFID_UIDs[MAX_NUM_SONGS][4]
		for (int i = 0; i < MAX_NUM_SONGS; i++) {
			for (int j = 0; j < 4; j++) {
				int address = (i * 4) + j;               // Calculate address
				RFID_UIDs[i][j] = EEPROM.read(address);  // Read value
				Serial.print(RFID_UIDs[i][j], HEX);
				Serial.print(",");
			}
			Serial.println();
		}
		digitalWrite(PLAY_LED, LOW);         // Switch on green LED
		playSongNumber(BLANK_TRACK_NUMBER);  // resets any song that's playing make sre there is no recording for this
		noOfCardsProgrammed = EEPROM.read(MAX_NUM_SONGS * 4);
		Serial.print("Number of cards Programmed : ");
		Serial.println(noOfCardsProgrammed);
	}  // end if playMode

	if (progMode) {
		//progMode = true;
		Serial.println("START PROGRAMMING");

		// Erase EEPROM

		for (int i = 0; i < MAX_NUM_SONGS; i++) {
			for (int j = 0; j < 4; j++) {
				int address = (i * 4) + j;    // Calculate address
				EEPROM.write(address, 0xFF);  // Write value
			}
		}
		EEPROM.write(MAX_NUM_SONGS * 4, 0x00);  // erase
	}

	delay(1000);
}
/*****************************LOOP()**************************/
void loop() {

	if (progMode) {  // read cards

		digitalWrite(PLAY_LED, HIGH);  //switch OFF Program/Play (Green) LED

		if (progStatusLedFlash.update()) {  //flash Red LED
			                                  // if the LED is off turn it on and vice-versa:
			if (statusLedState == LOW)
				statusLedState = HIGH;
			else
				statusLedState = LOW;

			digitalWrite(PROG_STATUS_LED, statusLedState);
		}
		// Reset the loop if no new card present on the sensor/reader. This saves the entire process when idle.
		if (!rfid.PICC_IsNewCardPresent()) {
			return;
		}

		Serial.println("New Card Present");
		// Select one of the cards
		if (!rfid.PICC_ReadCardSerial()) {
			return;
		}
		Serial.println("Read Card Serial");
		if (uidIndexNumber < MAX_NUM_SONGS) {
			Serial.print("Song Number: ");
			Serial.print(uidIndexNumber);
			Serial.print(" UID: ");

			for (int i = 0; i < rfid.uid.size; i++) {
				RFID_UIDs[uidIndexNumber][i] = rfid.uid.uidByte[i];
				Serial.print("0x");
				Serial.print(RFID_UIDs[uidIndexNumber][i] < 0x10 ? " 0" : " ");
				Serial.print(RFID_UIDs[uidIndexNumber][i], HEX);
				if (i < (rfid.uid.size - 1))
					Serial.print(", ");
			}
			for (int j = 0; j < 4; j++) {
				int address = (uidIndexNumber * 4) + j;               // Calculate address
				EEPROM.write(address, RFID_UIDs[uidIndexNumber][j]);  // Write value to EEPROM
			}
			digitalWrite(PROG_STATUS_LED, LOW);  // switch ON song red LED
			delay(3000);
		}

		Serial.println();

		uidIndexNumber++;

		rfid.PICC_HaltA();       // halt PICC
		rfid.PCD_StopCrypto1();  // stop encryption on PCD
		if (uidIndexNumber == MAX_NUM_SONGS) {
			Serial.println("programming completed");
			playMode = true;
			progMode = false;
		}
		EEPROM.write(MAX_NUM_SONGS * 4, uidIndexNumber);
	}  // *****end of program mode *****

	if (playMode) {  // ****** START OF PLAY MODE *****

		button.loop();                        // update the status of the PROGRAM/RANDOM PLAY switch
		digitalWrite(PROG_STATUS_LED, HIGH);  // switch OFF RED LED
		digitalWrite(PLAY_LED, LOW);          // switch ON the GREEN LED
		bool busy = digitalRead(MP3_BUSY);    // LOW if MP3 PLAYER BUSY
		digitalWrite(BUSY_LED, busy);         // PLAYING ( yellow) LED ON if MP3 PLAYER BUSY



		if (!rfid.PICC_IsNewCardPresent()) {
			return;
		}

		// Select one of the cards
		if (!rfid.PICC_ReadCardSerial()) {
			return;
		}

		for (int index = 0; index < MAX_NUM_SONGS; index++) {
			if (rfid.uid.uidByte[0] == RFID_UIDs[index][0] && rfid.uid.uidByte[1] == RFID_UIDs[index][1] && rfid.uid.uidByte[2] == RFID_UIDs[index][2] && rfid.uid.uidByte[3] == RFID_UIDs[index][3]) {
				digitalWrite(PROG_STATUS_LED, LOW);  // Card UID matches strored card switch on prog status led to indicted card accepted
				uidIndexNumber = index;
				playSongNumber(uidIndexNumber + 1);
				bool busy = digitalRead(MP3_BUSY);  // LOW if MP3 PLAYER BUSY
				digitalWrite(BUSY_LED, busy);       // LED ON if MP3 PLAYER BUSY
				delay(500);
				digitalWrite(PROG_STATUS_LED, HIGH);  // switch off prog status led

				Serial.print("Play Song: ");
				Serial.println(uidIndexNumber + 1);
			}
		}
		rfid.PICC_HaltA();       // halt PICC
		rfid.PCD_StopCrypto1();  // stop encryption on PC
	}
}