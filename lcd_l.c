//---------------------------------------------------------
// Header File Inclusions
//---------------------------------------------------------
// types.h         = Defines user-defined data types such as u8, u32, s32 and f32
// LPC21xx.h       = Provides LPC21xx microcontroller register definitions
// defines_l.h     = Contains common bit and port manipulation macros
// lcd_defines_l.h = Contains LCD pin definitions and LCD command definitions
// delay_l.h       = Provides delay function declarations
// lcd_l.h         = Provides LCD function declarations
#include "types.h"
#include <LPC21xx.h>
#include "defines_l.h"
#include "lcd_defines_l.h"
#include "delay_l.h"
#include "lcd_l.h"
//---------------------------------------------------------
// Function: WriteLCD
// Sends 8-bit data or command to the LCD.
// dat = 8-bit data or command to be transmitted.
//---------------------------------------------------------
void WriteLCD(u8 dat)
{
    // Clear the previous 8-bit data from LCD data pins P0.8 to P0.15.
    IOCLR0 = (0xFF << LCD_DATA);
    // Place the 8-bit data on the LCD data pins.
    IOSET0 = ((u32)dat << LCD_DATA);
    // Make RW pin LOW to select write operation.
    IOCLR0 = 1 << LCD_RW;
    // Make Enable pin HIGH to enable LCD.
    IOSET0 = 1 << LCD_EN;
    // Provide a small delay for LCD data setup.
    delay_us(1);
    // Make Enable pin LOW to latch the data into LCD.
    IOCLR0 = 1 << LCD_EN;
    // Wait until the LCD completes the operation.
    delay_ms(2);
}
//---------------------------------------------------------
// Function: CmdLCD
// Sends a command instruction to the LCD.
// cmd = LCD command to be executed.
//---------------------------------------------------------
void CmdLCD(u8 cmd)
{
    // Make RS pin LOW to select command register.
    IOCLR0 = 1 << LCD_RS;
    // Send the command to the LCD.
    WriteLCD(cmd);
}
//---------------------------------------------------------
// Function: CharLCD
// Displays a single character on the LCD.
// asciival = ASCII value of the character to be displayed.
//---------------------------------------------------------
void CharLCD(u8 asciival)
{
    // Make RS pin HIGH to select data register.
    IOSET0 = 1 << LCD_RS;
    // Send the character data to the LCD.
    WriteLCD(asciival);
}
//---------------------------------------------------------
// Function: InitLCD
// Initializes the 16x2 LCD in 8-bit mode.
// Configures LCD data, RS, RW and EN pins as output pins.
//---------------------------------------------------------
void InitLCD(void)
{
    // Configure LCD data pins P0.8-P0.15,
    // RS, RW and EN pins as output pins.
    IODIR0 |= ((0XFF << LCD_DATA) | (1 << LCD_RS) | (1 << LCD_RW) | (1 << LCD_EN));
    // Wait for LCD power supply stabilization.
    delay_ms(15);
    // Send initialization command 0x30.
    CmdLCD(0x30);
    delay_ms(4);
    // Provide the required initialization delay.
    delay_us(100);
    // Send 0x30 command for the second time.
    CmdLCD(0x30);
    delay_us(100);
    // Send 0x30 command for the third time.
    CmdLCD(0x30);
    // Configure LCD for 8-bit mode and two display lines.
    CmdLCD(MODE_8BIT_2LINE);
    // Turn ON display and enable blinking cursor.
    CmdLCD(DSP_ON_CUR_BLINK);
    // Clear all characters from the LCD.
    CmdLCD(CLEAR_LCD);
    // Set cursor movement direction from left to right.
    CmdLCD(SHIFT_CUR_RIGHT);
}
//---------------------------------------------------------
// Function: StrLCD
// Displays a string of characters on the LCD.
// s = Pointer to the string to be displayed.
//---------------------------------------------------------
void StrLCD(s8 *s)
{
    // Continue until the null character '\0' is encountered.
    while(*s)
        // Display the current character and move to next character.
        CharLCD(*s++);
}
//---------------------------------------------------------
// Function: u32LCD
// Displays an unsigned 32-bit integer on the LCD.
// n = Unsigned integer value to be displayed.
//---------------------------------------------------------
void u32LCD(u32 n)
{
    u8 a[10];       // Array to store individual digits.
    s32 i=0;        // Index variable for the digit array.
    // Check whether the number is zero.
    if(n==0)
    {
        // Directly display zero on the LCD.
        CharLCD('0');
    }
    else
    {
        // Extract digits one by one from the number.
        while(n>0)
        {
            // Convert the last digit into its ASCII value.
            a[i]=(n%10)+48;
            // Remove the last digit from the number.
            n/=10;
            // Move to the next array position.
            i++;
        }
        // Display digits in reverse array order
        // to obtain the correct number.
        for(--i;i>=0;i--)
        {
            CharLCD(a[i]);
        }
    }
}
//---------------------------------------------------------
// Function: s32LCD
// Displays a signed 32-bit integer on the LCD.
// sn = Signed integer value to be displayed.
//---------------------------------------------------------
void s32LCD(s32 sn)
{
    // Check whether the number is negative.
    if(sn<0)
    {
        // Display the minus sign.
        CharLCD('-');
        // Convert the negative number into positive.
        sn=-sn;
    }
    // Display the integer part using u32LCD().
    u32LCD(sn);
}
//---------------------------------------------------------
// Function: F32LCD
// Displays a floating-point number on the LCD.
// fN  = Floating-point value to be displayed.
// nDP = Number of digits to display after decimal point.
//---------------------------------------------------------
void F32LCD(f32 fN,u8 nDP)
{
    u32 n,i;
    // Check whether the floating-point number is negative.
    if(fN<0.0)
    {
        // Display the minus sign.
        CharLCD('-');
        // Convert the number into positive.
        fN=-fN;
    }
    // Extract the integer part of the floating-point number.
    n=fN;
    // Display the integer part on the LCD.
    u32LCD(n);
    // Display the decimal point.
    CharLCD('.');
    // Display the required number of decimal places.
    for(i=0;i<nDP;i++)
    {
        // Remove the integer part and multiply by 10
        // to extract the next decimal digit.
        fN=(fN-n)*10;
        // Extract the next decimal digit.
        n=fN;
        // Convert the digit into ASCII and display it.
        CharLCD(n+48);
    }
}
//---------------------------------------------------------
// Function: BuildCGRAM
// Creates custom characters in LCD CGRAM.
// p      = Pointer to the custom character pattern data.
// nBytes = Number of bytes to be written into CGRAM.
//---------------------------------------------------------
void BuildCGRAM(const u8 *p,u8 nBytes)
{
    u32 i;
    // Set LCD address to the beginning of CGRAM.
    CmdLCD(GOTO_CGRAM_START);
    // Make RS HIGH to select data register.
    IOSET0 = 1 << LCD_RS;
    // Make RW LOW to select write operation.
    IOCLR0 = 1 << LCD_RW;
    // Write custom character pattern bytes into CGRAM.
    for(i=0; i<nBytes; i++)
    {
        // Send each pattern byte to the LCD.
        WriteLCD(p[i]);
    }
    // Return LCD cursor to the first position of line 1.
    CmdLCD(GOTO_LINE1_POS0);
}

