//rtc.c
//---------------------------------------------------------
// Header File Inclusions
//---------------------------------------------------------
#include <LPC21xx.h>       // Provides LPC21xx microcontroller register definitions.
#include "rtc_l.h"         // Provides RTC function declarations.
#include "lcd_l.h"         // Provides LCD function declarations.
#include "lcd_defines_l.h" // Provides LCD commands and cursor position definitions.
#include "delay_l.h"       // Provides delay function declarations.
#include "kpm_l.h"         // Provides keypad function declarations.
//---------------------------------------------------------
// External Global Variables
//---------------------------------------------------------
extern u32 hour,min,sec,date,month,year,day;
extern u32 hr_start,hr_stop,min_start,min_stop;
// Accesses RTC and schedule variables declared in main.c.
//---------------------------------------------------------
// Day Names Lookup Table
//---------------------------------------------------------
s8 week[][4]={"SUN","MON","TUE","WED","THU","FRI","SAT"};
// Stores abbreviated names of the seven days.
// The DOW value is used as an index to select the day name.
//---------------------------------------------------------
// External Schedule Variables
//---------------------------------------------------------
extern u32 Hr_START,Hr_STOP,MIN_START,MIN_STOP;
// Accesses the streetlight ON and OFF schedule variables
// declared in main.c.
//---------------------------------------------------------
// Global Key Variable
//---------------------------------------------------------
u8 lastKey;                // Stores the last keypad key used during RTC editing.
//---------------------------------------------------------
// RTC Clock Configuration
//---------------------------------------------------------
//#include "lcd.h"
//#include "lcd_defines.h"
#define FOSC 12000000      // Defines the external oscillator frequency as 12 MHz.
#define CCLK (FOSC*5)      // Defines the CPU clock frequency as 60 MHz.
#define PCLK (CCLK/4)      // Defines the peripheral clock frequency as 15 MHz.
// Calculates the integer part of the RTC prescaler value.
#define PREINT_VAL ((int) ((PCLK/32768)-1))
// Calculates the fractional part of the RTC prescaler value.
#define PREFRAC_VAL (PCLK-((PREINT_VAL+1)*32768))
// RTC Control Register bit definitions.
#define RTC_ENABLE (1<<0)  // Bit 0 enables the RTC.
#define RTC_RESET (1<<1)   // Bit 1 resets the RTC.
#define RTC_CLKSRC (1<<4)  // Bit 4 selects the RTC clock source.
//---------------------------------------------------------
// Controller Selection
//---------------------------------------------------------
#define LPC2129 0
#define LPC2148 1
#define CPU LPC2148         // Selects LPC2148 as the target controller.
//---------------------------------------------------------
// Function: RTC_Init()
// Description:
// Initializes the Real-Time Clock peripheral.
//---------------------------------------------------------
void RTC_Init(void)
{
    CCR=RTC_RESET;          // Resets the RTC counter and prescaler.
    #if(CPU==LPC2129)
    PREINT=PREINT_VAL;      // Loads the integer prescaler value.
    PREFRAC=PREFRAC_VAL;    // Loads the fractional prescaler value.
    CCR=RTC_ENABLE;         // Enables the RTC.   
    #elif(CPU==LPC2148)
    CCR=RTC_ENABLE | RTC_CLKSRC;
    // Enables the RTC and selects the RTC clock source.
    #endif
}
//---------------------------------------------------------
// Function: GetRTCTimeInfo()
// Description:
// Reads the current time from RTC registers.
// Parameters:
// hour   - Pointer to store the hour.
// minute - Pointer to store the minute.
// second - Pointer to store the second.
//---------------------------------------------------------
void GetRTCTimeInfo(u32 *hour,u32 *minute,u32 *second)
{
    *hour=HOUR;              // Reads the hour register.
    *minute=MIN;             // Reads the minute register.
    *second=SEC;             // Reads the second register.
}
//---------------------------------------------------------
// Function: DisplayRTCTime()
// Description:
// Displays the RTC time on the LCD in HH:MM:SS format.
//---------------------------------------------------------
void DisplayRTCTime(u32 hour,u32 minute,u32 second)
{
    CmdLCD(GOTO_LINE1_POS0); // Moves cursor to the first LCD line.
    CharLCD((hour/10)+48);   // Displays tens digit of hour.
    CharLCD((hour%10)+48);   // Displays units digit of hour.
    CharLCD(':');            // Displays colon separator.
    CharLCD((minute/10)+0x30); // Displays tens digit of minute.
    CharLCD((minute%10)+0x30); // Displays units digit of minute.
    CharLCD(':');              // Displays colon separator.
    CharLCD((second/10)+'0');  // Displays tens digit of second.
    CharLCD((second%10)+'0');  // Displays units digit of second.
}
//---------------------------------------------------------
// Function: GetRTCDateInfo()
// Description:
// Reads the current date, month and year from RTC.
//---------------------------------------------------------
void GetRTCDateInfo(u32 *date,u32 *month,u32 *year)
{
    *date=DOM;               // Reads the date register.
    *month=MONTH;             // Reads the month register.
    *year=YEAR;               // Reads the year register.
}
//---------------------------------------------------------
// Function: DisplayRTCDate()
// Description:
// Displays the date on the LCD in DD/MM/YYYY format.
//---------------------------------------------------------
void DisplayRTCDate(u32 date,u32 month,u32 year)
{
    CmdLCD(GOTO_LINE2_POS0); // Moves cursor to the second LCD line.
    CharLCD((date/10)+48);   // Displays tens digit of date.
    CharLCD((date%10)+48);   // Displays units digit of date.
    CharLCD('/');            // Displays separator.
    CharLCD((month/10)+0x30); // Displays tens digit of month.
    CharLCD((month%10)+0x30); // Displays units digit of month.
    CharLCD('/');             // Displays separator.
    u32LCD(year);             // Displays the year as an unsigned integer.
}
//---------------------------------------------------------
// Function: SetRTCTimeInfo()
// Description:
// Sets the RTC hour, minute and second registers.
//---------------------------------------------------------
void SetRTCTimeInfo(u32 hour,u32 minute,u32 second)
{
    HOUR=hour;                // Sets the hour register.
    MIN=minute;               // Sets the minute register.
    SEC=second;               // Sets the second register.
}
//---------------------------------------------------------
// Function: SetRTCDateInfo()
// Description:
// Sets the RTC date, month and year registers.
//---------------------------------------------------------
void SetRTCDateInfo(u32 date,u32 month,u32 year)
{
    DOM=date;                 // Sets the date register.
    MONTH=month;               // Sets the month register.
    YEAR=year;                 // Sets the year register.
}
//---------------------------------------------------------
// Function: GetRTCDay()
// Description:
// Reads the day of the week from the RTC.
//---------------------------------------------------------
void GetRTCDay(u32 *day)
{
    *day=DOW;                  // Reads the day-of-week register.
}
//---------------------------------------------------------
// Function: DisplayRTCDay()
// Description:
// Displays the abbreviated day name on the LCD.
//---------------------------------------------------------
void DisplayRTCDay(u32 day)
{
    CmdLCD(GOTO_LINE1_POS0+11); // Moves cursor to line 1, position 11.
    StrLCD(week[day]);          // Displays the corresponding day name.
}
//---------------------------------------------------------
// Function: SetRTCDay()
// Description:
// Sets the day of the week in the RTC.
//---------------------------------------------------------
void SetRTCDay(u32 day)
{
    DOW=day;                   // Writes the day value into the DOW register.
}
//---------------------------------------------------------
// Function: RTC_EDIT()
// Description:
// Allows the user to edit RTC time, date and day
// using the keypad.
//---------------------------------------------------------
void RTC_EDIT()
{
    u8 key;                    // Stores the key pressed by the user.
    while(1)
    {
        CmdLCD(CLEAR_LCD);     // Clears the LCD.
        StrLCD("1.H 2.M 3.S 4.D"); // Displays the RTC editing options.
        CmdLCD(GOTO_LINE2_POS0);   // Moves cursor to the second line.
        StrLCD("5.m 6.Y 7.d 8.E"); // Displays remaining editing options.
        key=keyscan();         // Reads the key pressed on the keypad.
        delay_ms(300);         // Adds a small delay for key debounce.
        if(key=='1')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter hour"); // Requests the hour value.
            delay_ms(500);
            ReadTime(&hour,&lastKey); // Reads the new hour from keypad.
            if(hour<=23)
            {
                HOUR=hour;       // Updates the RTC hour register.
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("hour saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invalid ");
                delay_ms(500);
            }
        }
        if(key=='2')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter min"); // Requests the minute value.
            delay_ms(500);
            ReadTime(&min,&lastKey); // Reads the new minute.
            if(min<=59)
            {
                MIN=min;           // Updates the RTC minute register.
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("min saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invalid ");
                delay_ms(500);
            }
        }
        if(key=='3')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter sec"); // Requests the second value.
            ReadTime(&sec,&lastKey); // Reads the new second.
            if(sec<=59)
            {
                SEC=sec;           // Updates the RTC second register.
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("seconds saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invlaid");
                delay_ms(500);
            }
        }
        if(key=='4')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter date"); // Requests the date value.
            ReadTime(&date,&lastKey); // Reads the new date.
            if(date<=31)
            {
                DOM=date;          // Updates the RTC date register.
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Date saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invlaid");
                delay_ms(500);
            }
        }
        if(key=='5')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter mon"); // Requests the month value.
            delay_ms(500);
            ReadTime(&month,&lastKey); // Reads the new month.
            if(month<=12)
            {
                MONTH=month;       // Updates the RTC month register.
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("MONTH saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invlaid");
                delay_ms(500);
            }
        }
        if(key=='6')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter YEAR"); // Requests the year value.
            ReadYear(&year,&lastKey); // Reads the year from keypad.
            if(year<=4095)
            {
                YEAR=year;         // Updates the RTC year register.
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("year saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invlaid");
                delay_ms(500);
            }
        }
        if(key=='7')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter day"); // Requests the day-of-week value.
            ReadTime(&day,&lastKey); // Reads the day value.
            if(day<=6)
            {
                DOW=day;           // Updates the RTC day-of-week register.
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("day saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invlaid");
                delay_ms(500);
            }
        }
        if(key=='8')
        {
            return;                // Exits RTC editing and returns to the caller.
        }
    }
}
//---------------------------------------------------------
// Function: SCHEDULE_EDIT()
// Description:
// Allows the user to edit the streetlight ON and OFF
// schedule using the keypad.
//---------------------------------------------------------
void SCHEDULE_EDIT()
{
    u8 key;                        // Stores the key pressed by the user.
    while(1)
    {
        CmdLCD(CLEAR_LCD);
        StrLCD("1.HrS 2.MnS 3.E"); // Displays schedule editing options.
        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("4.Hrs 5.Mns");     // Displays remaining schedule options.
        key=keyscan();             // Reads the keypad key.
        delay_ms(300);             // Adds a small debounce delay.
        if(key=='1')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter HrSTART"); // Requests the starting hour.
            delay_ms(500);
            ReadTime(&hr_start,&lastKey); // Reads the starting hour.
            if(hr_start>=16 && hr_start<=23)
            {
                Hr_START=hr_start; // Updates the streetlight starting hour.
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("hr_start saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invalid");
                delay_ms(500);
            }
        }
        if(key=='2')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter MINSTART"); // Requests the starting minute.
            delay_ms(500);
            ReadTime(&min_start,&lastKey); // Reads the starting minute.
            if(min_start>0 && min_start<=59)
            {
                MIN_START=min_start; // Updates the starting minute.
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("minstart saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invalid");
                delay_ms(500);
            }
        }
        if(key=='3')
        {
            return;                 // Exits schedule editing.
        }
        if(key=='4')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter HrSTOP"); // Requests the stopping hour.
            delay_ms(500);
            ReadTime(&hr_stop,&lastKey); // Reads the stopping hour.
            if(hr_stop>=5 && hr_stop<=7)
            {
                Hr_STOP=hr_stop;    // Updates the streetlight stopping hour.
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("hrstop saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invalid");
                delay_ms(500);
            }
        }
        if(key=='5')
        {
            CmdLCD(CLEAR_LCD);
            StrLCD("Enter MINSTOP"); // Requests the stopping minute.
            delay_ms(500);
            ReadTime(&min_stop,&lastKey); // Reads the stopping minute.
            if(min_stop>0 && min_stop<=59)
            {
                MIN_STOP=min_stop;  // Updates the stopping minute.
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("min_stop saved");
                delay_ms(500);
                CmdLCD(CLEAR_LCD);
            }
            else
            {
                CmdLCD(GOTO_LINE2_POS0);
                StrLCD("Invalid");
                delay_ms(500);
            }
        }
    }
}
//---------------------------------------------------------
// Function: EditMenu()
// Description:
// Displays the main menu and allows the user to select
// RTC editing or streetlight schedule editing.
//---------------------------------------------------------
void EditMenu()
{
    u8 key;                         // Stores the selected menu key.
    StrLCD("1.RTC_EDIT 3.E");       // Displays RTC edit and exit options.
    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("2.SCHEDULE_EDIT");     // Displays schedule edit option.
    while(Colscan()!=0)
        key=keyscan();              // Reads a key while waiting for keypad input.
    delay_ms(300);                  // Adds a debounce delay.
    if(key=='1')
    {
        CmdLCD(CLEAR_LCD);
        delay_ms(300);
        RTC_EDIT();                 // Opens RTC editing menu.
    }
    if(key=='2')
    {
        CmdLCD(CLEAR_LCD);
        delay_ms(300);
        SCHEDULE_EDIT();            // Opens streetlight schedule editing menu.
    }
    if(key=='3')
    {
        return;                     // Exits the main menu.
    }
}
//---------------------------------------------------------
// Function: Iswithintime()
// Description:
// Checks whether the current RTC time is within the
// configured streetlight operating schedule.
// Return:
// 1 - Current time is within the schedule.
// 0 - Current time is outside the schedule.
//---------------------------------------------------------
unsigned int Iswithintime(void)
{
    unsigned int currentMinutes;    // Current time converted into minutes.
    unsigned int startMinutes;      // Schedule starting time in minutes.
    unsigned int endMinutes;        // Schedule stopping time in minutes.
    currentMinutes=(HOUR*60)+MIN;   // Converts current hour and minute into minutes.
    startMinutes=(Hr_START*60)+MIN_START; // Converts starting time into minutes.
    endMinutes=(Hr_STOP*60)+MIN_STOP;     // Converts stopping time into minutes.
    if(startMinutes<endMinutes)
    {
        // Handles schedules that start and stop on the same day.
        if(currentMinutes>=startMinutes && currentMinutes<endMinutes)
            return 1;
    }
    else if(startMinutes>endMinutes)
    {
        // Handles overnight schedules such as 18:00 to 06:00.
        if(currentMinutes>=startMinutes || currentMinutes<endMinutes)
            return 1;
    }
    return 0;                       // Current time is outside the schedule.
}


