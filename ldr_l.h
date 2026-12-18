//ldr.h
//---------------------------------------------------------
// Header File Inclusion
//---------------------------------------------------------
#include "types_l.h"     // Provides user-defined data types such as u16, u32 and f32.
//---------------------------------------------------------
// Function Declaration
//---------------------------------------------------------
// Read_LDR()
// Description:
// Reads the LDR sensor using ADC and calculates its
// voltage, resistance and light intensity.
// Parameters:
// u16 * - Pointer to store the ADC digital value.
// f32 * - Pointer to store the LDR voltage.
// f32 * - Pointer to store the LDR resistance.
// f32 * - Pointer to store the light intensity in lux.
// Return Type:
// u32 - Declared return type of the function.
u32 Read_LDR(u16 *,f32 *,f32 *,f32 *);

