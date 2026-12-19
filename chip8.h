#pragma once
#include <cstdint>
constexpr int SCREEN_W = 64;
constexpr int SCREEN_H = 32;

struct Chip8 
{
    // 4kb RAM..initialized to zero
    // Address range-> 0x000 - 0xFFF
    // ROM programs...start->0x200
    uint8_t memory[4096]={};   
    
    uint8_t V[16]={};          // registers V0..VF

    uint16_t stack[16]={};     // Stack containing 16 entries of 16 bits each
    uint8_t sp = 0;           // Stack pointer

    bool keys[16]={};         //16 hexadecimal keys (0x0 to 0xF)
    uint16_t I = 0;          // Index register -> store memory addresses
    uint16_t pc = 0x200;     // Program counter
    
    uint8_t delay_timer = 0;  //8-bit delay timer->timing operations. If >0 decreasing at 60hz to 0
    uint8_t sound_timer = 0;  //8-bit sound timer->audio output. If >0 decreasing at 60hz to 0

    // Monochrome display buffer containing 64 * 32 = 2048 pixels
    // 0->OFF 1->ON
    // display[y * SCREEN_W + x]
    uint8_t display[SCREEN_W*SCREEN_H]={}; 

    Chip8();

    /* Opens a CHIP-8 ROM file in binary mode
       Loads its contents into memory starting at address 0x200
       Returns true if loading is successful
       Returns false if loading fails */ 
    bool loadROM(const char* path);

    /* Updates the delay timer and sound timer
       Decrements each timer by 1 if its value is greater than zero
       Must be called at a frequency of 60 Hz*/
    void tickTimers(); 

    /* Executes one complete CPU instruction cycle
       1. Fetch:   Read two bytes from memory to form a 16-bit opcode
       2. Decode:  Identify the instruction and extract its operands
       3. Execute: Perform the operation specified by the opcode */
    void cycle();
};