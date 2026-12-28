#pragma once
#include <cstdint>

class Display
{
public:
    Display(int width, int height, int scale, const char* title);
    ~Display();
    Display(const Display&) = delete;
    Display& operator=(const Display&) = delete;

    void updateInput(bool keys[16]);
    bool shouldClose() const;
    void render(const uint8_t* buffer);
    void updateSound(bool active);

private:
    int screenW;
    int screenH;
    int pixelScale;

    struct AudioData;
    AudioData* audio;
};
