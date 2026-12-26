#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Keypad.h>
#include <math.h>

// OLED configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT,
  &Wire, OLED_RESET
);

// Buzzer
#define BUZZER_PIN 30

// Keypad configuration
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {14, 15, 16, 17};
byte colPins[COLS] = {22, 23, 24, 25};

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins, colPins, ROWS, COLS
);

// Calculator variables
String firstNumber = "";
String secondNumber = "";

char operation = '\0';

int mode = 0;
bool secondInput = false;

// Timing
const unsigned long BUZZER_TIME = 300;
const unsigned long DISPLAY_TIME = 2200;
const unsigned long DOUBLE_TAP_TIME = 400;

// Double-tap variables
bool pendingClear = false;
unsigned long firstCTapTime = 0;

// Non-blocking buzzer variables
bool buzzerActive = false;
unsigned long buzzerStartTime = 0;

// Buzzer
void beep() {
  tone(BUZZER_PIN, 1500);
  buzzerActive = true;
  buzzerStartTime = millis();
}

void updateBuzzer() {
  if (buzzerActive &&
      millis() - buzzerStartTime >= BUZZER_TIME) {
    noTone(BUZZER_PIN);
    buzzerActive = false;
  }
}

// OLED display
void showScreen(String line1, String line2) {

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);

  if (mode == 0)
    display.println("BASIC CALCULATOR");
  else if (mode == 1)
    display.println("TRIGONOMETRY MODE");
  else
    display.println("ADVANCED MODE");

  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(0, 23);
  display.println(line1);

  display.setCursor(0, 45);
  display.println(line2);

  display.display();
  delay(DISPLAY_TIME);
}

// Error display
void showError(String message) {

  showScreen("ERROR!", message);

  firstNumber = "";
  secondNumber = "";
  operation = '\0';
  secondInput = false;
}

// Reset calculator
void resetCalculator() {

  firstNumber = "";
  secondNumber = "";
  operation = '\0';
  secondInput = false;

  showScreen("Calculator", "Ready!");
}

// Change mode
void changeMode() {

  mode++;

  if (mode > 2)
    mode = 0;

  firstNumber = "";
  secondNumber = "";
  operation = '\0';
  secondInput = false;

  if (mode == 0)
    showScreen("BASIC MODE", "Ready!");

  else if (mode == 1)
    showScreen("TRIG MODE", "Ready!");

  else
    showScreen("ADVANCED", "Ready!");
}

// Basic calculation
void calculateBasic() {

  if (firstNumber.length() == 0 ||
      secondNumber.length() == 0) {
    showError("Enter numbers");
    return;
  }

  float a = firstNumber.toFloat();
  float b = secondNumber.toFloat();
  float result = 0;

  switch (operation) {

    case '+': result = a + b; break;
    case '-': result = a - b; break;
    case '*': result = a * b; break;

    case '/':
      if (b == 0) {
        showError("Divide by 0");
        return;
      }
      result = a / b;
      break;

    case '^':
      result = pow(a, b);
      break;

    default:
      return;
  }

  if (isnan(result) || isinf(result)) {
    showError("Invalid result");
    return;
  }

  showScreen(
    String(a, 2) + operation + String(b, 2),
    "=" + String(result, 3)
  );

  firstNumber = String(result, 3);
  secondNumber = "";
  operation = '\0';
  secondInput = false;
}

// Trigonometry calculations
void calculateTrig() {

  if (firstNumber.length() == 0) {
    showError("Enter number");
    return;
  }

  float x = firstNumber.toFloat();
  float rad = x * PI / 180.0;
  float result = 0;

  if (operation == 'A') {
    result = sin(rad);
  }

  else if (operation == 'B') {
    result = cos(rad);
  }

  else if (operation == 'D') {

    if (fabs(cos(rad)) < 0.0001) {
      showError("Undefined");
      return;
    }

    result = tan(rad);
  }

  else if (operation == '*') {

    if (x < 0) {
      showError("Invalid root");
      return;
    }

    result = sqrt(x);
  }

  else {
    return;
  }

  if (isnan(result) || isinf(result)) {
    showError("Invalid result");
    return;
  }

  String functionName = "";

  if (operation == 'A') functionName = "sin";
  if (operation == 'B') functionName = "cos";
  if (operation == 'D') functionName = "tan";
  if (operation == '*') functionName = "sqrt";

  showScreen(
    functionName + "(" + firstNumber + ")",
    "=" + String(result, 4)
  );

  firstNumber = "";
  operation = '\0';
}

// Advanced calculations
void calculateAdvanced() {

  if (firstNumber.length() == 0) {
    showError("Enter number");
    return;
  }

  float x = firstNumber.toFloat();
  float result = 0;
  String functionName = "";
  String expression = "";

  if (operation == '*') {

    if (secondNumber.length() == 0) {
      showError("Enter exponent");
      return;
    }

    float y = secondNumber.toFloat();

    result = pow(x, y);

    expression = String(x, 2) + "^" + String(y, 2);
  }

  else if (operation == 'A') {

    result = x * x;
    functionName = "Square";
    expression = functionName + "(" + firstNumber + ")";
  }

  else if (operation == 'B') {

    if (x <= 0) {
      showError("Invalid log");
      return;
    }

    result = log10(x);
    functionName = "log";
    expression = functionName + "(" + firstNumber + ")";
  }

  else if (operation == 'D') {

    if (x <= 0) {
      showError("Invalid ln");
      return;
    }

    result = log(x);
    functionName = "ln";
    expression = functionName + "(" + firstNumber + ")";
  }

  else {
    return;
  }

  if (isnan(result) || isinf(result)) {
    showError("Invalid result");
    return;
  }

  showScreen(
    expression,
    "=" + String(result, 3)
  );

  firstNumber = "";
  secondNumber = "";
  operation = '\0';
  secondInput = false;
}

// Setup
void setup() {

  pinMode(BUZZER_PIN, OUTPUT);

  if (!display.begin(
    SSD1306_SWITCHCAPVCC, 0x3C
  )) {
    while (true);
  }

  showScreen("Welcome!", "Calculator");
  resetCalculator();
}

// Main loop
void loop() {

  updateBuzzer();

  char key = keypad.getKey();

  // Handle C key double tap
  if (key == 'C') {

    beep();

    if (pendingClear &&
        millis() - firstCTapTime <= DOUBLE_TAP_TIME) {

      // Double tap: change mode
      pendingClear = false;
      changeMode();
    }

    else {

      // If previous tap expired, clear first
      if (pendingClear) {
        pendingClear = false;
        resetCalculator();
      }

      // Wait for possible second tap
      pendingClear = true;
      firstCTapTime = millis();
    }

    return;
  }

  // Single C tap: timeout means clear
  if (pendingClear &&
      millis() - firstCTapTime > DOUBLE_TAP_TIME) {

    pendingClear = false;
    resetCalculator();
  }

  if (!key)
    return;

  // If another key is pressed during the
  // double-tap window, treat C as a clear
  if (pendingClear) {
    pendingClear = false;
    resetCalculator();
  }

  beep();

  // Number input
  if (key >= '0' && key <= '9') {

    if (!secondInput) {

      firstNumber += key;

      showScreen(
        firstNumber,
        "Enter number"
      );
    }

    else {

      secondNumber += key;

      showScreen(
        firstNumber + operation,
        secondNumber
      );
    }

    return;
  }

  // BASIC MODE
  if (mode == 0) {

    if (key == 'A' || key == 'B' ||
        key == '*' || key == 'D') {

      if (firstNumber.length() > 0) {

        if (key == 'A') operation = '+';
        if (key == 'B') operation = '-';
        if (key == '*') operation = '*';
        if (key == 'D') operation = '/';

        secondInput = true;

        showScreen(
          firstNumber + operation,
          "Enter number"
        );
      }
    }

    else if (key == '#') {
      calculateBasic();
    }
  }

  // TRIGONOMETRY MODE
  else if (mode == 1) {

    if (key == 'A' || key == 'B' ||
        key == 'D' || key == '*') {

      if (firstNumber.length() > 0) {

        operation = key;

        String name = "";

        if (key == 'A') name = "sin";
        if (key == 'B') name = "cos";
        if (key == 'D') name = "tan";
        if (key == '*') name = "sqrt";

        showScreen(
          name + "(" + firstNumber + ")",
          "Press #"
        );
      }
    }

    else if (key == '#') {
      calculateTrig();
    }
  }

  // ADVANCED MODE
  else if (mode == 2) {

    if (key == 'A' || key == 'B' ||
        key == 'D' || key == '*') {

      if (firstNumber.length() > 0) {

        operation = key;

        if (key == '*') {

          secondInput = true;

          showScreen(
            firstNumber + "^",
            "Enter power"
          );
        }

        else {

          String name = "";

          if (key == 'A') name = "Square";
          if (key == 'B') name = "log";
          if (key == 'D') name = "ln";

          showScreen(
            name + "(" + firstNumber + ")",
            "Press #"
          );
        }
      }
    }

    else if (key == '#') {
      calculateAdvanced();
    }
  }
}
