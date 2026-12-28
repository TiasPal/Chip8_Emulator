#include "display.h"
#include "raylib.h"
#include <cmath>
#include <vector>
#include <stdexcept>

struct Display::AudioData
{
    Sound beep{};
    bool deviceReady = false;
    bool soundReady = false;
};

Display::Display(int width, int height, int scale, const char* title)
    : screenW(width), screenH(height), pixelScale(scale), audio(new AudioData())
{
    InitWindow(screenW * pixelScale, screenH * pixelScale, title);
    if (!IsWindowReady())
    {
        delete audio;
        throw std::runtime_error("Failed to initialize window");
    }
    SetTargetFPS(60);

    InitAudioDevice();
    
    audio->deviceReady = IsAudioDeviceReady();
    if (!audio->deviceReady)
    {
        return;
    }

    const int sampleRate = 44100;
    const int sampleCount = sampleRate*5;
    const float frequency = 440.0f;
    std::vector<int16_t> samples(sampleCount);

    for (int i = 0; i < sampleCount; i++)
    {
        float t = static_cast<float>(i) / sampleRate;
        samples[i] = (std::sin(2.0f * PI * frequency * t) >= 0.0f) ? 8000 : -8000;
    }

    Wave wave = {};
    wave.frameCount = sampleCount;
    wave.sampleRate = sampleRate;
    wave.sampleSize = 16;
    wave.channels = 1;
    wave.data = samples.data();

    audio->beep = LoadSoundFromWave(wave);
    audio->soundReady = IsSoundValid(audio->beep);
}

Display::~Display()
{
    if (audio->soundReady)
    {
        UnloadSound(audio->beep);
    }

    if (audio->deviceReady)
    {
        CloseAudioDevice();
    }

    delete audio;

    if (IsWindowReady())
    {
        CloseWindow();
    }
}

bool Display::shouldClose() const
{
    return WindowShouldClose();
}

void Display::render(const uint8_t* buffer)
{
    if (buffer == nullptr)
        return;

    BeginDrawing();
    ClearBackground(BLACK);

    for (int y = 0; y < screenH; y++)
    {
        for (int x = 0; x < screenW; x++)
        {
            if (buffer[y * screenW + x])
            {
                DrawRectangle(
                    x * pixelScale,
                    y * pixelScale,
                    pixelScale,
                    pixelScale,
                    RAYWHITE
                );
            }
        }
    }

    EndDrawing();
}

void Display::updateSound(bool active)
{
    if (!audio->soundReady)
        return;

    if (active)
    {
        if (!IsSoundPlaying(audio->beep))
        {
            PlaySound(audio->beep);
        }
    }
    else
    {
        if (IsSoundPlaying(audio->beep))
        {
            StopSound(audio->beep);
        }
    }
}
void Display::updateInput(bool keys[16])
{
    if (!IsWindowFocused())
    {
       for (int i = 0; i < 16; i++)
       {
        keys[i] = false;
       }
       return;
    }

    keys[0x1] = IsKeyDown(KEY_ONE);
    keys[0x2] = IsKeyDown(KEY_TWO);
    keys[0x3] = IsKeyDown(KEY_THREE);
    keys[0xC] = IsKeyDown(KEY_FOUR);

    keys[0x4] = IsKeyDown(KEY_Q);
    keys[0x5] = IsKeyDown(KEY_W);
    keys[0x6] = IsKeyDown(KEY_E);
    keys[0xD] = IsKeyDown(KEY_R);

    keys[0x7] = IsKeyDown(KEY_A);
    keys[0x8] = IsKeyDown(KEY_S);
    keys[0x9] = IsKeyDown(KEY_D);
    keys[0xE] = IsKeyDown(KEY_F);

    keys[0xA] = IsKeyDown(KEY_Z);
    keys[0x0] = IsKeyDown(KEY_X);
    keys[0xB] = IsKeyDown(KEY_C);
    keys[0xF] = IsKeyDown(KEY_V);
}
