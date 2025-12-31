// Data to sent from/to Maszyna ...
volatile uint8_t fromMaszyna[52] = { 0 };
volatile uint8_t toMaszyna[20] = { 0 };

unsigned long tm = 0;

//Communication

// Debug LED's
#define L_LED 13
#define T_LED 21
#define R_LED 22
#define TR_HIGH LOW
#define TR_LOW HIGH

// Guziki/Przełączniki
#define CzuwakShpButton 2
#define SzybkiButton 3
#define NadmiarowyButton 4
#define PrzetwornicaButtonToggle 5
#define SprezarkaButtonToggle 6

// Lampy
#define CzuwakLamp 12
#define ShpLamp 11
#define SzybkiLamp 10
#define StycznikiLamp 9
#define OporyLamp 8
#define NadmiarowyLamp 7

void setup()
{
  // Setting up debuging terminal
  Serial.begin(9600);
  Serial.setTimeout(10);

  // Debug LEDs


  // Inicjalizacja preambuły
  toMaszyna[0] = 0xEF;
  toMaszyna[1] = 0xEF;
  toMaszyna[2] = 0xEF;
  toMaszyna[3] = 0xEF;

  // Init guzikow i przelacznikow
  pinMode(CzuwakShpButton, INPUT_PULLUP);
  pinMode(SzybkiButton, INPUT_PULLUP);
  pinMode(NadmiarowyButton, INPUT_PULLUP);
  pinMode(PrzetwornicaButtonToggle, INPUT_PULLUP);
  pinMode(SprezarkaButtonToggle, INPUT_PULLUP);
  // Init lamp i ustawienie początkowe
  pinMode(CzuwakLamp, OUTPUT);
  digitalWrite(CzuwakLamp, LOW);
  pinMode(ShpLamp, OUTPUT);
  digitalWrite(ShpLamp, LOW);
  pinMode(SzybkiLamp, OUTPUT);
  digitalWrite(SzybkiLamp, LOW);
  pinMode(StycznikiLamp, OUTPUT);
  digitalWrite(StycznikiLamp, LOW);
  pinMode(OporyLamp, OUTPUT);
  digitalWrite(OporyLamp, LOW);
  pinMode(NadmiarowyLamp, OUTPUT);
  digitalWrite(NadmiarowyLamp, LOW);

  Serial1.begin(9600);    // Nawiązanie komunikacji z MaSzyna. 115200 to baud rate.
  Serial1.setTimeout(10);
  while (!Serial1.available()) {
    digitalWrite(L_LED, LOW);
    delay(50);
    digitalWrite(L_LED, HIGH);
    delay(50);
  }
  digitalWrite(L_LED, LOW);
  Serial.println("Connected to Maszyna...");
}


bool sent = false;
size_t i = 0;
int incomingByte = 0;

void loop()
{ 

  tm = millis();
  while (!Serial1.available()) {
    if (!sent && (millis() - tm > 1000)) {
        digitalWrite(L_LED, HIGH);
        Serial1.write((char*)toMaszyna, 20);
        Serial.println("Skipped frame...");
        digitalWrite(L_LED, LOW);
        sent = true;
      }
    tm = millis();
  }
  sent = false;

  digitalWrite(CzuwakLamp, (bitRead(fromMaszyna[8], 6)));
  digitalWrite(ShpLamp, (bitRead(fromMaszyna[8], 7)));
  digitalWrite(SzybkiLamp, (bitRead(fromMaszyna[9], 5)));
  digitalWrite(StycznikiLamp, (bitRead(fromMaszyna[9], 0)));
  digitalWrite(OporyLamp, (bitRead(fromMaszyna[8], 1)));
  digitalWrite(NadmiarowyLamp, (bitRead(fromMaszyna[9], 4)));

  digitalWrite(R_LED, TR_HIGH);
  Serial1.readBytes((char*)fromMaszyna, 52);
  // Serial.println("Received");
  digitalWrite(R_LED, TR_LOW);

  bitWrite(toMaszyna[4], 7, !digitalRead(CzuwakShpButton));
  bitWrite(toMaszyna[4], 2, !digitalRead(SzybkiButton));
  bitWrite(toMaszyna[4], 3, !digitalRead(NadmiarowyButton));
  bitWrite(toMaszyna[5], 1, !digitalRead(PrzetwornicaButtonToggle));
  bitWrite(toMaszyna[5], 2, !digitalRead(SprezarkaButtonToggle));

  digitalWrite(T_LED, TR_HIGH);
  Serial1.write((char*)toMaszyna, 20);
  // Serial.println("Sent");
  digitalWrite(T_LED, TR_LOW);




}
