//delay.c
//---------------------------------------------------------
// Header Files
//---------------------------------------------------------
#include "delay_l.h"  // Contains delay function declarations.
#include "types.h"    // Contains user-defined data types like u32.
//---------------------------------------------------------
// Delay in Microseconds
//---------------------------------------------------------
void delay_us(u32 dlyus)
{
    // Multiply the requested delay by 12.
    // Executes the loop for the calculated number of iterations.
    // Each iteration consumes processor clock cycles.
    for(dlyus *= 12;dlyus>0;dlyus--);
}
//---------------------------------------------------------
// Delay in Milliseconds
//---------------------------------------------------------
void delay_ms(u32 dlyms)
{
    // Multiply the requested delay by 12000.
    // Executes the loop for the calculated number of iterations.
    // Used to generate a delay in milliseconds.
    for(dlyms *= 12000;dlyms>0;dlyms--);
}
//---------------------------------------------------------
// Delay in Seconds
//---------------------------------------------------------
void delay_s(u32 dlys)
{
    // Multiply the requested delay by 12000000.
    // Executes the loop for the calculated number of iterations.
    // Used to generate a delay in seconds.
    for(dlys *= 12000000;dlys>0;dlys--);
}
