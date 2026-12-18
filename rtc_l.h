//rtc.h
//---------------------------------------------------------
// Header File Inclusions
//---------------------------------------------------------
#include <LPC21xx.h>       // Provides LPC21xx microcontroller register definitions.
#include "types_l.h"       // Provides user-defined data types such as u8, u16, u32 and f32.
//---------------------------------------------------------
// RTC Initialization Function
//---------------------------------------------------------
void RTC_Init(void);
// Initializes the Real-Time Clock peripheral.
//---------------------------------------------------------
// RTC Time Functions
//---------------------------------------------------------
void GetRTCTimeInfo(u32 *,u32 *,u32 *);
// Reads hour, minute and second from RTC registers.
// Parameters: Pointers to store hour, minute and second.
void DisplayRTCTime(u32,u32,u32);
// Displays hour, minute and second on the LCD.
// Parameters: Hour, minute and second values.
//---------------------------------------------------------
// RTC Date Functions
//---------------------------------------------------------
void GetRTCDateInfo(u32 *,u32 *,u32 *);
// Reads date, month and year from RTC registers.
// Parameters: Pointers to store date, month and year.
void DisplayRTCDate(u32,u32,u32);
// Displays date, month and year on the LCD.
// Parameters: Date, month and year values.
//---------------------------------------------------------
// RTC Setting Functions
//---------------------------------------------------------
void SetRTCTimeInfo(u32,u32,u32);
// Sets hour, minute and second in RTC registers.
// Parameters: Hour, minute and second values.
void SetRTCDateInfo(u32,u32,u32);
// Sets date, month and year in RTC registers.
// Parameters: Date, month and year values.
//---------------------------------------------------------
// RTC Day Functions
//---------------------------------------------------------
void GetRTCDay(u32 *);
// Reads the day of the week from the RTC.
// Parameter: Pointer to store the day value.
void DisplayRTCDay(u32);
// Displays the abbreviated day name on the LCD.
// Parameter: Day value (0 to 6).
void SetRTCDay(u32);
// Sets the day of the week in the RTC.
// Parameter: Day value (0 to 6).
//---------------------------------------------------------
// Streetlight Schedule Checking Function
//---------------------------------------------------------
unsigned int Iswithintime(void);
// Checks whether the current RTC time is within the
// configured streetlight ON/OFF schedule.
// Returns:
// 1 - Current time is within the schedule.
// 0 - Current time is outside the schedule.
//---------------------------------------------------------
// RTC Editing and Menu Functions
//---------------------------------------------------------
void RTC_EDIT(void);
// Allows the user to edit RTC time, date and day using the keypad.
void SCHEDULE_EDIT(void);
// Allows the user to edit streetlight starting and stopping times.
void EditMenu(void);
// Displays the main menu and allows the user to select
// RTC editing, schedule editing or exit.


