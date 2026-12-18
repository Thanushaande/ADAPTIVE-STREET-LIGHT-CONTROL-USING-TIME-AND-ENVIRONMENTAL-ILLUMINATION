//---------------------------------------------------------
// Header File Inclusion
//---------------------------------------------------------
// types.h = Defines user-defined data types such as
//           u8, u32, s32 and f32.
#include "types.h"
//---------------------------------------------------------
// Function Declarations
// Provides function prototypes for LCD operations.
// These declarations allow other C files to access
// LCD driver functions.
//---------------------------------------------------------
// Sends 8-bit data or command to the LCD.
void WriteLCD(u8 dat);
// Sends a command instruction to the LCD.
void CmdLCD(u8 cmd);
// Displays a single ASCII character on the LCD.
void CharLCD(u8 asciival);
// Initializes the LCD and configures its operating mode.
void InitLCD(void);
// Displays a string of characters on the LCD.
// Accepts a pointer to a signed character string.
void StrLCD(s8 *);
// Displays an unsigned 32-bit integer on the LCD.
void u32LCD(u32);
// Displays a signed 32-bit integer on the LCD.
void s32LCD(s32);
// Displays a floating-point number on the LCD.
// Second argument specifies the number of decimal places.
void F32LCD(f32,u8);
//---------------------------------------------------------
// Function: BuildCGRAM
// Creates custom characters in LCD Character Generator RAM.
// p      = Pointer to custom character pattern data.
// nBytes = Number of pattern bytes to be written.
// const ensures the pattern data is not modified.
//---------------------------------------------------------
//void BuildCGRAM(u8*,u8);
void BuildCGRAM(const u8 *p, u8 nBytes);

