//adc.c
//---------------------------------------------------------
// Header File Inclusions
//---------------------------------------------------------
#include "types.h"          // Provides user-defined data types such as u8, u16, u32 and f32.
#include <LPC21xx.h>        // Provides LPC21xx microcontroller register definitions.
#include "adc_defines.h"    // Provides ADC bit positions, channel functions and clock settings.
#include "delay_l.h"        // Provides delay function declarations.
//---------------------------------------------------------
// Function: Init_ADC()
// Description:
// Initializes the ADC peripheral and configures ADC pins.
//---------------------------------------------------------
void Init_ADC(void)
{
    PINSEL1&=~(0XFF<<((27-16)*2));
    // Clears the pin function selection bits for P0.27 to P0.30.
    // These pins can be configured as ADC input pins.
    PINSEL1|=AIN0_FUNC|AIN1_FUNC|AIN2_FUNC|AIN3_FUNC;
    // Configures P0.27, P0.28, P0.29 and P0.30
    // for their respective ADC input functions (AIN0 to AIN3).
    ADCR|=(1<<PDN_BIT)|(CLKDIV_VAL<<CLKDIV_BITS);
    // Sets the PDN bit to power ON the ADC.
    // Configures the ADC clock divider using CLKDIV_VAL.
}
//---------------------------------------------------------
// Function: Read_ADC()
// Description:
// Reads analog voltage from the selected ADC channel
// and converts it into a digital value.
// Parameters:
// chNo - ADC channel number.
// dVal - Pointer to store the 10-bit digital ADC value.
// eAR  - Pointer to store the calculated analog voltage.
//---------------------------------------------------------
void Read_ADC(u8 chNo,u16 *dVal,f32 *eAR)
{
    ADCR&=0XFFFFFF00;
    // Clears the lower 8 bits of ADCR.
    // Clears channel selection and conversion control bits.
    ADCR|=(1<<ADC_CONV_START_BIT)|(1<<chNo);
    // Selects the ADC channel using chNo.
    // Sets the START bit to begin ADC conversion.
    delay_us(3);
    // Provides a short delay after starting ADC conversion.
    while(((ADDR>>DONE_BIT)&1)==0);
    // Waits until the DONE bit becomes 1.
    // Indicates that ADC conversion is complete.
    ADCR&=~(1<<ADC_CONV_START_BIT);
    // Clears the START bit after conversion.
    *dVal=((ADDR>>DIGITAL_DATA_BITS)&1023);
    // Extracts the 10-bit ADC digital result from ADDR.
    // The mask 1023 (0x3FF) selects 10 bits.
    *eAR=*dVal*(3.3/1023);
    // Converts the digital ADC value into analog voltage.
    // Reference voltage = 3.3 V.
    // ADC resolution = 10 bits (0 to 1023).
}


