#include "chip8.h"
#include <fstream>
#include <cstring>
using namespace std;


Chip8::Chip8()
{
    constexpr uint16_t FONT_START = 0x050;
    constexpr int FONT_SIZE = 80;

    const uint8_t font[FONT_SIZE]=
    {
       0xF0,0x90,0x90,0x90,0xF0,
       0x20,0x60,0x20,0x20,0x70,
       0xF0,0x10,0xF0,0x80,0xF0,
       0xF0,0x10,0xF0,0x10,0xF0,
       0x90,0x90,0xF0,0x10,0x10,
       0xF0,0x80,0xF0,0x10,0xF0,
       0xF0,0x80,0xF0,0x90,0xF0,
       0xF0,0x10,0x20,0x40,0x40,
       0xF0,0x90,0xF0,0x90,0xF0,
       0xF0,0x90,0xF0,0x10,0xF0,
       0xF0,0x90,0xF0,0x90,0x90,
       0xE0,0x90,0xE0,0x90,0xE0,
       0xF0,0x80,0x80,0x80,0xF0,
       0xE0,0x90,0x90,0x90,0xE0,
       0xF0,0x80,0xF0,0x80,0xF0,
       0xF0,0x80,0xF0,0x80,0x80
    };

    for (int i=0;i<FONT_SIZE;i++)
    {
       memory[FONT_START+i]=font[i];
    }
}

// ROM loader
bool Chip8::loadROM(const char* path)
{
    constexpr uint16_t ROM_START = 0x200;
    ifstream file(path,ios::binary);
    if(!file.is_open()) return false;

    file.seekg(0,ios::end);
    const streamsize size=file.tellg();
    if (size<=0 || size>sizeof(memory)-ROM_START) 
        return false;
    
    file.seekg(0,ios::beg);
    file.read(reinterpret_cast<char*>(&memory[ROM_START]),size);

    return !file.fail();
}

// Timer management
void Chip8::tickTimers()
{
    if(delay_timer>0)
      delay_timer--;
    if(sound_timer>0)
      sound_timer--;
}

// CPU instruction cycle
void Chip8::cycle()
{
    //Fetch the opcode

    //Increment the program counter

    //Decode the opcode

    //Execute the instruction
}