#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Servo.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define UV_SENSOR A0
#define SERVO_PIN 9

Servo meterServo;

int baseline = 0;
int uvValue = 0;
int servoAngle = 0;

int cx = 64;
int cy = 31;
int r = 30;

void setup()
{
  Wire.begin();
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  meterServo.attach(SERVO_PIN);

  welcomeScreen();
  calibrateSensor();
}

void loop()
{
  int sensorValue = analogRead(UV_SENSOR);

  int uvRaw = sensorValue - baseline;

  if (uvRaw < 0) uvRaw = 0;

  uvValue = map(uvRaw, 0, 500, 0, 100);
  uvValue = constrain(uvValue, 0, 100);

  servoAngle = map(uvValue, 0, 100, 0, 180);

  meterServo.write(servoAngle);

  drawMeter();

  delay(120);
}

void welcomeScreen()
{
  display.clearDisplay();

  display.setTextSize(2);
  display.setTextColor(WHITE);

  display.setCursor(12,0);
  display.print("UV METER");

  display.setTextSize(1);
  display.setCursor(8,20);
  display.print("READY");

  display.display();

  delay(2000);
}

void calibrateSensor()
{
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(10,10);
  display.print("Calibrating...");
  display.display();

  long total = 0;

  for(int i=0;i<50;i++)
  {
    total += analogRead(UV_SENSOR);
    delay(20);
  }

  baseline = total / 50;

  delay(1000);
}

void drawMeter()
{
  display.clearDisplay();

  display.drawCircle(cx,cy,r,WHITE);
  display.drawCircle(cx,cy,r-1,WHITE);

  for(int i=0;i<=10;i++)
  {
    float angle = map(i,0,10,-90,90);
    float rad = angle * 3.1416 / 180;

    int x1 = cx + (r-6)*cos(rad);
    int y1 = cy + (r-6)*sin(rad);

    int x2 = cx + r*cos(rad);
    int y2 = cy + r*sin(rad);

    display.drawLine(x1,y1,x2,y2,WHITE);
  }

  int needleAngle = map(uvValue,0,100,-90,90);
  float rad = needleAngle * 3.1416 / 180;

  int x = cx + (r-8)*cos(rad);
  int y = cy + (r-8)*sin(rad);

  display.drawLine(cx,cy,x,y,WHITE);

  display.setTextSize(1);
  display.setCursor(0,0);
  display.print("0");

  display.setCursor(58,0);
  display.print("50");

  display.setCursor(110,0);
  display.print("100");

  display.setCursor(48,10);
  display.print(uvValue);
  display.print("%");

  display.setCursor(40,20);

  if(uvValue < 30)
    display.print("LOW");
  else if(uvValue < 70)
    display.print("MEDIUM");
  else
    display.print("HIGH");

  display.display();
}