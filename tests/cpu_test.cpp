#include "../chip8.h"
#include <iostream>
#include <cassert>
#include <cstdint>

#ifdef NDEBUG
#error "CPU tests require assertions enabled"
#endif

using namespace std;

// ==================================================
// HELPER FUNCTIONS
// ==================================================

int tests_passed = 0;

// Insert an opcode at the current program counter
// and execute one CPU cycle.
void execute(Chip8& chip, uint16_t opcode)
{
    assert(chip.pc < sizeof(chip.memory) - 1);

    chip.memory[chip.pc]     = (opcode >> 8) & 0xFF;
    chip.memory[chip.pc + 1] = opcode & 0xFF;

    chip.cycle();
}

void pass(const char* name)
{
    tests_passed++;
    cout << "[PASS] " << name << '\n';
}

// ==================================================
// CPU INITIALIZATION
// ==================================================

void test_initialization()
{
    Chip8 chip;

    assert(chip.pc == 0x200);
    assert(chip.I == 0);
    assert(chip.sp == 0);
    assert(chip.delay_timer == 0);
    assert(chip.sound_timer == 0);

    for (int i = 0; i < 16; i++)
    {
        assert(chip.V[i] == 0);
        assert(chip.stack[i] == 0);
        assert(chip.keys[i] == false);
    }

    for (int i = 0; i < SCREEN_W * SCREEN_H; i++)
        assert(chip.display[i] == 0);

    assert(chip.memory[0x050] == 0xF0);
    assert(chip.memory[0x051] == 0x90);
    assert(chip.memory[0x09F] == 0x80);

    pass("CPU initialization");
}

// ==================================================
// 01. 00E0 - CLEAR DISPLAY
// ==================================================

void test_00E0()
{
    Chip8 chip;

    for (int i = 0; i < SCREEN_W * SCREEN_H; i++)
        chip.display[i] = 1;

    execute(chip, 0x00E0);

    for (int i = 0; i < SCREEN_W * SCREEN_H; i++)
        assert(chip.display[i] == 0);

    assert(chip.pc == 0x202);

    pass("00E0 - Clear display");
}

// ==================================================
// 02. 00EE - RETURN FROM SUBROUTINE
// ==================================================

void test_00EE()
{
    Chip8 chip;

    chip.stack[0] = 0x350;
    chip.sp = 1;

    execute(chip, 0x00EE);

    assert(chip.pc == 0x350);
    assert(chip.sp == 0);

    pass("00EE - Return from subroutine");
}

// ==================================================
// 03. 1NNN - JUMP
// ==================================================

void test_1NNN()
{
    Chip8 chip;

    execute(chip, 0x1450);

    assert(chip.pc == 0x450);

    pass("1NNN - Jump");
}

// ==================================================
// 04. 2NNN - CALL SUBROUTINE
// ==================================================

void test_2NNN()
{
    Chip8 chip;

    execute(chip, 0x2450);

    assert(chip.pc == 0x450);
    assert(chip.sp == 1);
    assert(chip.stack[0] == 0x202);

    pass("2NNN - Call subroutine");
}

// ==================================================
// 05. 3XNN - SKIP IF VX == NN
// ==================================================

void test_3XNN()
{
    Chip8 chip;

    chip.V[3] = 42;

    execute(chip, 0x332A);

    assert(chip.pc == 0x204);

    chip.pc = 0x200;
    chip.V[3] = 10;

    execute(chip, 0x332A);

    assert(chip.pc == 0x202);

    pass("3XNN - Skip if equal");
}

// ==================================================
// 06. 4XNN - SKIP IF VX != NN
// ==================================================

void test_4XNN()
{
    Chip8 chip;

    chip.V[3] = 10;

    execute(chip, 0x432A);

    assert(chip.pc == 0x204);

    chip.pc = 0x200;
    chip.V[3] = 42;

    execute(chip, 0x432A);

    assert(chip.pc == 0x202);

    pass("4XNN - Skip if not equal");
}

// ==================================================
// 07. 5XY0 - SKIP IF VX == VY
// ==================================================

void test_5XY0()
{
    Chip8 chip;

    chip.V[2] = 50;
    chip.V[3] = 50;

    execute(chip, 0x5230);

    assert(chip.pc == 0x204);

    chip.pc = 0x200;
    chip.V[3] = 60;

    execute(chip, 0x5230);

    assert(chip.pc == 0x202);

    pass("5XY0 - Skip if registers equal");
}

// ==================================================
// 08. 6XNN - ASSIGN IMMEDIATE VALUE
// ==================================================

void test_6XNN()
{
    Chip8 chip;

    execute(chip, 0x632A);

    assert(chip.V[3] == 42);
    assert(chip.pc == 0x202);

    pass("6XNN - Assign immediate value");
}

// ==================================================
// 09. 7XNN - ADD IMMEDIATE VALUE
// ==================================================

void test_7XNN()
{
    Chip8 chip;

    chip.V[3] = 10;

    execute(chip, 0x7314);

    assert(chip.V[3] == 30);

    // Test overflow and unchanged VF
    chip.V[3] = 250;
    chip.V[0xF] = 7;

    execute(chip, 0x7314);

    assert(chip.V[3] == 14);
    assert(chip.V[0xF] == 7);

    pass("7XNN - Add immediate value");
}

// ==================================================
// 10. 8XY0 - REGISTER ASSIGNMENT
// ==================================================

void test_8XY0()
{
    Chip8 chip;

    chip.V[3] = 100;

    execute(chip, 0x8230);

    assert(chip.V[2] == 100);
    assert(chip.V[3] == 100);

    pass("8XY0 - Register assignment");
}

// ==================================================
// 11. 8XY1 - BITWISE OR
// ==================================================

void test_8XY1()
{
    Chip8 chip;

    chip.V[2] = 0b10101010;
    chip.V[3] = 0b01010101;
    chip.V[0xF] = 7;

    execute(chip, 0x8231);

    assert(chip.V[2] == 0b11111111);
    assert(chip.V[0xF] == 7);

    pass("8XY1 - Bitwise OR");
}

// ==================================================
// 12. 8XY2 - BITWISE AND
// ==================================================

void test_8XY2()
{
    Chip8 chip;

    chip.V[2] = 0b11110000;
    chip.V[3] = 0b10101010;
    chip.V[0xF] = 7;

    execute(chip, 0x8232);

    assert(chip.V[2] == 0b10100000);
    assert(chip.V[0xF] == 7);

    pass("8XY2 - Bitwise AND");
}

// ==================================================
// 13. 8XY3 - BITWISE XOR
// ==================================================

void test_8XY3()
{
    Chip8 chip;

    chip.V[2] = 0b11110000;
    chip.V[3] = 0b10101010;
    chip.V[0xF] = 7;

    execute(chip, 0x8233);

    assert(chip.V[2] == 0b01011010);
    assert(chip.V[0xF] == 7);

    pass("8XY3 - Bitwise XOR");
}

// ==================================================
// 14. 8XY4 - ADDITION WITH CARRY
// ==================================================

void test_8XY4()
{
    Chip8 chip;

    // Without carry
    chip.V[2] = 100;
    chip.V[3] = 50;

    execute(chip, 0x8234);

    assert(chip.V[2] == 150);
    assert(chip.V[0xF] == 0);

    // With carry
    chip.V[2] = 200;
    chip.V[3] = 100;

    execute(chip, 0x8234);

    assert(chip.V[2] == 44);
    assert(chip.V[0xF] == 1);

    pass("8XY4 - Addition with carry");
}

// ==================================================
// 15. 8XY5 - SUBTRACTION
// ==================================================

void test_8XY5()
{
    Chip8 chip;

    // Without borrow
    chip.V[2] = 100;
    chip.V[3] = 40;

    execute(chip, 0x8235);

    assert(chip.V[2] == 60);
    assert(chip.V[0xF] == 1);

    // With borrow
    chip.V[2] = 40;
    chip.V[3] = 100;

    execute(chip, 0x8235);

    assert(chip.V[2] == 196);
    assert(chip.V[0xF] == 0);

    // Equal values
    chip.V[2] = 50;
    chip.V[3] = 50;

    execute(chip, 0x8235);

    assert(chip.V[2] == 0);
    assert(chip.V[0xF] == 1);

    pass("8XY5 - Subtraction");
}

// ==================================================
// 16. 8XY6 - RIGHT SHIFT
// ==================================================

void test_8XY6()
{
    Chip8 chip;

    chip.V[2] = 0xFF;
    chip.V[3] = 0b00000101;

    execute(chip, 0x8236);

    assert(chip.V[2] == 0b00000010);
    assert(chip.V[0xF] == 1);
    assert(chip.V[3] == 0b00000101);

    chip.V[2] = 0xFF;
    chip.V[3] = 0b00000100;

    execute(chip, 0x8236);

    assert(chip.V[2] == 0b00000010);
    assert(chip.V[0xF] == 0);
    assert(chip.V[3] == 0b00000100);

    pass("8XY6 - Right shift");
}

// ==================================================
// 17. 8XY7 - REVERSE SUBTRACTION
// ==================================================

void test_8XY7()
{
    Chip8 chip;

    chip.V[2] = 40;
    chip.V[3] = 100;

    execute(chip, 0x8237);

    assert(chip.V[2] == 60);
    assert(chip.V[0xF] == 1);

    chip.V[2] = 100;
    chip.V[3] = 40;

    execute(chip, 0x8237);

    assert(chip.V[2] == 196);
    assert(chip.V[0xF] == 0);

    chip.V[2] = 50;
    chip.V[3] = 50;

    execute(chip, 0x8237);

    assert(chip.V[2] == 0);
    assert(chip.V[0xF] == 1);

    pass("8XY7 - Reverse subtraction");
}

// ==================================================
// 18. 8XYE - LEFT SHIFT
// ==================================================

void test_8XYE()
{
    Chip8 chip;

    chip.V[2] = 0xFF;
    chip.V[3] = 0b10000001;

    execute(chip, 0x823E);

    assert(chip.V[2] == 0b00000010);
    assert(chip.V[0xF] == 1);
    assert(chip.V[3] == 0b10000001);

    chip.V[2] = 0xFF;
    chip.V[3] = 0b00000011;

    execute(chip, 0x823E);

    assert(chip.V[2] == 0b00000110);
    assert(chip.V[0xF] == 0);
    assert(chip.V[3] == 0b00000011);

    pass("8XYE - Left shift");
}

// ==================================================
// 19. 9XY0 - SKIP IF VX != VY
// ==================================================

void test_9XY0()
{
    Chip8 chip;

    chip.V[2] = 10;
    chip.V[3] = 20;

    execute(chip, 0x9230);

    assert(chip.pc == 0x204);

    chip.pc = 0x200;
    chip.V[3] = 10;

    execute(chip, 0x9230);

    assert(chip.pc == 0x202);

    pass("9XY0 - Skip if registers unequal");
}

// ==================================================
// 20. ANNN - SET INDEX REGISTER
// ==================================================

void test_ANNN()
{
    Chip8 chip;

    execute(chip, 0xAABC);

    assert(chip.I == 0xABC);

    pass("ANNN - Set index register");
}

// ==================================================
// 21. BNNN - OFFSET JUMP
// ==================================================

void test_BNNN()
{
    Chip8 chip;

    chip.V[0] = 10;
    chip.V[3] = 50;

    execute(chip, 0xB300);

    assert(chip.pc == 0x30A);

    pass("BNNN - Offset jump");
}

// ==================================================
// 22. CXNN - RANDOM NUMBER GENERATION
// ==================================================

void test_CXNN()
{
    Chip8 chip;

    // AND with zero must always produce zero
    chip.V[2] = 255;

    execute(chip, 0xC200);

    assert(chip.V[2] == 0);

    // Check random byte masking
    for (int i = 0; i < 100; i++)
    {
        execute(chip, 0xC20F);

        assert(chip.V[2] <= 0x0F);
    }

    // Only bits selected by 0xAA may be set
    for (int i = 0; i < 100; i++)
    {
        execute(chip, 0xC2AA);

        assert((chip.V[2] & 0x55) == 0);
    }

    pass("CXNN - Random number generation");
}

// ==================================================
// 23. DXYN - SPRITE DRAWING
// ==================================================

void test_DXYN()
{
    Chip8 chip;

    chip.I = 0x300;

    chip.V[2] = 5;
    chip.V[3] = 10;

    chip.memory[0x300] = 0b11110000;

    execute(chip, 0xD231);

    // First four pixels should be ON
    for (int col = 0; col < 4; col++)
    {
        int index = 10 * SCREEN_W + 5 + col;

        assert(chip.display[index] == 1);
    }

    // Remaining four pixels should be OFF
    for (int col = 4; col < 8; col++)
    {
        int index = 10 * SCREEN_W + 5 + col;

        assert(chip.display[index] == 0);
    }

    assert(chip.V[0xF] == 0);

    // Draw the same sprite again
    execute(chip, 0xD231);

    // XOR should erase the sprite
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++)
        assert(chip.display[i] == 0);

    // Collision should be detected
    assert(chip.V[0xF] == 1);

    pass("DXYN - Sprite drawing and collision");
}

// ==================================================
// 24. EX9E - SKIP IF KEY IS PRESSED
// ==================================================

void test_EX9E()
{
    Chip8 chip;

    chip.V[2] = 0xA;
    chip.keys[0xA] = true;

    execute(chip, 0xE29E);

    assert(chip.pc == 0x204);

    chip.pc = 0x200;
    chip.keys[0xA] = false;

    execute(chip, 0xE29E);

    assert(chip.pc == 0x202);

    pass("EX9E - Skip if key is pressed");
}

// ==================================================
// 25. EXA1 - SKIP IF KEY IS NOT PRESSED
// ==================================================

void test_EXA1()
{
    Chip8 chip;

    chip.V[2] = 0xA;
    chip.keys[0xA] = false;

    execute(chip, 0xE2A1);

    assert(chip.pc == 0x204);

    chip.pc = 0x200;
    chip.keys[0xA] = true;

    execute(chip, 0xE2A1);

    assert(chip.pc == 0x202);

    pass("EXA1 - Skip if key is not pressed");
}

// ==================================================
// 26. FX07 - READ DELAY TIMER
// ==================================================

void test_FX07()
{
    Chip8 chip;

    chip.delay_timer = 60;

    execute(chip, 0xF307);

    assert(chip.V[3] == 60);

    pass("FX07 - Read delay timer");
}

// ==================================================
// 27. FX0A - WAIT FOR KEY PRESS
// ==================================================

void test_FX0A()
{
    Chip8 chip;

    chip.V[3] = 99;

    // No key pressed
    execute(chip, 0xF30A);

    assert(chip.pc == 0x200);
    assert(chip.V[3] == 99);

    // CPU should still wait
    chip.cycle();

    assert(chip.pc == 0x200);

    // Press key B
    chip.keys[0xB] = true;

    chip.cycle();

    assert(chip.V[3] == 0xB);
    assert(chip.pc == 0x202);

    pass("FX0A - Wait for key press");
}

// ==================================================
// 28. FX15 - SET DELAY TIMER
// ==================================================

void test_FX15()
{
    Chip8 chip;

    chip.V[3] = 120;

    execute(chip, 0xF315);

    assert(chip.delay_timer == 120);

    pass("FX15 - Set delay timer");
}

// ==================================================
// 29. FX18 - SET SOUND TIMER
// ==================================================

void test_FX18()
{
    Chip8 chip;

    chip.V[3] = 90;

    execute(chip, 0xF318);

    assert(chip.sound_timer == 90);

    pass("FX18 - Set sound timer");
}

// ==================================================
// 30. FX1E - ADD VX TO INDEX REGISTER
// ==================================================

void test_FX1E()
{
    Chip8 chip;

    chip.I = 0x300;
    chip.V[3] = 20;

    execute(chip, 0xF31E);

    assert(chip.I == 0x314);

    pass("FX1E - Add VX to index register");
}

// ==================================================
// 31. FX29 - FONT SPRITE ADDRESSING
// ==================================================

void test_FX29()
{
    Chip8 chip;

    for (int digit = 0; digit < 16; digit++)
    {
        chip.V[3] = digit;

        execute(chip, 0xF329);

        assert(chip.I == 0x050 + digit * 5);
    }

    pass("FX29 - Font sprite addressing");
}

// ==================================================
// 32. FX33 - BCD CONVERSION
// ==================================================

void test_FX33()
{
    Chip8 chip;

    chip.I = 0x300;

    // Test every possible 8-bit value
    for (int value = 0; value < 256; value++)
    {
        chip.pc = 0x200;
        chip.V[3] = value;

        execute(chip, 0xF333);

        assert(chip.memory[0x300] == value / 100);
        assert(chip.memory[0x301] == (value / 10) % 10);
        assert(chip.memory[0x302] == value % 10);
        assert(chip.I == 0x300);
    }

    pass("FX33 - BCD conversion");
}

// ==================================================
// 33. FX55 - STORE REGISTERS
// ==================================================

void test_FX55()
{
    Chip8 chip;

    chip.I = 0x300;

    for (int i = 0; i < 16; i++)
        chip.V[i] = i * 10;

    execute(chip, 0xFF55);

    for (int i = 0; i < 16; i++)
        assert(chip.memory[0x300 + i] == i * 10);

    // Original CHIP-8 increments I by X + 1 (16 registers here)
    assert(chip.I == 0x310);

    pass("FX55 - Store registers");
}

// ==================================================
// 34. FX65 - LOAD REGISTERS
// ==================================================

void test_FX65()
{
    Chip8 chip;

    chip.I = 0x300;

    for (int i = 0; i < 16; i++)
        chip.memory[0x300 + i] = i * 10;

    execute(chip, 0xFF65);

    for (int i = 0; i < 16; i++)
        assert(chip.V[i] == i * 10);

    // Original CHIP-8 increments I by X + 1 (16 registers here)
    assert(chip.I == 0x310);

    pass("FX65 - Load registers");
}

// ==================================================
// ADDITIONAL TESTS AND EDGE CASES
// ==================================================

// Timer decrement and underflow prevention
void test_timers()
{
    Chip8 chip;

    chip.delay_timer = 2;
    chip.sound_timer = 1;

    chip.tickTimers();

    assert(chip.delay_timer == 1);
    assert(chip.sound_timer == 0);

    chip.tickTimers();

    assert(chip.delay_timer == 0);
    assert(chip.sound_timer == 0);

    chip.tickTimers();

    assert(chip.delay_timer == 0);
    assert(chip.sound_timer == 0);

    pass("Timer ticking and underflow prevention");
}

// Nested subroutine calls
void test_nested_subroutines()
{
    Chip8 chip;

    execute(chip, 0x2300);

    assert(chip.pc == 0x300);
    assert(chip.sp == 1);
    assert(chip.stack[0] == 0x202);

    execute(chip, 0x2400);

    assert(chip.pc == 0x400);
    assert(chip.sp == 2);
    assert(chip.stack[1] == 0x302);

    execute(chip, 0x00EE);

    assert(chip.pc == 0x302);
    assert(chip.sp == 1);

    execute(chip, 0x00EE);

    assert(chip.pc == 0x202);
    assert(chip.sp == 0);

    pass("Nested subroutine calls");
}

// Stack overflow protection
void test_stack_overflow()
{
    Chip8 chip;

    chip.sp = 16;

    execute(chip, 0x2300);

    assert(chip.sp == 16);
    assert(chip.pc == 0x202);

    pass("Stack overflow protection");
}

// Stack underflow protection
void test_stack_underflow()
{
    Chip8 chip;

    chip.sp = 0;

    execute(chip, 0x00EE);

    assert(chip.sp == 0);
    assert(chip.pc == 0x202);

    pass("Stack underflow protection");
}

// Horizontal sprite wrapping
void test_horizontal_wrapping()
{
    Chip8 chip;

    chip.I = 0x300;
    chip.memory[0x300] = 0b11000000;

    chip.V[2] = 63;
    chip.V[3] = 0;

    execute(chip, 0xD231);

    assert(chip.display[63] == 1);
    assert(chip.display[0] == 1);

    pass("Horizontal sprite wrapping");
}

// Vertical sprite wrapping
void test_vertical_wrapping()
{
    Chip8 chip;

    chip.I = 0x300;

    chip.memory[0x300] = 0b10000000;
    chip.memory[0x301] = 0b10000000;

    chip.V[2] = 0;
    chip.V[3] = 31;

    execute(chip, 0xD232);

    assert(chip.display[31 * SCREEN_W] == 1);
    assert(chip.display[0] == 1);

    pass("Vertical sprite wrapping");
}

// Invalid program counter
void test_pc_bounds()
{
    Chip8 chip;

    chip.pc = 4095;

    chip.cycle();

    assert(chip.pc == 4095);

    chip.pc = 4096;

    chip.cycle();

    assert(chip.pc == 4096);

    pass("Program counter bounds protection");
}

// Invalid keyboard index
void test_key_bounds()
{
    Chip8 chip;

    chip.V[2] = 255;

    execute(chip, 0xE29E);

    assert(chip.pc == 0x202);

    execute(chip, 0xE2A1);

    assert(chip.pc == 0x204);

    pass("Keyboard bounds protection");
}

// Invalid memory access
void test_memory_bounds()
{
    Chip8 chip;

    chip.I = 4095;
    chip.memory[4095] = 77;

    chip.V[0] = 10;
    chip.V[1] = 20;

    // Invalid BCD write
    execute(chip, 0xF133);

    assert(chip.memory[4095] == 77);

    // Invalid register store
    execute(chip, 0xF155);

    assert(chip.memory[4095] == 77);

    // Invalid register load
    execute(chip, 0xF165);

    assert(chip.V[0] == 10);
    assert(chip.V[1] == 20);

    // Invalid sprite read
    execute(chip, 0xD012);

    for (int i = 0; i < SCREEN_W * SCREEN_H; i++)
        assert(chip.display[i] == 0);

    pass("Memory bounds protection");
}

// VF used as an arithmetic operand
void test_flag_register_operand()
{
    Chip8 chip;

    chip.V[2] = 255;
    chip.V[0xF] = 2;

    execute(chip, 0x82F4);

    assert(chip.V[2] == 1);
    assert(chip.V[0xF] == 1);

    chip.V[2] = 100;
    chip.V[0xF] = 50;

    execute(chip, 0x82F5);

    assert(chip.V[2] == 50);
    assert(chip.V[0xF] == 1);

    pass("VF used as arithmetic operand");
}

// ==================================================
// MAIN TEST RUNNER
// ==================================================

int main()
{
    cout << "========================================\n";
    cout << "       CHIP-8 CPU TEST SUITE\n";
    cout << "========================================\n\n";

    test_initialization();

    cout << "\n--- OPCODE TESTS ---\n\n";

    test_00E0();
    test_00EE();
    test_1NNN();
    test_2NNN();
    test_3XNN();
    test_4XNN();
    test_5XY0();
    test_6XNN();
    test_7XNN();

    test_8XY0();
    test_8XY1();
    test_8XY2();
    test_8XY3();
    test_8XY4();
    test_8XY5();
    test_8XY6();
    test_8XY7();
    test_8XYE();

    test_9XY0();
    test_ANNN();
    test_BNNN();
    test_CXNN();
    test_DXYN();

    test_EX9E();
    test_EXA1();

    test_FX07();
    test_FX0A();
    test_FX15();
    test_FX18();
    test_FX1E();
    test_FX29();
    test_FX33();
    test_FX55();
    test_FX65();

    cout << "\n--- ADDITIONAL TESTS ---\n\n";

    test_timers();
    test_nested_subroutines();
    test_stack_overflow();
    test_stack_underflow();
    test_horizontal_wrapping();
    test_vertical_wrapping();
    test_pc_bounds();
    test_key_bounds();
    test_memory_bounds();
    test_flag_register_operand();

    cout << "\n========================================\n";
    cout << "All tests passed successfully!\n";
    cout << "Total tests passed: " << tests_passed << '\n';
    cout << "========================================\n";

    return 0;
}