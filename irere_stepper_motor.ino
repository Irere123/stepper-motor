#include <Stepper.h>

const int stepsPerRevolution = 2048;
const int in1Pin = 8;
const int in2Pin = 9;
const int in3Pin = 10;
const int in4Pin = 11;

Stepper myStepper(stepsPerRevolution, in1Pin, in3Pin, in2Pin, in4Pin);

String inputCommand = "";

void setup() {
  Serial.begin(9600);
  myStepper.setSpeed(15);
  Serial.println("Stepper initialized!");
  Serial.println("Command format: rotate <angle>");
  Serial.println("Example: rotate 90 or rotate -180");
}

void loop() {
  if (Serial.available() > 0) {
    inputCommand = Serial.readStringUntil('\n');
    inputCommand.trim();

    if (inputCommand.startsWith("rotate")) {
      int spaceIndex = inputCommand.indexOf(' ');
      if (spaceIndex > 0) {
        String angleStr = inputCommand.substring(spaceIndex + 1);
        float angle = angleStr.toFloat();

        int steps = (int)(angle / 360.0 * stepsPerRevolution);

        Serial.print("Turning motor by ");
        Serial.print(angle);
        Serial.println(" degrees...");

        myStepper.step(steps);

        Serial.println("Rotation complete.");
      } else {
        Serial.println("Invalid input. Try: rotate <angle>");
      }
    } else {
      Serial.println("Unknown command. Expected: rotate <angle>");
    }
  }
}
