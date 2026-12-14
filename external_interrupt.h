
// eint_interrupt.h

// Prevent multiple inclusion of this header file
#ifndef __EINT_H__
#define __EINT_H__

#include "types.h"

// Declare edit_request variable defined in another source file
extern volatile u8 edit_request;

// Function declaration to initialize External Interrupt
void Init_EINT(void);

#endif
