#include "main.h"
#include "uop_msb.h"
#include "Matrix.h"
#include <chrono>
#include <cstdint>
using namespace uop_msb;
using namespace chrono;

DigitalIn ButtonA(PG_0);
DigitalIn ButtonC(PG_2, PullDown);
DigitalIn ButtonB(PG_1);

// Explicitly reference the support-board's pre-created matrix object
extern Matrix matrix;
int i = 0;

void MakeLine()
{
    for (int j = 0; j < 8; j++){matrix.dot(j, i);}
}

int main()
{
    matrix.clear();
    matrix.enable(true);
    
    while (1){  

        MakeLine();
        matrix.clear();

        if (ButtonA == 1) {i--; wait_us(200000);}
        else if (ButtonC == 1) {i++; wait_us(200000);}
        if (i > 15){i = 0;}
        if (i < 0){i = 15;}

    }
}

