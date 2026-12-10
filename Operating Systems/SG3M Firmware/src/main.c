unsigned char* fbbase = (unsigned char)0x9000000;
//#include "embeddedFont.c"
//#include "fbLib.c"
//void call() {
  //for (unsigned int i = 0x9000000; i < 0x9177000; i += 2) {
    //*(unsigned short*) (i) = i & 0xFFFF;
  //}
//}
void init() {
  for (unsigned int i = 0x9000000; i < 0x9177000; i += 2) {
    *(unsigned short*) (i) = 0b11111;
  }
  //call();
  //terminal_highres(480, 800, 8, 15, 0x9000000, (uint32_t)ramdisk, 0, 960);
  //terminal_writestring("And would you look at that.\n");
  //terminal_writestring("Maybe i should port UntitledOS to this\n");
  for (;;) {}
  //while (1) {
  //  for (unsigned char offset = 0; offset < 128; offset += 2) {
  //    for (unsigned int i = 0x9000000; i < 0x9177000; i += 2) {
  //      *(unsigned short*) (i + (offset * 2)) = i & 0xFFFF;
  //    }
  //  }
  //}
}
