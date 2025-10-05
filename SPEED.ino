#include <Keypad.h>
#include <LiquidCrystal.h>

// تنظیمات LCD
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

// تنظیمات کیپد
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {A0,A1,A2,A3};
byte colPins[COLS] = {8, 9, 10, 11};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// متغیرهای برنامه
const int resetButton = 0;
String randomNumber = "";
String userInput = "";
unsigned long startTime;
int remainingAttempts = 0;
bool testActive = false;

void setup() {
  // راه اندازی LCD
  lcd.begin(16, 2);
  
  // راه اندازی میکروسوئچ
  //pinMode(resetButton, INPUT_PULLUP);
  
  // شروع اولیه
  startNewTest();
}

void loop() {
  // بررسی ریست
  if (digitalRead(resetButton) == LOW) {
    startNewTest();
    delay(200); // Debounce
  }
  
  if (testActive) {
    // دریافت ورودی از کیپد
    char key = keypad.getKey();
    
    if (key) {
      if (key == '#') { // ارسال پاسخ
        checkAnswer();
      } else if (key == '*') { // پاک کردن ورودی
        userInput = "";
        updateLCD();
      } else if (isdigit(key)) { // فقط اعداد
        userInput += key;
        updateLCD();
      }
    }
  }
}

void startNewTest() {
  // تولید عدد تصادفی 4 رقمی
  randomNumber = String(random(1000, 9999));
  userInput = "";
  remainingAttempts = 0;
  testActive = true;
  
  // نمایش عدد روی LCD
  updateLCD();
  
  // شروع تایمر
  startTime = millis();
}

void updateLCD() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter: " + randomNumber);
  lcd.setCursor(0, 1);
  lcd.print("You: " + userInput);
}

void checkAnswer() {
  // محاسبه زمان
  float timeSpent = (millis() - startTime) / 1000.0;
  
  lcd.clear();
  lcd.setCursor(0, 0);
  
  if (userInput == randomNumber) {
    // پاسخ صحیح
    lcd.print("Correct!");
    lcd.setCursor(0, 1);
    lcd.print("Time: " + String(timeSpent) + "s");
    testActive = false;
  } else {
    // پاسخ غلط
    remainingAttempts--;
    
    if (remainingAttempts > 0) {
      lcd.print("Wrong! Try again");
      lcd.setCursor(0, 1);
      lcd.print("Remaining: " + String(remainingAttempts));
      userInput = "";
    } else {
      lcd.print("No more tries!");
      lcd.setCursor(0, 1);
      lcd.print("Press reset");
      testActive = false;
    }
  }
  
  delay(2000);
  
  if (testActive) {
    updateLCD();
  } else {
    lcd.clear();
    lcd.print("Press reset to");
    lcd.setCursor(0, 1);
    lcd.print("start new test");
  }
}