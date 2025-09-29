const int PIN_BTN_HEADLIGHT = 5;
const int PIN_BTN_BLINKER_LEFT = 6;
const int PIN_BTN_BLINKER_RIGHT = 7;

const int PIN_LED_HEAD_LIGHT = 2;
const int PIN_LED_BLINKERLEFT_LIGHT = 3;
const int PIN_LED_BLINKERRIGHT_LIGHT = 4;

int switchstate = 0;
bool toggleHeadLights = false;
//bool toggleLeftBlinker = false;
//bool toggleRightBlinker = false;
bool leftBlinkerBlinking = false;
bool leftBlinkerExpired = false;
bool rightBlinkerBlinking = false;
bool rightBlinkerExpired = false;
int blinkCounter = 0;

void setup() {
  Serial.begin(9600);
  
  // declare the switch pin as an input
  pinMode(PIN_BTN_HEADLIGHT, INPUT_PULLUP);
  pinMode(PIN_BTN_BLINKER_LEFT, INPUT_PULLUP);
  pinMode(PIN_BTN_BLINKER_RIGHT, INPUT_PULLUP);
  
  // declare the LED pins as outputs
  pinMode(PIN_LED_HEAD_LIGHT, OUTPUT);
  pinMode(PIN_LED_BLINKERLEFT_LIGHT, OUTPUT);
  pinMode(PIN_LED_BLINKERRIGHT_LIGHT, OUTPUT);
}

void loop() {
  // read the value of headlight switch
  switchstate = digitalRead(PIN_BTN_HEADLIGHT);  
  // if it's on, they're on.  flip our bit.  LOW is on for pullup
  //Serial.print("headlight switch state: ");
  //Serial.println(switchstate);
  toggleHeadlights(switchstate == LOW);

  // next is blinkers.  start left.  note if we determine left is on, don't bother checking right.  there can be only one.
  bool leftOn = false;
  bool rightOn = false;
  switchstate = digitalRead(PIN_BTN_BLINKER_LEFT);
  if(switchstate == LOW) {
    leftOn = true;
  }
  else {
    leftOn = false;
    leftBlinkerExpired = false;
  }
  switchstate = digitalRead(PIN_BTN_BLINKER_RIGHT);
  if(switchstate == LOW) {
    rightOn = true;
  }
  else {
    rightOn = false;
    rightBlinkerExpired = false;
  }
  toggleBlinkers(leftOn, rightOn);

  /*
  switchstate = digitalRead(PIN_BTN_BLINKER_LEFT);
  if(switchstate == LOW) {
    blinkCounter = 0;
    toggleLeftBlinker = !toggleLeftBlinker;
    toggleRightBlinker = false;
    //toggleBlinkers();    
    // give their finger time to get off the button
    delay(1000);
  }
  else {
    // left not on.  try right.
    switchstate = digitalRead(PIN_BTN_BLINKER_RIGHT);
    if(switchstate == LOW) {
      blinkCounter = 0;
      toggleRightBlinker = !toggleRightBlinker;
      toggleLeftBlinker = false;
      
      // give their finger time to get off the button
      delay(1000);
    }
  }

  toggleBlinkers(); 
  */   
  
}

void toggleHeadlights(bool on) {
  if(on) {
    digitalWrite(PIN_LED_HEAD_LIGHT, HIGH);  
  } 
  else {
    digitalWrite(PIN_LED_HEAD_LIGHT, LOW);     
  }
}

void toggleBlinkers(bool leftBlinkerOn, bool rightBlinkerOn) {
  if(leftBlinkerOn && !leftBlinkerExpired) {
    // we want left on.  if we're in a blink cycle
    blinkBlinker(PIN_LED_BLINKERLEFT_LIGHT);
    leftBlinkerBlinking = true;
  }
  else {
    // turn off left
    digitalWrite(PIN_LED_BLINKERLEFT_LIGHT, LOW);
    leftBlinkerBlinking = false;
  }

  if(rightBlinkerOn && !rightBlinkerExpired) {
    // we want right on.
    blinkBlinker(PIN_LED_BLINKERRIGHT_LIGHT);
    rightBlinkerBlinking = true;
  }
  else {
    // turn off right
    digitalWrite(PIN_LED_BLINKERRIGHT_LIGHT, LOW);
    rightBlinkerBlinking = false;
  }
  
  //Serial.print("left blinking: ");
  //Serial.println(leftBlinkerBlinking);
  //Serial.print("right blinking: ");
  //Serial.println(rightBlinkerBlinking);  
}

void blinkBlinker(int pin) {
  Serial.print("blinkCounter: ");
  Serial.println(blinkCounter);
  // don't let the blinker stay on forever
  if(blinkCounter > 1000) {
    digitalWrite(pin, LOW);
    leftBlinkerExpired = true;
    rightBlinkerExpired = true;
    blinkCounter = 0;
  }
  else {
    // we'll blink the blinker.  but only if we're in a blinker counter
    if(blinkCounter % 40 < 20) {
      digitalWrite(pin, HIGH);
    }
    else {
      digitalWrite(pin, LOW);
    }
    blinkCounter = blinkCounter + 1;
  }
}
