#include "main.h"
#include "uop_msb.h"
#include "Matrix.h"
#include "trng_api.h"
#include "TrafficLights.h"
#include <chrono>
#include <cstdint>
using namespace uop_msb;
using namespace chrono;

LCD_16X2_DISPLAY gameLcd;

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

void brightnessTick()
{
    pwmPhase = (pwmPhase + 1) % pwmSteps;
    matrix.enable(pwmPhase < onSteps);
}

int Binary = 0b0000000010000000;
int BinaryStart = 0b0000000000000001;
int BinaryEnd = 0b1000000000000000;
int column;
int RandRow;
int RandCol;
int BinaryRand;

int GetRNG();

void MoveDot(microseconds now, microseconds& lastTime);

void CheckForWin()
{
    if (column == RandCol && Binary == BinaryRand)
    {
        gameLcd.cls();
        gameLcd.printf("You Win!");
        while (true) {}
    }
}

int main()
{

    GetRNG();

    tmr.start();

    gameLcd.cls();

    auto lastTime = tmr.elapsed_time();

    matrix.clear();
    matrix.enable(false);
    dimmer.attach(&brightnessTick, microseconds(100));
    matrix.enable(true);
    column = 4;

    while(1)
    {
        CheckForWin();

        auto now = tmr.elapsed_time();

        matrix.enable(false);
        matrix.write(column, Binary);//display dot at column and row
        matrix.enable(true);
        wait_us(1000);

        MoveDot(now, lastTime);
        CheckForWin();

        matrix.enable(false);
        matrix.write(RandCol, BinaryRand); //display random dot at random column and row
        matrix.enable(true);
        wait_us(1000);

        bool adjacent =
        (column == RandCol &&
        (BinaryRand == (Binary << 1) || BinaryRand == (Binary >> 1))) ||
        (Binary == BinaryRand &&
        (RandCol == column + 1 || RandCol == column - 1));

        if (adjacent)
        { 
            if ((rand() % 20 + 1) == 1)//change chance to win here
            {
                while((column != RandCol) || (Binary != BinaryRand))
                {
                    auto now = tmr.elapsed_time();
                    matrix.enable(false);
                    matrix.write(column, Binary);//display dot at column and row
                    matrix.enable(true);
                    wait_us(1000);  
                    MoveDot(now, lastTime);
                    CheckForWin();

                    matrix.enable(false);
                    matrix.write(RandCol, BinaryRand); //display random dot at random column and row
                    matrix.enable(true);
                    wait_us(1000);
                }
            }
            else
            {
                GetRNG();
            } 
        }
        
    }  
}

int GetRNG()
{
    trng_t rng;
    trng_init(&rng);

    uint32_t seed;
    size_t bytesRead = 0;

    if (trng_get_bytes(&rng, reinterpret_cast<uint8_t*>(&seed),
    sizeof(seed), &bytesRead) != 0 ||
    bytesRead != sizeof(seed)) 
    {
        return 1; // Stop if the hardware RNG fails
    }

    trng_free(&rng);
    srand(seed);    
    
    RandRow = rand() % 16;
    RandCol = rand() % 8;
    
    BinaryRand = 0000000000000001 << RandRow;
}

void MoveDot(microseconds now, microseconds& lastTime)
{
    if (ButtonA == 1 && now - lastTime >= milliseconds(150)) {Binary >>= 1; lastTime = now;} //move dot right
    else if (ButtonC == 1 && now - lastTime >= milliseconds(150)) {Binary <<= 1; lastTime = now;} //move dot left
    else if (ButtonB == 1 && now - lastTime >= milliseconds(150)) {column --; lastTime = now;} //move dot down
    else if (ButtonD == 1 && now - lastTime >= milliseconds(150)) {column ++; lastTime = now;} //move dot up

    if (Binary > BinaryEnd){Binary = BinaryStart;} //move dot to left side of matrix if it goes off the right side
    if (Binary < BinaryStart){Binary = BinaryEnd;} //move dot to right side of matrix if it goes off the left side
    if (column > 7){column = 0;} //move dot to bottom of matrix if it goes to the top
    if (column < 0){column = 7;} //move dot to top of matrix if it goes to the bottom
}