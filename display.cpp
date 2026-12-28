#include "display.h"
#include "raylib.h"
#include <cmath>
#include <vector>

struct Display::AudioData
{
    Sound beep;
};

Display::Display(int width, int height, int scale, const char* title)
    : screenW(width), screenH(height), pixelScale(scale), audio(new AudioData())
{
    InitWindow(screenW * pixelScale, screenH * pixelScale, title);
    SetTargetFPS(60);

    InitAudioDevice();

    const int sampleRate = 44100;
    const int sampleCount = sampleRate;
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
}

Display::~Display()
{
    UnloadSound(audio->beep);
    CloseAudioDevice();
    delete audio;

    CloseWindow();
}

bool Display::shouldClose() const
{
    return WindowShouldClose();
}

void Display::render(const uint8_t* buffer)
{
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
