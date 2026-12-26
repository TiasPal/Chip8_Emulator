#include "chip8.h"
#include <fstream>
#include <random>
#include <cstring>
using namespace std;

constexpr uint16_t FONT_START = 0x050;
constexpr int FONT_SIZE = 80;
constexpr uint16_t ROM_START = 0x200;


Chip8::Chip8()
{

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
    ifstream file(path,ios::binary);
    if(!file.is_open()) return false;

    file.seekg(0,ios::end);
    const streamsize size=file.tellg();
    if (size<= 0 || size> static_cast<streamsize>(sizeof(memory) - ROM_START)) return false;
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
    if (pc >= sizeof(memory) - 1) return;
    uint16_t opcode=(memory[pc]<<8)|memory[pc + 1];
    pc+=2;

    //Decode the opcode
    uint8_t group=(opcode & 0xF000) >> 12;
    uint8_t X=(opcode & 0x0F00) >> 8;
    uint8_t Y=(opcode & 0x00F0) >> 4;
    uint8_t N=(opcode & 0x000F);
    uint8_t NN=(opcode & 0x00FF);
    uint16_t NNN=(opcode & 0x0FFF);

    //Execute the instruction
    switch (group)
    {
        case 0x0:
        {
            if (opcode == 0x00E0)   // Clear screen
            {
              for(int i=0;i<SCREEN_W*SCREEN_H;i++)
              display[i] = 0;
            }
            else if(opcode == 0x00EE) // Return from subroutine to the stored adddress
            {
                if (sp==0) return;
                sp--;
                pc = stack[sp];
            }
            break;
        }


        case 0x1:
            pc=NNN; // 1NNN: Jump to address
            break;
        case 0x6:
            V[X]=NN;  // 6XNN: Assign immediate value
            break;
        case 0x7:
            V[X]+=NN;  // 7XNN: Add immediate value
            break;
        case 0xA:
            I=NNN;    // ANNN: Set index register
            break;
        

        // Conditional->Skip next instructions    
        case 0x3:
            if (V[X]==NN) pc+=2;
            break;
        case 0x4:
            if (V[X]!=NN) pc+=2;
            break;
        case 0x5:
            if (N==0 && V[X]==V[Y]) pc+=2;
            break;
        case 0x9:
            if (N==0 && V[X]!=V[Y]) pc+=2;
            break;            


        //Arithmetic operations
        case 0x8:
        {
          switch (N)
          {
            case 0x0:
               V[X]=V[Y];  // 8XY0: Register assignment
               break;

            case 0x1:
               V[X]|= V[Y];  // 8XY1: Bitwise OR
               break;

            case 0x2:
               V[X]&= V[Y];  // 8XY2: Bitwise AND
               break;

            case 0x3:
               V[X]^= V[Y]; // 8XY3: Bitwise XOR 
               break;

            case 0x4:
            {
                uint16_t sum = V[X]+V[Y];  // 8XY4: Addition with carry
                V[X] = sum % 256;
                V[0xF]= sum >=256?1:0;
                break;
            }

            case 0x5:
            {
                uint8_t subtract = V[X] - V[Y];   // 8XY5: Subtraction with borrow
                uint8_t flag = (V[X] >= V[Y]) ? 1 : 0;
                V[X] = subtract;
                V[0xF] = flag;
                break;
            }

            case 0x6:
            {
               uint8_t value = V[Y]; // 8XY6: Right shift
               uint8_t flag = value & 0x01;
               V[X] = value >> 1;
               V[0xF] = flag;
               break;
            }

            case 0x7:
            { 
               uint8_t subtract = V[Y] - V[X];  // 8XY7: Reverse subtraction
               uint8_t flag = (V[Y] >= V[X]) ? 1 : 0;
               V[X] = subtract;
               V[0xF] = flag;
               break;
            }

            case 0xE:
            {
               uint8_t value = V[Y];    // 8XYE: Left shift
               uint8_t flag = (value & 0x80) >> 7;
               V[X] = static_cast<uint8_t>(value << 1);
               V[0xF] = flag;
               break; 
            }

            default:
               break;    
           } 
           break;
        }
           

        // Calling Subroutine   
        case 0x2:
        {
            if(sp>=16) return;
            stack[sp] = pc;
            sp++;
            pc=NNN;
            break;
        }


        // Offset jump
        case 0xB:
           pc = NNN+V[0];
           break;


        // Random number generation   
        case 0xC:
        {
            static mt19937 rng(random_device{}());
            static uniform_int_distribution<int> dist(0, 255);
            uint8_t random_byte = dist(rng);
            V[X]=random_byte & NN;
            break;
        }  


        // Timer instructions
        case 0xF:
        { 
           switch (NN)
           {
            case 0x07:
              V[X] =delay_timer;  // FX07: Read delay timer
              break;
            
            case 0x15:
              delay_timer =V[X]; // FX15: Set delay timer
              break;

            case 0x18:
              sound_timer =V[X];// FX18: Set sound timer
              break;

            // Memory operations  
            case 0x1E:
               I+=V[X];  // FX1E: Add VX to I
               break;
            
            case 0x29:
               I = FONT_START + (V[X] & 0x0F) * 5; // FX29: Locate hexadecimal font sprite
               break;
            
            case 0x33:
            {
              if (I + 2 >= static_cast<int>(sizeof(memory))) return;  // FX33: Binary-coded decimal conversion
              memory[I]=V[X]/100;
              memory[I+1]=(V[X]%100)/10;
              memory[I+2]=(V[X]%100)%10;
              break;
            }

            case 0x55:
            {
               if (I+X>=sizeof(memory)) return; // FX55: Store registers V0 through VX
               for (int i=0;i<=X;i++)
                memory[I+i] = V[i];
               I+=X+1; 
               break;
            }
            
            case 0x65:
            {
                if (I+X>=sizeof(memory)) return;  // FX65: Load registers V0 through VX
                for(int i=0;i<=X;i++)
                    V[i]=memory[I+i];
                I+=X+1;    
                break;
            }

            //Key Press Waiting
            case 0x0A:
            {
                bool key_pressed=false;
                for (int i=0;i<16;i++)
                {
                    if (keys[i])
                    {
                        V[X]=i;
                        key_pressed = true;
                        break;
                    }
                }
                if(!key_pressed)
                    pc-=2;

                break;
            }
            
            default:
              break;
           }
           break;
        }

        // Sprite drawing and collision detection
        case 0xD:
        {
           if(N==0) return;
           if(I+N>sizeof(memory)) return;
           int start_X=V[X]%SCREEN_W;
           int start_Y=V[Y]%SCREEN_H;
           V[0xF]=0;

          for (int row = 0;row<N;row++)
          {
            uint8_t sprite_byte=memory[I + row];
            for (int col=0;col<8;col++)
            {
               if(sprite_byte & (0x80>> col))
               {
                  int pixel_X = (start_X + col) % SCREEN_W;
                  int pixel_Y = (start_Y + row) % SCREEN_H;
                  int index = pixel_Y * SCREEN_W + pixel_X;
                  if(display[index]==1)
                    V[0xF]=1;
                  display[index]^=1;  
               }
           }
         }
         break;
        }

        //Key Inputs
        case 0xE:
        {
             if (V[X]>=16) break;
            switch(NN)
            {
              case 0x9E:  // Skip if key is pressed
                if (keys[V[X]])
                  pc += 2;
                break;

              case 0xA1:  // Skip if key is not pressed
                if (!keys[V[X]])  
                  pc += 2;
                break;
                
              default:break; 
            }   
            break;
        }
    }
}