//defines.h
//---------------------------------------------------------
// WRITEBYTE Macro
//---------------------------------------------------------
#define WRITEBYTE(WORD,STARTBIT,BYTE)\
            WORD=((WORD&~(0XFF<<STARTBIT))|\
                        (BYTE<<STARTBIT))
// Writes an 8-bit value into a specified register position.
// WORD     - Register to be modified.
// STARTBIT - Starting bit position.
// BYTE     - 8-bit value to be written.
// First clears the selected 8 bits using the mask.
// Then shifts BYTE to the required position and writes it.
//---------------------------------------------------------
// READBIT Macro
//---------------------------------------------------------
#define READBIT(WORD,BIT) ((WORD>>BIT)&1)
// Reads the value of a single bit from a register.
// WORD - Register to be read.
// BIT  - Bit position.
// Shifts the required bit to position 0.
// AND operation with 1 extracts the bit value.
// Returns either 0 or 1.
//---------------------------------------------------------
// SETBIT Macro
//---------------------------------------------------------
#define SETBIT(WORD,BIT)   (WORD|=1<<BIT)
// Sets the specified bit in a register.
// WORD - Register to be modified.
// BIT  - Bit position.
// Shifts 1 to the specified bit position.
// OR operation sets that bit to 1 without changing other bits.
//---------------------------------------------------------
// WRITENIBBLE Macro
//---------------------------------------------------------
#define WRITENIBBLE(WORD,STARTBIT,BYTE)\
            WORD=((WORD&~(0XF<<STARTBIT))|\
                        (BYTE<<STARTBIT))
// Writes a 4-bit value (nibble) into a specified register position.
// WORD     - Register to be modified.
// STARTBIT - Starting bit position.
// BYTE     - Value to be written.
// First clears the selected 4 bits using the mask 0xF.
// Then shifts the new nibble to the required position and writes it.
//---------------------------------------------------------
// READNIBBLE Macro
//---------------------------------------------------------
#define READNIBBLE(WORD,BIT) ((WORD>>BIT)&0XF)
// Reads a 4-bit value from a register.
// WORD - Register to be read.
// BIT  - Starting bit position.
// Shifts the required nibble to position 0.
// AND operation with 0xF extracts the 4-bit value.


