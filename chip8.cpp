#include "chip8.h"
#include <fstream>
#include <cstring>


Chip8::Chip8()
{
    //Load hexadecimal font sprites into memory
}

// ROM loader
bool Chip8::loadROM(const char* path)
{
    // Open the ROM file in binary mode

    //Determine the size of the ROM

    //Check whether the ROM fits in memory

    //Load ROM into memory starting at 0x200

    return false;
}

// Timer management
void Chip8::tickTimers()
{
    //Decrement delay timer if greater than zero

    //Decrement sound timer if greater than zero
}

// CPU instruction cycle
void Chip8::cycle()
{
    //Fetch the opcode

    //Increment the program counter

    //Decode the opcode

    //Execute the instruction
}