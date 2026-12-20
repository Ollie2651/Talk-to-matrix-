#include "main.h"
#include "uop_msb.h"
#include "Matrix.h"
#include "trng_api.h"
#include "TrafficLights.h"
#include <chrono>
#include <cstdint>
using namespace uop_msb;
using namespace chrono;

DigitalIn ButtonA(PG_0);
DigitalIn ButtonB(PG_1);
DigitalIn ButtonC(PG_2, PullDown);
DigitalIn ButtonD(PG_3, PullDown);

Timer tmr;

// Explicitly reference the support-board's pre-created matrix object
extern Matrix matrix;

Ticker dimmer;

constexpr uint8_t pwmSteps = 10;
constexpr uint8_t onSteps = 1; // About 10% brightness
uint8_t pwmPhase = 0;

void MoveUp(unsigned short *frame, int &topRow);

void brightnessTick()
{
    pwmPhase = (pwmPhase + 1) % pwmSteps;
    matrix.enable(pwmPhase < onSteps);
}

int main()
{
    matrix.enable(true);
    matrix.clear();

    dimmer.attach(&brightnessTick, microseconds(100));

    uint16_t frame[8] = {};

    int topRow = 2;  // shape starts on rows 2, 3, 4

    while(true){
    for (int row = 2; row < 5; row++) 
    {
        frame[row] = (1u << 8);
    }

    for (int row = 0; row < 8; ++row) {
        matrix.write(row, frame[row]);
        wait_us(1000);
    }

    if(ButtonB == 1)
    {
        MoveUp(frame, topRow);
    }
    }
}

void MoveUp(unsigned short *frame, int &topRow)
{
    while (true) {
        for (int row = 0; row < 8; row++) {
            frame[row] = 0;
        }

        // Draw three pixels in column 8.
        for (int offset = 0; offset < 3; offset++) {
            int row = (topRow + offset) % 8;
            frame[row] = (1u << 8);
        }

        // Refresh the whole display before moving.
        for (int refresh = 0; refresh < 30; refresh++) {
            for (int row = 0; row < 8; ++row) {
                matrix.write(row, frame[row]);
                wait_us(1000);
            }
        }

        topRow = (topRow + 7) % 8; // move up; wrap around at the top
    }
}