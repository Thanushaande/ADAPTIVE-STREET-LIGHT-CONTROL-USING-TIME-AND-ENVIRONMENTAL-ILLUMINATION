//main.c
//---------------------------------------------------------
// Header File Inclusions
//---------------------------------------------------------
#include <LPC21xx.h>       // Provides LPC21xx microcontroller register definitions.
#include "lcd_l.h"         // Provides LCD function declarations.
#include "rtc_l.h"         // Provides RTC initialization and date/time functions.
#include "ldr_l.h"         // Provides LDR sensor function declaration.
#include "adc_l.h"         // Provides ADC initialization and reading functions.
#include "lcd_defines_l.h"// Provides LCD commands and pin definitions.
#include "types.h"         // Provides user-defined data types.
#include "kpm_l.h"         // Provides keypad function declarations.
#include "delay_l.h"       // Provides delay function declarations.
#include "int_l.h"         // Provides external interrupt initialization.
#include "defines_l.h"     // Provides project-specific macros.
//---------------------------------------------------------
// LED Pin Definition
//---------------------------------------------------------
#define LED 4              // Defines LED connection to P0.4.
//---------------------------------------------------------
// Global Variable Declarations
//---------------------------------------------------------
//u32 menu_flag;            // Earlier menu flag declaration (commented out).
u32 hour,min,sec;          // Stores RTC time information.
u32 date,month,year;       // Stores RTC date information.
u32 day;                   // Stores the day of the week.
u32 hr_start,hr_stop;      // Stores starting and stopping hours.
u32 min_start,min_stop;    // Stores starting and stopping minutes.
//---------------------------------------------------------
// Enumeration for Days of the Week
//---------------------------------------------------------
enum days
{
    SUN,                   // Sunday = 0
    MON,                   // Monday = 1
    TUE,                   // Tuesday = 2
    WED,                   // Wednesday = 3
    THU,                   // Thursday = 4
    FRI,                   // Friday = 5
    SAT                    // Saturday = 6
};
//---------------------------------------------------------
// Custom Character Patterns for LCD
//---------------------------------------------------------
const u8 CgramLUT1[8]={0x00,0x0E,0X1F,0X1F,0X1F,0X0E,0X00,0X00};
// Defines the first custom character pattern, used when the light is ON.
u8 CgramLUT2[8]={0x00,0x0E,0X11,0X11,0X11,0X0E,0X00,0X00};
// Defines the second custom character pattern, used when the light is OFF.
//---------------------------------------------------------
// Street Light ON/OFF Time Settings
//---------------------------------------------------------
u32 Hr_START=18;           // Sets the street light starting hour to 18:00 (6 PM).
u32 Hr_STOP=6;             // Sets the street light stopping hour to 06:00 (6 AM).
u32 MIN_START=0;           // Sets the starting minute to 00.
u32 MIN_STOP=0;            // Sets the stopping minute to 00.
//---------------------------------------------------------
// External Interrupt Menu Flag
//---------------------------------------------------------
volatile u32 menu_flag = 0;
// Set by the external interrupt when the menu button is pressed.
// volatile ensures the compiler checks the variable's value whenever it is accessed.
//---------------------------------------------------------
// External Global Variables from LDR Driver
//---------------------------------------------------------
extern u16 adc;            // Accesses the ADC digital value defined in ldr.c.
extern f32 volt,Rldr,lux;  // Accesses LDR voltage, resistance and light intensity.
//---------------------------------------------------------
// Main Function
//---------------------------------------------------------
int main()
{
    //-----------------------------------------------------
    // LED Initialization
    //-----------------------------------------------------
    IODIR0|=1<<LED;        // Configures P0.4 as an output pin.
    IOCLR0=1<<LED;         // Initially switches OFF the LED.
    //-----------------------------------------------------
    // Peripheral Initialization
    //-----------------------------------------------------
    RTC_Init();            // Initializes the Real-Time Clock.
    InitLCD();             // Initializes the LCD.
    InitKPM();             // Initializes the 4x4 keypad.
    InitEINT0();           // Initializes External Interrupt 0.
    //-----------------------------------------------------
    // RTC Initial Date and Time Settings
    //-----------------------------------------------------
    SetRTCTimeInfo(20,44,0);   // Sets RTC time to 20:44:00 (8:44 PM).
    SetRTCDateInfo(21,4,2026); // Sets RTC date to 21/04/2026.
    SetRTCDay(TUE);            // Sets the day of the week to Tuesday.
    //-----------------------------------------------------
    // Infinite Loop
    //-----------------------------------------------------
    while(1)
    {
        CmdLCD(DSP_ON_CUR_OFF); // Turns ON the LCD display and turns OFF the cursor.
        //-------------------------------------------------
        // Read and Display RTC Time
        //-------------------------------------------------
        GetRTCTimeInfo(&hour,&min,&sec); // Reads current hour, minute and second.
        DisplayRTCTime(hour,min,sec);     // Displays time on the LCD.
        //-------------------------------------------------
        // Read and Display RTC Date
        //-------------------------------------------------
        GetRTCDateInfo(&date,&month,&year); // Reads date, month and year.
        DisplayRTCDate(date,month,year);    // Displays date on the LCD.
        //-------------------------------------------------
        // Read and Display Day
        //-------------------------------------------------
        GetRTCDay(&day);           // Reads the current day of the week.
        DisplayRTCDay(day);        // Displays the day on the LCD.
        //-------------------------------------------------
        // Read LDR Sensor
        //-------------------------------------------------
        Read_LDR(&adc,&volt,&Rldr,&lux);
        // Reads the LDR through ADC and obtains its digital value,
        // voltage, resistance and light intensity.
        //-------------------------------------------------
        // Automatic Street Light Control
        //-------------------------------------------------
        if(Iswithintime()==1)      // Checks whether the current time is within the configured schedule.
        {
            if(lux<300)            // Checks whether the calculated light intensity is below 300 lux.
            {
                BuildCGRAM((u8*)CgramLUT1,8); // Loads the first custom character into LCD CGRAM.
                CmdLCD(GOTO_LINE2_POS0+12);   // Moves LCD cursor to line 2, position 12.
                CharLCD(0);                   // Displays custom character 0.
                CmdLCD(GOTO_LINE2_POS0+13);   // Moves cursor to line 2, position 13.
                StrLCD("ON ");                // Displays ON status.
                IOSET0=1<<LED;                // Switches ON the LED connected to P0.4.
            }
            else
            {
                BuildCGRAM((u8*)CgramLUT2,8); // Loads the second custom character into LCD CGRAM.
                CmdLCD(GOTO_LINE2_POS0+12);   // Moves LCD cursor to line 2, position 12.
                CharLCD(0);                   // Displays custom character 0.
                CmdLCD(GOTO_LINE2_POS0+13);   // Moves cursor to line 2, position 13.
                StrLCD("OFF");                // Displays OFF status.
                IOCLR0=1<<LED;                // Switches OFF the LED connected to P0.4.
            }
        }
        else
        {
            IOCLR0=1<<LED;                    // Switches OFF the LED outside the schedule.
            CmdLCD(GOTO_LINE2_POS0+13);       // Moves cursor to line 2, position 13.
            StrLCD("OFF");                    // Displays OFF status on the LCD.
        }
        //-------------------------------------------------
        // External Interrupt Menu Handling
        //-------------------------------------------------
        if(menu_flag==1)                     // Checks whether the menu button was pressed.
        {
            CmdLCD(CLEAR_LCD);                // Clears the LCD before opening the menu.
            EditMenu();                       // Calls the menu function to edit settings.
            CmdLCD(CLEAR_LCD);                // Clears the LCD after exiting the menu.
            menu_flag=0;                      // Resets the menu flag.
        }
    }
}

