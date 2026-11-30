# Day 13: SPI with a 74HC595

I used a 74HC595 shift register to run a light back and forth across 8 LEDs using only three Arduino pins for data, clock and latch.

The plan calls for two chips and 16 LEDs, but I only have one chip and did a half size version after being sick.

## Results

I timed sending one byte, including switching the latch.

shiftOut(): 108 us

Hardware SPI: 16 us

Hardware SPI was almost 7 times faster. micros() on the Uno moves in steps of 4 us, so these are approximate.

## What I learned

The latch lets all the outputs update together once the whole byte has arrived.

Bit shifting was the confusing part for me. 1 << 3 equals 8, but what matters to the chip is the bit pattern 00001000. Changing the shift amount moves the lit LED along.

## Files

Day_13.ino
