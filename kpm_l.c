//---------------------------------------------------------
// Header File Inclusions
//---------------------------------------------------------
// LPC21xx.h       = Provides LPC21xx microcontroller register definitions
// types.h         = Defines user-defined data types such as u8 and u32
// defines_l.h     = Contains common bit and port manipulation macros
// kpm_defines.h   = Contains keypad row and column pin definitions
// lcd_l.h         = Provides LCD interface function declarations
// lcd_defines_l.h = Contains LCD commands and cursor position definitions
// delay_l.h       = Provides delay function declarations
#include <LPC21xx.h>
#include "types.h"
#include "defines_l.h"
#include "kpm_defines.h"
#include "lcd_l.h"
#include "lcd_defines_l.h"
#include "delay_l.h"
//---------------------------------------------------------
// Keypad Lookup Table
// Stores the character corresponding to each row and column
// position of the 4x4 matrix keypad.
//---------------------------------------------------------
u8 kpmLUT[][4]={
    {'7','8','9','/'},
    {'4','5','6','*'},
    {'1','2','3','-'},
    {'C','0','=','+'}
};
//---------------------------------------------------------
// Function: InitKPM
// Configures the four keypad row pins as output pins.
//---------------------------------------------------------
void InitKPM(void)
{
    // Configure four row pins as output using IODIR1.
    // 0xF = 1111 in binary, configuring all four pins as outputs.
    WRITENIBBLE(IODIR1,ROW0,0XF);
}
//---------------------------------------------------------
// Function: Colscan
// Checks whether any keypad column is active.
// Returns 0 when a key is pressed; otherwise returns 1.
//---------------------------------------------------------
u8 Colscan(void)
{
    u8 t;
    // Read the four column pins using IOPIN1.
    // If the value is less than 15 (1111),
    // at least one column pin is LOW, indicating a key press.
    t=(READNIBBLE(IOPIN1,COL0)<15)?0:1;
    return t;
}
//---------------------------------------------------------
// Function: RowCheck
// Identifies the row in which the key is pressed.
// Activates each row one by one and checks the column status.
// Returns the detected row number.
//---------------------------------------------------------
u8 RowCheck(void)
{
    u8 r;
    // Scan all four keypad rows one by one.
    for(r=0;r<4;r++)
    {
        // Make the selected row LOW and other rows HIGH.
        WRITENIBBLE(IOPIN1,ROW0,~(1<<r));
        // Check whether any column becomes LOW.
        // If LOW is detected, the pressed key belongs to this row.
        if(!Colscan())
            break;
    }
    // Make all four row pins LOW after scanning.
    WRITENIBBLE(IOPIN1,ROW0,0);
    // Return the detected row number.
    return r;
}
//---------------------------------------------------------
// Function: ColCheck
// Identifies the active column by checking each column pin.
// Returns the detected column number.
//---------------------------------------------------------
u8 ColCheck(void)
{
    u8 c;
    // Scan all four column pins one by one.
    for(c=0;c<4;c++)
    {
        // Check whether the current column pin is LOW.
        // LOW indicates the pressed key's column.
        if(READBIT(IOPIN1,COL0+c)==0)
            break;
    }
    // Return the detected column number.
    return c;
}
//---------------------------------------------------------
// Function: keyscan
// Scans the keypad and identifies the pressed key.
// Uses RowCheck() and ColCheck() to identify its position.
// Returns the corresponding character from the lookup table.
//---------------------------------------------------------
u8 keyscan(void)
{
    u8 r,c,keyV;
    // Wait until a key is pressed.
    while(Colscan());
    // Identify the pressed key's row number.
    r=RowCheck();
    // Identify the pressed key's column number.
    c=ColCheck();
    // Get the corresponding character from the lookup table.
    keyV=kpmLUT[r][c];
    // Return the pressed key character.
    return keyV;
}
//---------------------------------------------------------
// Function: ReadTime
// Reads a maximum of two numeric digits from the keypad.
// Supports the following operations:
// 'C' = Clears the entered number.
// '*' = Deletes the last entered digit.
// '=' = Accepts the entered number.
// num     = Pointer to store the entered number.
// lastKey = Pointer to store the recently pressed key.
//---------------------------------------------------------
void ReadTime(u32 *num,u8 *lastKey)
{
    u32 cnt=0;       // Stores the number of digits entered.
    u32 num2=0;      // Temporarily stores the entered number.
    while(1)
    {
        // Scan the keypad and store the pressed key.
        *lastKey=keyscan();
        // Accept numeric keys from 0 to 9.
        // Maximum two digits are allowed.
        if(((*lastKey>='0' && *lastKey<='9'))&&(cnt<2))
        {
            // Convert ASCII digit into integer.
            // Multiply the previous number by 10 and add the new digit.
            num2=(num2*10)+(*lastKey-'0');
            // Position the LCD cursor and display the entered digit.
            CmdLCD(GOTO_LINE1_POS0+cnt++ +14);
            CharLCD(*lastKey);
            // Store the entered number through the pointer.
            *num=num2;
            // Wait until the pressed key is released.
            while(Colscan()==0);
        }
        else
        {
            // 'C' key clears the entered number.
            if(*lastKey=='C')
            {
                // Clear the LCD display.
                CmdLCD(CLEAR_LCD);
                // Reset the digit counter and stored number.
                cnt=0;
                *num=0;
                num2=0;
            }
            // '*' key deletes the last entered digit.
            else if(*lastKey=='*' && cnt>0)
            {
                // Remove the last decimal digit by dividing by 10.
                num2=num2/10;
                // Decrease the digit counter.
                --cnt;
                // Move the LCD cursor to the previous digit position.
                CmdLCD(GOTO_LINE2_POS0+cnt+14);
                // Clear the previous digit from the LCD.
                CharLCD(' ');
                // Update the number after deleting the digit.
                *num=num2;
            }
            // '=' key accepts the entered number and exits the loop.
            else if(*lastKey=='=')
            {
                break;
            }
            // Wait until the pressed key is released.
            while(Colscan()!=0);
        }
    }
}
//---------------------------------------------------------
// Function: ReadYear
// Reads a maximum of four numeric digits from the keypad.
// Supports the following operations:
// 'C' = Clears the entered year.
// '*' = Deletes the last entered digit.
// '=' = Accepts the entered year.
// num     = Pointer to store the entered year.
// lastKey = Pointer to store the recently pressed key.
//---------------------------------------------------------
void ReadYear(u32 *num,u8 *lastKey)
{
    u32 cnt=0;       // Stores the number of digits entered.
    u32 num2=0;      // Temporarily stores the entered year.
    while(1)
    {
        // Scan the keypad and store the pressed key.
        *lastKey=keyscan();
        // Accept numeric keys from 0 to 9.
        // Maximum four digits are allowed for the year.
        if(((*lastKey>='0' && *lastKey<='9'))&&(cnt<4))
        {
            // Convert ASCII digit into integer and build the year.
            num2=(num2*10)+(*lastKey-'0');
            // Position the LCD cursor and display the entered digit.
            CmdLCD(GOTO_LINE1_POS0+cnt++ +10);
            CharLCD(*lastKey);
            // Store the entered year through the pointer.
            *num=num2;
            // Wait until the pressed key is released.
            while(Colscan()==0);
        }
        else
        {
            // 'C' key clears the entered year.
            if(*lastKey=='C')
            {
                // Clear the LCD display.
                CmdLCD(CLEAR_LCD);
                // Reset the digit counter and stored year.
                cnt=0;
                *num=0;
                num2=0;
            }
            // '*' key deletes the last entered digit.
            else if(*lastKey=='*' && cnt>0)
            {
                // Remove the last decimal digit.
                num2=num2/10;
                // Decrease the digit counter.
                --cnt;
                // Move the LCD cursor to the previous digit position.
                CmdLCD(GOTO_LINE2_POS0+cnt+10);
                // Clear the previous digit from the LCD.
                CharLCD(' ');
                // Update the year after deleting the digit.
                *num=num2;
            }
            // '=' key accepts the entered year and exits the loop.
            else if(*lastKey=='=')
            {
                break;
            }
            // Wait until the pressed key is released.
            while(Colscan()==0);
        }
    }
}


