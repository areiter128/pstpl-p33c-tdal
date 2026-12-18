/**
 * @file    p33c_fmgr.h
 * @see     p33c_fmgr-d.h, p33c_fmgr.c
 * @brief   System Frequency Manager access functions
 * @author  M91406
 * @date    December 15, 2022
 */

// This is a guard condition so that contents of this file are not included
// more than once. 
#ifndef P33C_SYSTEM_FREQUENCIES_INTERFACE_H
#define P33C_SYSTEM_FREQUENCIES_INTERFACE_H

// Include Header Files
#include "p33c_osc-d.h" // Include oscillator peripheral abstraction driver header file
#include "p33c_aclk-d.h" // Include auxiliary clock peripheral abstraction driver header file
#include "p33c_fmgr-d.h" // Include device frequencies management header file

/*********************************************************************************
 * @ingroup p33c-pral-fmgr-properties
 * @brief   Data structure holding the list of most recent clock domain frequencies
 * @details
 *  This data object is used to store all relevant clock domain frequencies
 *  exposing them to modules which require this information for adjusting 
 *  internal clock-dependent settings, such as baud-rates or timer periods.
 *  The frequency values are updated automatically when fundamental oscillator
 *  settings change. However, users can call function p33c_UpdateAuxClockFrequencies
 *  at any time to ensure all values are up-to-date.
 * 
 * @see
 *  p33c_UpdateAuxClockFrequencies
 *
 * @note
 *  This is the single, unique instance of this data object. It is defined
 *  exactly once, with external linkage, in p33c_fmgr.c, and declared here
 *  as 'extern' so that every translation unit including this header shares
 *  the same, up-to-date instance instead of getting its own private copy.
 **********************************************************************************/
extern volatile P33C_SYSTEM_FREQUENCIES_t p33c_SystemFrequencies;

/* FRC oscillator settings and tuning */
#if defined (__P33SMPS_CH__) 

    #define FRCTUN_MIN              -32         // minimum tuning value
    #define FRCTUN_MAX              31          // maximum tuning value
    #define OSC_FRC_FREQ            8000000     // Frequency of the internal oscillator in [Hz]
    #define OSC_FRC_TUN             0           // <OSCTUN> FRC Oscillator Tuning Rregister default value
    #define OSC_TUN_STEP_PERCENTAGE 0.00047     // Oscillator frequency step size of <OSCTUN>

#elif defined (__P33SMPS_CK__) 

    #define FRCTUN_MIN              -32         // minimum tuning value
    #define FRCTUN_MAX              31          // maximum tuning value
    #define OSC_FRC_FREQ            8000000     // Frequency of the internal oscillator in [Hz]
    #define OSC_FRC_TUN             0           // <OSCTUN> FRC Oscillator Tuning Rregister value
    #define OSC_TUN_STEP_PERCENTAGE 0.00047     // Oscillator frequency step size of <OSCTUN>

#else
    #pragma message "error: === selected device family not supported by oscillator mcal driver library ==="
#endif

// Private declarations of target device properties
#define OSC_TUN_STEP_FREQUENCY  (int32_t)(OSC_FRC_FREQ * OSC_TUN_STEP_PERCENTAGE)

/**************************************************************************************************
 * @ingroup p33c-pral-fmgr-methods
 * @brief
 * Specifies the frequency of the external oscillator, if used.
 *
 * @param extOscFrequency  Frequency of external oscillator frequency in [Hz] of type signed integer.
 *                          Set to '0' if no external oscillator is used.
 *
 * @return
 * unsigned integer
 * 0 = failure
 * 1 = success
 *
 * @details
 * When a primary/external oscillator (EC, XT, HS, with or without PLL) is used to clock the
 * device, this routine must be called once to specify its frequency. The value provided here
 * is captured in the 'p33c_SystemFrequencies.Fpri' member and is subsequently used by
 * p33c_GetMainOscFrequencies() as the base frequency for the main oscillator/PLL calculations.
 *
 * Please note:
 * The contents of data structure 'p33c_SystemFrequencies' is NOT updated automatically. It is
 * recommended to call function 'p33c_UpdateSystemFrequencies' in user code every time after
 * clock settings have been modified.
 *
 **************************************************************************************************/
extern int p33c_SetExtOscFrequency(int32_t extOscFrequency);

/**************************************************************************************************
 * @ingroup p33c-pral-fmgr-methods
 * @brief   Calculates the most recent frequencies of the main oscillator clock domain
 * @return 0: failure of type unsigned integer
 * @return 1: success of type unsigned integer
 *
 * @details
 * Microchip's 16-Bit devices offer multiple clock sources to clock the CPU. This routine 
 * reads the most recent, oscillator related Special Function Registers (SFR) and determines
 * the recently active main clock and its frequency and calculates the resulting clock frequencies
 * of other clock domains. 
 * 
 * The results are broadcasted through the 'p33c_SystemFrequencies' data structure which is globally 
 * accessible in user code and can be used to calculate other oscillator dependent settings such as
 * timer periods or baud rates of communication interfaces.
 *
 * @note
 * If a primary/external oscillator is used (OSCCON_xOSC_PRI or OSCCON_xOSC_PRIPLL), its frequency
 * must have been specified beforehand by calling p33c_SetExtOscFrequency(). If that frequency is
 * still zero at the time this function runs, this function fails and returns 0.
 *
 **************************************************************************************************/
extern int p33c_GetMainOscFrequencies(void);

/**************************************************************************************************
 * @ingroup p33c-pral-fmgr-methods
 * @brief   Calculates the most recent frequencies of the auxiliary clock (APLL) domain
 * @return 0: failure of type unsigned integer
 * @return 1: success of type unsigned integer
 *************************************************************************************************/
extern int p33c_GetAuxClockFrequencies(void);

/**************************************************************************************************
 * @ingroup p33c-pral-fmgr-methods
 * @brief
 * This routine reads all oscillator related SFRs recalculating the various frequencies
 * across clock domains. These frequencies are broadcasted in the global data structure 
 * 'p33c_SystemFrequencies'.
 *
 * @return  0 = reading oscillator settings failed
 * @return  1 = reading oscillator settings successful
 *
 * @details
 * Microchip's 16-Bit devices offer multiple clock sources to clock the CPU and peripherals. This 
 * routine reads the most recent, oscillator related Special Function Registers (SFR) and determines
 * the recently active main clock and its frequency and calculates the resulting clock frequencies
 * of other clock domains. 
 * 
 * The results are broadcasted through the 'p33c_SystemFrequencies' data structure which is globally 
 * accessible in user code and can be used to calculate other oscillator dependent settings such as
 * timer periods or baud rates of communication interfaces.
 * 
 * @note
 * The content of data structure 'p33c_SystemFrequencies' is NOT updated automatically. It is 
 * recommended to call the function 'p33c_UpdateSystemFrequencies' in user code every time after 
 * clock settings have been modified. 
 * 
 * @note
 * If external oscillators are used, users have to specify the clock frequency by calling 
 * the function 'p33c_SetExtOscFrequency(int32_t ext_osc_frequency)' before the
 * function 'p33c_UpdateSystemFrequencies' will return accurate frequency information. 
 * 
 * If the recent oscillator is set to "External Clock" and the primary clock frequency
 * equals zero, this function will return an error code and no frequency information 
 * update will occur.
 *
 **************************************************************************************************/
extern int p33c_UpdateSystemFrequencies(void);

#define p33c_UpdateMainOscFrequencies() p33c_GetMainOscFrequencies()
#define p33c_UpdateAuxClockFrequencies() p33c_GetAuxClockFrequencies()

#endif /* End of P33C_SYSTEM_FREQUENCIES_INTERFACE_H */

// __________________
// end of file
