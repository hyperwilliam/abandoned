#include "pcl/default.cpp" // Platform Compatibility Layer. Adjust for system target
#include <time.h>
#include <stdlib.h>
#include <random>
#include <iostream>
#include <iterator>
#include <functional>
#include <algorithm>
#include <ctime>
using namespace std;

int main() {
  unsigned short seed = (unsigned short)time(NULL);
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  if (!createWindow(1024, 512, "Static")) {
    printError("Window Creation Failed!");
    return 1;
  }
  static Color array[256];
  static unsigned short array_2[65535];
  for (unsigned char i = 0; i < 245; i++) {
    array[i].a = 255;
    array[i].r = (rand()) % 192;
    array[i].g = (rand()) % 48;
    array[i].b = (rand()) % 48;
  }
  for (unsigned short i = 0; i < 65534; i++) {
    array_2[i] = (unsigned short)rand();
  }
  array[0].r = 48;
  array[0].b = 48;
  array[1].r = 80;
  array[1].b = 16;
  array[2].r = 128;
  array[2].g = 32;
  array[2].b = 16;
  array[3].r = 176;
  array[3].b = 64;
  array[4].r = 192;
  array[4].g = 48;
  array[4].b = 80;
  array[5].r = 240;
  array[5].g = 48;
  array[5].b = 48;
  array[6].r = 240;
  array[6].g = 240;
  array[6].b = 240;
  array[7].r = 240;
  array[7].g = 240;
  array[7].b = 0;
  printInfo("Window Created Successfully!");
  srand(time(NULL));   // Initialization, should only be called once.
  while(ifWinClose()) {
    drawStart();
    for (int y = 0; y < GetScreenHeight(); y++) {
      for (int x = 0; x < GetScreenWidth(); x++) {
	//cout << "A";
        plotPixel(x, y, array[array_2[(unsigned short)rand()] % 127]);
      }
    }
    drawEnd();
  }
  return 0;
} 