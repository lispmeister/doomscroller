#include <bluefruit.h>
#include <MagAlpha.h>
#include <MovingAveragePlus.h>

const char* deviceName = "Doomscroller";

// MagAlpha encoder config
#define SPI_SCLK_FREQUENCY 5000000  // SPI clock frequency in Hz
#define SPI_CS_PIN 0                // Chip Select pin
#define PIN_MPS_ENABLE 1            // Enable pin for MPS encoder

// Scroll parameters (from original doomscroller)
const double SCROLL_THRESHOLD = 0.22;  // Min velocity to start scrolling (deadzone)
const double SCROLL_VEL_MAX = 8.0;     // Max velocity cap
const double SCROLL_SCALE = 11.0;      // Scroll speed gain factor
const double SCROLL_BASE_DISTANCE = 3.0;  // Min pixels to scroll

MagAlpha magAlpha;

// Moving averages for noise filtering
MovingAveragePlus<double> angleAvg(15);   // Angle smoothing (15-sample window)
MovingAveragePlus<double> veloAvg(10);    // Velocity smoothing (10-sample window)

// State variables
double totalRotation = 0;
double lastAngle = 0;
double prevAngleMovingAverage = 0;

// Use BLEHidAdafruit which has proper iOS-compatible setup
BLEDis bledis;
BLEHidAdafruit blehid;

void connect_callback(uint16_t conn_handle) {
  BLEConnection* conn = Bluefruit.Connection(conn_handle);
  char central_name[32] = { 0 };
  conn->getPeerName(central_name, sizeof(central_name));
  Serial.print("Connected to ");
  Serial.println(central_name);
}

void disconnect_callback(uint16_t conn_handle, uint8_t reason) {
  Serial.print("Disconnected, reason = 0x");
  Serial.println(reason, HEX);
}

void scroll_iOS(int8_t wheel_delta) {
  blehid.mouseScroll(wheel_delta);
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("Doomscroller - MagAlpha with Moving Average");

  // Initialize MagAlpha encoder
  pinMode(PIN_MPS_ENABLE, OUTPUT);
  digitalWrite(PIN_MPS_ENABLE, HIGH);
  magAlpha.begin(SPI_SCLK_FREQUENCY, MA_SPI_MODE_3, SPI_CS_PIN);
  
  // MagAlpha register configuration (from original doomscroller)
  magAlpha.writeRegister(2, 0);     // BCT side shaft config
  magAlpha.writeRegister(3, 2);     // Enable Y trimming
  magAlpha.writeRegister(14, 0xB0); // Filter value 11 (78Hz low-pass)
  magAlpha.writeRegister(9, 128);   // Reverse direction
  Serial.println("MPS encoder initialized with 78Hz filter");
  
  // Initialize angle tracking
  lastAngle = magAlpha.readAngleRaw() / 180.0;  // Convert to degrees

  Bluefruit.begin();
  Bluefruit.setTxPower(4);
  Bluefruit.setName(deviceName);
  Bluefruit.Periph.setConnInterval(9, 16);
  Bluefruit.Periph.setConnectCallback(connect_callback);
  Bluefruit.Periph.setDisconnectCallback(disconnect_callback);
  
  bledis.setManufacturer("Test");
  bledis.setModel("ScrollTest");
  bledis.begin();

  blehid.begin();

  // Advertising
  Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
  Bluefruit.Advertising.addTxPower();
  Bluefruit.Advertising.addAppearance(BLE_APPEARANCE_HID_MOUSE);
  Bluefruit.Advertising.addService(blehid);
  Bluefruit.Advertising.addName();
  Bluefruit.Advertising.restartOnDisconnect(true);
  Bluefruit.Advertising.setInterval(32, 244);
  Bluefruit.Advertising.setFastTimeout(30);
  Bluefruit.Advertising.start(0);

  Serial.println("Advertising...");
}

void loop() {
  // Read encoder and process with moving averages
  double newAngle = magAlpha.readAngleRaw() / 180.0;  // Convert to degrees
  
  // Calculate angular difference with wraparound handling
  double angleDifference = newAngle - lastAngle;
  if (angleDifference < -180) angleDifference += 360;
  else if (angleDifference > 180) angleDifference -= 360;
  
  totalRotation += angleDifference;
  lastAngle = newAngle;
  
  // Update angle moving average
  angleAvg.push(totalRotation);
  double angleMovingAverage = angleAvg.get();
  
  // Calculate velocity (change in smoothed angle)
  double angleVelocity = angleMovingAverage - prevAngleMovingAverage;
  
  // Cap velocity
  if (angleVelocity > SCROLL_VEL_MAX) angleVelocity = SCROLL_VEL_MAX;
  if (angleVelocity < -SCROLL_VEL_MAX) angleVelocity = -SCROLL_VEL_MAX;
  
  // Update velocity moving average
  veloAvg.push(angleVelocity);
  double velocityMovingAverage = veloAvg.get();
  
  prevAngleMovingAverage = angleMovingAverage;
  
  // Debug output
  static unsigned long lastPrintTime = 0;
  if (millis() - lastPrintTime >= 100) {  // Print at 10Hz
    lastPrintTime = millis();
    Serial.print("Angle:");
    Serial.print(angleMovingAverage, 1);
    Serial.print("\tVel:");
    Serial.print(velocityMovingAverage, 2);
    Serial.print("\tScroll:");
    
    // Apply velocity threshold (deadzone)
    if (velocityMovingAverage > SCROLL_THRESHOLD) {
      Serial.println("UP");
      // Calculate scroll amount
      int8_t scrollAmount = (int8_t)(SCROLL_BASE_DISTANCE + SCROLL_SCALE * velocityMovingAverage);
      if (scrollAmount > 127) scrollAmount = 127;
      scroll_iOS(-scrollAmount);  // Negative = scroll up on iOS
    } else if (velocityMovingAverage < -SCROLL_THRESHOLD) {
      Serial.println("DOWN");
      int8_t scrollAmount = (int8_t)(SCROLL_BASE_DISTANCE + SCROLL_SCALE * (-velocityMovingAverage));
      if (scrollAmount > 127) scrollAmount = 127;
      scroll_iOS(scrollAmount);   // Positive = scroll down on iOS
    } else {
      Serial.println("--");
    }
  }
  
  delay(2);  // ~500Hz polling for smooth averaging
}
