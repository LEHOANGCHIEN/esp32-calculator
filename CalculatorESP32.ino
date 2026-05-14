#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','+'},
  {'4','5','6','-'},
  {'7','8','9','*'},
  {'C','0','=','/'}
};
byte rowPins[ROWS] = {13, 12, 14, 27};
byte colPins[COLS] = {26, 25, 33, 32};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String num1 = "";
String num2 = "";
char op = 0;
bool secondNumber = false;
bool justCalculated = false;

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("  Calculator  ");
  delay(1500);
  lcd.clear();
}

void loop() {
  char key = keypad.getKey();
  if (!key) return;

  // Vừa tính xong mà nhấn số → bắt đầu phép tính mới
  if (justCalculated && key >= '0' && key <= '9') {
    num1 = ""; num2 = "";
    op = 0; secondNumber = false;
    justCalculated = false;
    lcd.clear();
    lcd.setCursor(0, 0);
  }

  // Vừa tính xong mà nhấn toán tử → dùng kết quả làm num1
  if (justCalculated && (key == '+' || key == '-' || key == '*' || key == '/')) {
    // num1 đã được gán ở phần '=' bên dưới, chỉ cần reset num2
    num2 = "";
    secondNumber = true;
    justCalculated = false;
    op = key;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(num1);
    lcd.print(key);
    return;
  }

  if (key >= '0' && key <= '9') {
    if (!secondNumber) {
      if (num1.length() >= 8) return;
      num1 += key;
    } else {
      if (num2.length() >= 8) return;
      num2 += key;
    }
    lcd.print(key);
  }

  else if (key == '+' || key == '-' || key == '*' || key == '/') {

    // Dấu âm cho num1: nhấn '-' khi chưa có số nào
    if (key == '-' && !secondNumber && num1 == "") {
      num1 = "-";
      lcd.print('-');
      return;
    }

    // Dấu âm cho num2: nhấn '-' ngay sau khi đã nhập toán tử
    if (key == '-' && secondNumber && num2 == "") {
      num2 = "-";
      lcd.print('-');
      return;
    }

    // Guard: chưa có số hợp lệ thì bỏ qua
    if (num1 == "" || num1 == "-") return;

    op = key;
    secondNumber = true;
    justCalculated = false;
    lcd.print(key);
  }

  else if (key == '=') {
    // Guard: thiếu thông tin thì bỏ qua
    if (num1 == "" || num1 == "-") return;
    if (num2 == "" || num2 == "-") return;
    if (op == 0) return;

    float a = num1.toFloat();
    float b = num2.toFloat();
    float result;

    // Xử lý chia cho 0
    if (op == '/' && b == 0) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Error: Div/0");
      num1 = ""; num2 = ""; op = 0;
      secondNumber = false;
      justCalculated = false;
      return;
    }

    if      (op == '+') result = a + b;
    else if (op == '-') result = a - b;
    else if (op == '*') result = a * b;
    else                result = a / b;

    // Hiển thị expression ở dòng 1
    lcd.clear();
    lcd.setCursor(0, 0);
    String expr = num1 + op + num2;
    if (expr.length() > 16) expr = expr.substring(0, 16);
    lcd.print(expr);

    // Hiển thị kết quả ở dòng 2
    lcd.setCursor(0, 1);
    lcd.print("= ");
    if (result == (long)result) {
      lcd.print((long)result);
    } else {
      lcd.print(result, 2);
    }

    // Lưu kết quả vào num1 để dùng tiếp nếu cần
    num1 = String(result == (long)result ? (long)result : result);
    num2 = "";
    op = 0;
    secondNumber = false;
    justCalculated = true;
  }

  else if (key == 'C') {
    num1 = ""; num2 = "";
    op = 0; secondNumber = false;
    justCalculated = false;
    lcd.clear();
    lcd.setCursor(0, 0);
  }
}