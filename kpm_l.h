//kpm.h
//---------------------------------------------------------
// Header File
//---------------------------------------------------------
#include "types.h"   // Provides user-defined data types like u8 and u32.
//---------------------------------------------------------
// Keypad Function Prototypes
//---------------------------------------------------------
void InitKPM(void);
// Initializes the keypad.
// Configures keypad row and column pins as required.
u8 Colscan(void);
// Scans the keypad column pins.
// Returns the column scanning status.
u8 Rowscan(void);
// Scans the keypad row pins.
// Returns the row scanning status.
u8 Colcheck(void);
// Checks whether a key is pressed in a column.
u8 Rowcheck(void);
// Checks whether a key is pressed in a row.
u32 ReadNUM(void);
// Reads a numeric value from the keypad.
// Returns the entered number.
void ReadNum2(u32 *,u8 *);
// Reads numeric input from the keypad.
// First pointer: Stores the entered numeric value.
// Second pointer: Stores additional input/status information.
u8 keyscan(void);
// Scans the keypad and identifies the pressed key.
// Returns the corresponding key value.
void ReadTime(u32 *,u8 *);
// Reads time-related numeric input from the keypad.
// Stores the result through pointer arguments.
void ReadNums(u32 *,u8 *);
// Reads numeric input from the keypad.
// Stores the result through pointer arguments.
void ReadYear(u32 *,u8 *);
// Reads year input from the keypad.
// Stores the result through pointer arguments.

