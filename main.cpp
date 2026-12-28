#include "chip8.h"
#include "display.h"
#include <iostream>
#include <cstdint>
#include <exception>
#include <chrono>
#include <string>
#include <cmath>

using namespace std;
using namespace std::chrono;

int main(int argc, char* argv[])
{
   try
   {
   if (argc < 2 || argc > 3)
   {
      cerr << "Wrong command format\n";
      return 1;
   }

   const char* ROM_path = argv[1];
   double CPU_Hz = 700.0;

   if (argc == 3)
   {
      try
      {
         size_t pos;
         CPU_Hz = stod(argv[2], &pos);
         if (CPU_Hz <= 0 || CPU_Hz > 1000 || pos != string(argv[2]).size() ||
             !isfinite(CPU_Hz) || (int)CPU_Hz != CPU_Hz)
         {
            cerr << "Invalid CPU frequency\n";
            return 1;
         }
      }
      catch (const exception&)
      {
         cerr << "Invalid CPU frequency\n";
         return 1;
      }
   }

   constexpr double Timer_frequency = 60.0;
   Chip8 chip;
   if (!chip.loadROM(ROM_path))
   {
      cerr << "Failed to load ROM: " << ROM_path << '\n';
      return 1;
   }

   cout << "ROM loaded: " << ROM_path << '\n';
   cout << "CPU frequency: " << CPU_Hz << " Hz\n";
   cout << "Timer frequency: " << Timer_frequency << " Hz\n";

   constexpr int PIXEL_SCALE = 10;
   Display display(SCREEN_W, SCREEN_H, PIXEL_SCALE, "CHIP-8 Emulator");

   const double CPU_interval = 1.0 / CPU_Hz;
   constexpr double Timer_interval = 1.0 / Timer_frequency;

   auto previousTime = steady_clock::now();
   double deltaTime = 0.0;
   double CPU_accumulator = 0.0;
   double Timer_accumulator = 0.0;
   double elapsedTime = 0.0;
   uint64_t instructioncount = 0;
   uint64_t timercount = 0;

   while (!display.shouldClose())
   {  display.updateInput(chip.keys);
      auto currentTime = steady_clock::now();
      deltaTime = duration<double>(currentTime - previousTime).count();
      elapsedTime += deltaTime;
      previousTime = currentTime;

      if (deltaTime > 0.25) deltaTime = 0.25;
      CPU_accumulator += deltaTime;
      Timer_accumulator += deltaTime;

      while (CPU_accumulator >= CPU_interval)
      {
         chip.cycle();
         CPU_accumulator -= CPU_interval;
         instructioncount++;
      }

      while (Timer_accumulator >= Timer_interval)
      {
         chip.tickTimers();
         Timer_accumulator -= Timer_interval;
         timercount++;
      }

      display.updateSound(chip.sound_timer > 0);
      display.render(chip.display);
   }

   cout << "Instructions executed: " << instructioncount << '\n';
   cout << "Timer ticks: " << timercount << '\n';
   cout << "Elapsed time: " << elapsedTime << " seconds\n";

   if (elapsedTime > 0.0)
   {
      cout << "Average CPU frequency: " << instructioncount/elapsedTime << " Hz\n";
      cout << "Average timer frequency: "<< timercount/elapsedTime << " Hz\n";
   }
   else
      cout << "Insufficient runtime for statistics\n";


   return 0;
   }
   
   catch (const std::exception& e)
   {
    cerr<<"Emulator error:"<< e.what() << '\n';
    return 1;
   }
}
   

