//adc_defines.h
//---------------------------------------------------------
// Clock Frequency Definitions
//---------------------------------------------------------
#define FOSC 12000000
// Frequency of the external oscillator = 12 MHz.
#define CCLK (FOSC*5)
// CPU clock frequency = FOSC multiplied by PLL factor 5.
// CCLK = 12 MHz * 5 = 60 MHz.
#define PCLK (CCLK/4)
// Peripheral clock frequency.
// PCLK = 60 MHz / 4 = 15 MHz.
#define ADC_CLK 3000000
// Required ADC clock frequency = 3 MHz.
//---------------------------------------------------------
// ADCR (ADC Control Register) Definitions
//---------------------------------------------------------
#define CLKDIV_BITS        8
// Starting bit position of the clock divider field.
// CLKDIV occupies bits 8 to 15 of ADCR.
#define PDN_BIT            21
// Power-down control bit.
// Setting bit 21 powers up the ADC.
#define ADC_CONV_START_BIT 24
// Conversion start control bit.
// Used to start ADC conversion.
#define CLKDIV_VAL ((PCLK/ADC_CLK)-1)
// Calculates the ADC clock divider value.
// (15 MHz / 3 MHz) - 1 = 4.
//---------------------------------------------------------
// ADDR (ADC Data Register) Definitions
//---------------------------------------------------------
#define DIGITAL_DATA_BITS  6
// Starting bit position of the 10-bit ADC result.
// ADC result occupies bits 6 to 15.
#define DONE_BIT           31
// Conversion status bit.
// Bit 31 becomes 1 when ADC conversion is completed.
//---------------------------------------------------------
// ADC Pin Function Definitions
//---------------------------------------------------------
#define AIN0_FUNC 0x00400000
// Selects AIN0 function on pin P0.27.
#define AIN1_FUNC 0x01000000
// Selects AIN1 function on pin P0.28.
#define AIN2_FUNC 0x04000000
// Selects AIN2 function on pin P0.29.
#define AIN3_FUNC 0x10000000
// Selects AIN3 function on pin P0.30.

