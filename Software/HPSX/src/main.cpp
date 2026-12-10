#include "libs/pcl/default.cpp" // Platform Compatibility Layer. Adjust for system target
#include <cstdlib>
struct regs {
  unsigned int r[32];
  unsigned int pc;
} registers;

struct console {
  unsigned char bios[512 * 1024];
  unsigned char iocache[512];
  unsigned char expRegion2[8 * 1024];
  unsigned char io[8 * 1024];
  unsigned char expRegion1[8192 * 1024]; // Phew! i though i was gonna have to make this a global for a second.
  // coprocessor 0
  unsigned int c0[32]; // i'll put 32 here bcus stability
  bool crash;
};


bool getBit(unsigned int number, unsigned char position) {
  return ((number >> position) & 1) == 1;
}

unsigned char getByte(unsigned int number, unsigned char position) {
  return ((number >> (position * 8) & 0xFF));
}

unsigned int read32(unsigned int address, console &ps1) {
  cout << "Memory Read At 0x" << hex << address << dec << "\n";
  if (address % 4 != 0)
    printError("Unaligned Memory Read!");
  if (address >= 0xBF000000 && address <= 0xBF800000)
    return ps1.expRegion1[address - 0xBF000000] + ((ps1.expRegion1[address - 0xBEFFFFFF]) << 8) + ((ps1.expRegion1[address - 0xBEFFFFFE]) << 16) + ((ps1.expRegion1[address - 0xBEFFFFFD]) << 24);
  if (address >= 0xBF002000 && address <= 0xBF804000)
    return ps1.expRegion2[address - 0xBF802000] + ((ps1.expRegion2[address - 0xBF801FFF]) << 8) + ((ps1.expRegion2[address - 0xBF801FFE]) << 16) + ((ps1.expRegion2[address - 0xBF801FFD]) << 24);
  if (address >= 0xBFC00000 && address <= 0xBFC80000)
    return ps1.bios[address - 0xBFC00000] + ((ps1.bios[address - 0xBFBFFFFF]) << 8) + ((ps1.bios[address - 0xBFBFFFFE]) << 16) + ((ps1.bios[address - 0xBFBFFFFD]) << 24);
  printError("Read To Unmapped Memory!");
  ps1.crash = true;
  return 0x4E554C4C;
}

void store32(unsigned int address, unsigned int value,console &ps1) {
  cout << "Memory Write At 0x" << hex << address << " With Value 0x" << value << dec << "\n";
  if (ps1.c0[12] & 0x10000) {
    printInfo("Writing in cache mode :)");
    return;
  }
  if (address % 4 != 0)
    printError("Unaligned Memory Write!");
  if (address >= 0x1F000000 && address <= 0x1F800000) {
    ps1.expRegion1[address - 0x1F000000] = getByte(value, 0);
    ps1.expRegion1[address - 0x1EFFFFFF] = getByte(value, 1);
    ps1.expRegion1[address - 0x1EFFFFFE] = getByte(value, 2);
    ps1.expRegion1[address - 0x1EFFFFFD] = getByte(value, 3);
    return;
  }
  if (address >= 0x1F801000 && address <= 0x1F802000) {
    ps1.io[address - 0x1F001000] = getByte(value, 0);
    ps1.io[address - 0x1F000FFF] = getByte(value, 1);
    ps1.io[address - 0x1F000FFE] = getByte(value, 2);
    ps1.io[address - 0x1F000FFD] = getByte(value, 3);
    return;
  }
  if (address >= 0xBF000000 && address <= 0xBF800000) {
    ps1.expRegion1[address - 0xBF000000] = getByte(value, 0);
    ps1.expRegion1[address - 0xBEFFFFFF] = getByte(value, 1);
    ps1.expRegion1[address - 0xBEFFFFFE] = getByte(value, 2);
    ps1.expRegion1[address - 0xBEFFFFFD] = getByte(value, 3);
    return;
  }
  if (address >= 0xBF802000 && address <= 0xBF804000) {
    ps1.expRegion2[address - 0xBF802000] = getByte(value, 0);
    ps1.expRegion2[address - 0xBF801FFF] = getByte(value, 1);
    ps1.expRegion2[address - 0xBF801FFE] = getByte(value, 2);
    ps1.expRegion2[address - 0xBF801FFD] = getByte(value, 3);
    return;
  }
  if (address >= 0xBFC00000 && address <= 0xBFC80000) {
    ps1.bios[address - 0xBFC00000] = getByte(value, 0);
    ps1.bios[address - 0xBFBFFFFF] = getByte(value, 1);
    ps1.bios[address - 0xBFBFFFFE] = getByte(value, 2);
    ps1.bios[address - 0xBFBFFFFD] = getByte(value, 3);
    return;
  }
  if (address >= 0xFFFE0000 && address <= 0xFFFE0400) {
    ps1.bios[address - 0xFFFE0000] = getByte(value, 0);
    ps1.bios[address - 0xFFFDFFFF] = getByte(value, 1);
    ps1.bios[address - 0xFFFDFFFE] = getByte(value, 2);
    ps1.bios[address - 0xFFFDFFFD] = getByte(value, 3);
    return;
  }
  printError("Write To Unmapped Memory!");
  ps1.crash = true;
  return;
}

void parseC0Opc(unsigned int dword, console &ps1, regs &registers) {
  unsigned char opcode = (dword & 0xfc000000) >> 28;
  // "J" Type Value
  unsigned int address = (dword & 0x03FFFFFF);
  // "I" Type Value
  unsigned short imm = (dword & 0xFFFF);
  // "R" Type Values
  unsigned char rs = (dword >> 21) & 0x1F;
  unsigned char rt = (dword >> 16) & 0x1F;
  unsigned char rd = (dword >> 11) & 0x1F;
  unsigned char shamt = (dword >> 6) & 0x1F;
  unsigned char funct = dword & 0x3F;
  switch(opcode) {
    case 4:
      ps1.c0[rd] = registers.r[rt];
      return;
  }
  printError("CoProcessor 0 Invalid Opcode!");
  ps1.crash = true;
  return;
}

void parseOpc(regs &registers, console &ps1) {
  unsigned int dword = read32(registers.pc, ps1);
  unsigned char opcode = (dword & 0xfc000000) >> 26;
  // "J" Type Value
    unsigned int address = (dword & 0x03FFFFFF);
  // "I" Type Value
    unsigned short imm = (dword & 0xFFFF);
  // "R" Type Values
    unsigned char rs = (dword >> 21) & 0x1F;
    unsigned char rt = (dword >> 16) & 0x1F;
    unsigned char rd = (dword >> 11) & 0x1F;
    unsigned char shamt = (dword >> 6) & 0x1F;
    unsigned char funct = dword & 0x3F;
  cout << "REGS AT PC: " << hex << registers.pc << "\n";
  for (unsigned char i = 1; i < 32; i++)
    cout << "r" << dec << (unsigned short)i << hex << ": " << registers.r[i] << "\n";
  for (unsigned char i = 0; i < 32; i++)
    cout << "coprocessor 0 r" << dec << (unsigned short)i << hex << ": " << ps1.c0[i] << "\n";

  switch(opcode) {
    case 43:
      store32(registers.r[rs] + (short)imm, registers.r[rt], ps1);
      return;
    case 16:
       parseC0Opc(dword, ps1, registers);
      return;
    case 15:
      registers.r[rt] = imm << 16;
      return;
    case 13:
      registers.r[rt] = registers.r[rs] | imm;
      return;
    case 9:
      registers.r[rt] = registers.r[rs] + (short)imm;
      return;
    case 8:
      if (registers.r[rs] > 0x80000000) {
        if ((registers.r[rs] + imm) < 0x80000000) {
          printError("OVERFLOW in ADDI opcode, i dont handle this yet :(");
          ps1.crash = true;
        }
      } else {
        if ((registers.r[rs] + imm) > 0x80000000) {
          printError("OVERFLOW in ADDI opcode, i dont handle this yet :(");
          ps1.crash = true;
        }
      }
      registers.r[rt] = registers.r[rs] + imm;
      return;
    case 5:
      registers.pc += 4;
      parseOpc(registers, ps1);
      if (registers.r[rs] != registers.r[rt]) {
        registers.pc += (short)imm * 4;
        registers.pc -= 4;
        registers.r[0] = 0;
      }
      return;
    case 2:
      registers.pc += 4;
      parseOpc(registers, ps1);
      registers.r[0] = 0;
      registers.pc = (registers.pc & 0xF0000000) | address << 2;
      registers.pc -= 4;
      return;
    case 0:
      switch(funct) {
        case 0:
          registers.r[rd] = registers.r[rt] << shamt;
          return;
        case 37:
          registers.r[rd] = registers.r[rt] | registers.r[rs];
          return;
      }
  }

  printError("FATAL! Invalid Opcode Exception");
  cout << "PC: 0x" << hex << registers.pc << "\n" << "OPCODE: 0x" << dword << " or " << dec <<(unsigned short)opcode<< "\n";
  ps1.crash = true;
  return;
}

void drawPixel(unsigned int x, unsigned int y, Color color) {
  unsigned int xpos = x * 3;
  unsigned int ypos = y * 3;
  plotRect(xpos, ypos, 3,3, color);
  return;
}
int main(int argc, char *argv[]) {
  cout << "Started!";
  const char *filename = "target.iso";
  bool cdMissing = false;
  if (argc >= 2) {
    filename = argv[1];
  } else {
    filename = "target.iso";
  }
  if (fsExists(filename)) {
    printInfo("ANALYSER Started!");
  } else {
    printWarn("Console Will Be Booted Without a CD.");
    cdMissing = true;
  }

  if (fsExists("SCPH.ROM")) {
    printInfo("BIOS FILE FOUND!");
  } else {
    printError("You Need A BIOS Image To Run HyperPSX (Name Your BIOS File SCPH.ROM)");
    return 3;
  }

  if (!createWindow(960, 720, "HyperPSX")) {
    printError("Window Creation Failed!");
    return 1;
  }
  printInfo("Window Created Successfully!");
  static console ps1;
  unsigned char* fsTemp = fsOpen("SCPH.ROM", 512 * 1024, 0);
  registers.pc = 0xBFC00000;
  for (unsigned int i = 0; i < (512 * 1024); i++)
    ps1.bios[i] = fsTemp[i];
  while(ifWinClose()) {
    drawStart();
    clearBG((Color) {0,0,255,255});
    print("No Signal", 480 - 128, 360, 64, (Color) {0,255,0,255});
    for (unsigned char i = 0; i < 60; i++) {
      if (!ps1.crash) {
        parseOpc(registers, ps1);
        registers.r[0] = 0;
        registers.pc += 4;
      }
    }
    drawEnd();
  }
  return 0;
} 

