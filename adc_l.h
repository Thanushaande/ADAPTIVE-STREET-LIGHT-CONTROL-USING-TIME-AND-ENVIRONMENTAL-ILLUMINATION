//adc.h
//---------------------------------------------------------
// Header File Inclusion
//---------------------------------------------------------
#include "types.h"       // Provides user-defined data types such as u8, u16 and f32.
//---------------------------------------------------------
// ADC Function Declarations
//---------------------------------------------------------
void Init_ADC(void);
// Initializes the ADC peripheral.
// Configures ADC pins and powers ON the ADC.
//---------------------------------------------------------
void Read_ADC(u8 chNo,u16 *dVal,f32 *eAR);
// Reads analog input from the selected ADC channel.
// Parameters:
// chNo - ADC channel number (AIN0 to AIN3).
// dVal - Pointer to store the 10-bit digital ADC value.
// eAR  - Pointer to store the calculated analog voltage.
// Return Type:
// void - Does not return a value directly.
// Results are provided through pointer arguments.
