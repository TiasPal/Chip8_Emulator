#include "chip8.h"
#include <iostream>
#include <exception>
#include <chrono>
#include <thread>
#include <string>
#include <cmath>

using namespace std;
using namespace std::chrono;

int main(int argc, char* argv[])
{
   if(argc<2||argc>3)
   {
      cerr << "Wrong command format\n";
      return 1;
   }
   const char* ROM_path=argv[1];
   double CPU_Hz=700.0;
   if(argc==3)
   {
      try
      {
        size_t pos;
        CPU_Hz=stod(argv[2],&pos);
        if(CPU_Hz<=0 || pos!=string(argv[2]).size() || !isfinite(CPU_Hz))
        {
            cerr << "Invalid CPU frequency\n";
            return 1;
        }
      }
      catch(const exception&)
      {
        cerr << "Invalid CPU frequency\n";
        return 1;
      }
      
   }
   constexpr double Timer_frequency=60.0;
   Chip8 chip;
   if(!chip.loadROM(ROM_path))
   {
      cerr << "Failed to load ROM: " << ROM_path << '\n';
      return 1;
   }
   cout << "ROM loaded: " << ROM_path << '\n';
   cout << "CPU frequency: " << CPU_Hz << " Hz\n";
   cout << "Timer frequency: " << Timer_frequency << " Hz\n";

   const double CPU_interval=1.0/(CPU_Hz);
   constexpr double Timer_interval=1.0/(Timer_frequency);
   auto previousTime=steady_clock::now();
   double deltaTime=0.0;
   double CPU_accumulator=0.0;
   double Timer_accumulator=0.0;
   
   return 0; 
}