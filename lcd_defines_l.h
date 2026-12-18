//---------------------------------------------------------
// LCD Command Definitions
// HD44780 LCD Controller Commands
//---------------------------------------------------------
// Clears the complete LCD display and moves cursor to home position.
#define CLEAR_LCD            0x01
// Returns the cursor to the home position (first row, first column).
#define RET_CUR_HOME         0x02
// Moves the cursor position one step to the right.
#define SHIFT_CUR_RIGHT      0x06
// Moves the cursor position one step to the left.
#define SHIFT_CUR_LEFT       0x07
// Turns OFF the LCD display.
#define DSP_OFF              0x08
// Turns ON the LCD display and turns OFF the cursor.
#define DSP_ON_CUR_OFF       0x0c
// Turns ON the LCD display and cursor.
#define DSP_ON_CUR_ON        0x0E
// Turns ON the LCD display and enables cursor blinking.
#define DSP_ON_CUR_BLINK     0x0F
// Shifts the complete LCD display one position to the left.
#define SHIFT_DISP_LEFT      0x10
// Shifts the complete LCD display one position to the right.
#define SHIFT_DISP_RIGHT     0x14
// Configures LCD in 8-bit mode with one display line.
#define MODE_8BIT_1LINE      0x30
// Configures LCD in 4-bit mode with one display line.
#define MODE_4BIT_1LINE      0x20
// Configures LCD in 8-bit mode with two display lines.
#define MODE_8BIT_2LINE      0x38
// Configures LCD in 4-bit mode with two display lines.
#define MODE_4BIT_2LINE      0x28
// Moves the cursor to the first position of line 1.
#define GOTO_LINE1_POS0      0x80
// Moves the cursor to the first position of line 2.
#define GOTO_LINE2_POS0      0xC0
// Moves the cursor to the first position of line 3.
#define GOTO_LINE3_POS0      0x94
// Moves the cursor to the first position of line 4.
#define GOTO_LINE4_POS0      0xD4
// Sets the LCD address to the beginning of CGRAM.
// CGRAM is used to create custom characters.
#define GOTO_CGRAM_START     0x40
//---------------------------------------------------------
// LCD Pin Connection Definitions
// Defines the LPC21xx GPIO pins connected to the LCD.
//---------------------------------------------------------
// LCD 8-bit data pins connected to P0.8 through P0.15.
#define LCD_DATA 8           //@ P0.8 to P0.15
// Register Select pin connected to P0.17.
// RS = 0: Command register.
// RS = 1: Data register.
#define LCD_RS   17          //@ P0.17
// Read/Write pin connected to P0.19.
// RW = 0: Write operation.
// RW = 1: Read operation.
#define LCD_RW   19          //@ P0.19
// Enable pin connected to P0.18.
// Used to latch commands and data into the LCD.
#define LCD_EN   18          //@ P0.18
