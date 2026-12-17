#include "main.h"
#include "uop_msb.h"
#include "Matrix.h"
#include "trng_api.h"
#include <chrono>
#include <cstdint>
using namespace uop_msb;
using namespace chrono;

DigitalIn ButtonA(PG_0);
DigitalIn ButtonB(PG_1);
DigitalIn ButtonC(PG_2, PullDown);
DigitalIn ButtonD(PG_3, PullDown);

// Explicitly reference the support-board's pre-created matrix object
extern Matrix matrix;
int Binary = 0b0000000010000000;
int BinaryStart = 0b0000000000000001;
int BinaryEnd = 0b1000000000000000;
int column;
int RandRow;
int RandCol;
int BinaryRand;

int main()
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

    matrix.clear();
    matrix.enable(true);
    column = 4;
    
    RandRow = rand() % 16;
    RandCol = rand() % 8;
    
    BinaryRand = 1u << RandRow;

    while(1)
    {
        matrix.enable(false);
        matrix.write(column, Binary);//display dot at column and row
        matrix.enable(true);
        wait_us(1000);

        if (ButtonA == 1) {Binary >>= 1; wait_us(200000);} //move dot right
        else if (ButtonC == 1) {Binary <<= 1; wait_us(200000);} //move dot left
        else if (ButtonB == 1) {column --; wait_us(200000);} //move dot down
        else if (ButtonD == 1) {column ++; wait_us(200000);} //move dot up
        if (Binary > BinaryEnd){Binary = BinaryStart;} //move dot to left side of matrix if it goes off the right side
        if (Binary < BinaryStart){Binary = BinaryEnd;} //move dot to right side of matrix if it goes off the left side
        
        matrix.enable(false);
        matrix.write(RandCol, BinaryRand); //display random dot at random column and row
        matrix.enable(true);
        wait_us(1000);
    }
}