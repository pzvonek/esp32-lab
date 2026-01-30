// JIRKA: Tohle se nachazi v kazdym zakladnim souboru `main.cpp`, ktery ten plugin PlatformIO vytvari pro kazdy novy projekt
#include <Arduino.h>

// put function declarations here:
int myFunction(int, int);

void setup() {
  // put your setup code here, to run once:
  int result = myFunction(2, 3);
}

void loop() {
  // put your main code here, to run repeatedly:
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}