//ldr.c
//---------------------------------------------------------
// Header File Inclusions
//---------------------------------------------------------
#include <math.h>       // Provides mathematical functions such as pow().
#include "types.h"      // Provides user-defined data types like u16, u32 and f32.
#include "adc_l.h"      // Provides ADC initialization and ADC reading function declarations.
#include "lcd_l.h"      // Provides LCD function declarations for displaying data.
//---------------------------------------------------------
// Global Variable Declarations
//---------------------------------------------------------
u16 dval,adc;           // Stores the digital ADC value.
f32 eAR;                // Stores the ADC output voltage.
f32 volt;               // Stores the LDR voltage.
f32 Rldr;               // Stores the calculated LDR resistance.
f32 lux;                // Stores the calculated light intensity in lux.
//---------------------------------------------------------
// Function: Read_LDR()
// Description:
// Reads the LDR sensor using ADC and calculates its
// voltage, resistance and light intensity.
// Parameters:
// adc  - Pointer to store the ADC digital value.
// volt - Pointer to store the LDR voltage.
// Rldr - Pointer to store the LDR resistance.
// lux  - Pointer to store the calculated light intensity.
//---------------------------------------------------------
void Read_LDR(u16 *adc,f32 *volt,f32 *Rldr,f32 *lux)
{
    static u32 flag=0;  // Retains its value between function calls.
                        // Used to initialize the ADC only once.
    if(flag==0)
    {
        Init_ADC();     // Initializes the ADC peripheral.
        flag=1;         // Prevents repeated ADC initialization.
    }
    Read_ADC(0,&dval,&eAR); // Reads ADC channel 0 and stores the
                            // digital value in dval and voltage in eAR.
    *adc=dval;          // Copies the ADC digital value to the output pointer.
    *volt=eAR;          // Copies the ADC voltage to the output pointer.

    // Calculates LDR resistance using the voltage divider formula.
    *Rldr=(10000.0f*(*volt))/(3.3f-(*volt));
    if(*Rldr>0)
    {
        // Calculates light intensity in lux using the LDR resistance.
        *lux=10.0f*pow((12000.0f/(*Rldr)),(1.0f/0.7f));
    }
    else
    {
        *lux=1;         // Assigns a default lux value if resistance is invalid.
    }
}


