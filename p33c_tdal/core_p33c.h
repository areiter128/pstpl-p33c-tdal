/* 
 * @file    core_p33c.h
 * @brief   dsPIC33C CPU core properties (word size, FPU presence) and compiler keywords
 * @author  M91406
 * @date    August 1, 2025, 12:45 PM
 */

#ifndef CORE_P33C_H
#define	CORE_P33C_H

#define WORD_SIZE 16U
#define __FPU_PRESENT   0

#if defined (__GNUC__)
    #define __ASM    __asm  ///< asm keyword for GNU Compiler
    #define __INLINE inline ///< inline keyword for GNU Compiler
#endif

#endif	/* CORE_P33C_H */

// _____________________________________
// end of file

