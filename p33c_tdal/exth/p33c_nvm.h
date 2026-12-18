/**
 * @file    p33c_nvm.h
 * @see     p33c_nvm-d.h
 * @author  M91406
 * @date    July 13, 2026, 1:20 PM
 * @brief   Nonvolatile Memory (NVM) register access interface
 */

#ifndef P33C_NVM_SFR_INTERFACE_H
#define	P33C_NVM_SFR_INTERFACE_H

#include "p33c_nvm-d.h"

/*********************************************************************************
 * @ingroup p33c-tdal-ccp-templates
 * @brief   CCP Register Set Reset State Template
 * 
 * @details
 *  This P33C_CCP_INSTANCE_t data object provides a template of register 
 *  configuration values for a CCP peripheral instance. 
 * 
 *  Default configuration:
 *  - All options are reset to their default state
 *
 *********************************************************************************/
static const __attribute__((space(auto_psv))) P33C_NVM_t nvmConfigClear = 
{ 
    .NVMCON.value = 0x0000, // CCPON=0, CCPSIDL=0, CCPSLP=0, TMRSYNC=0, CLKSEL=0b000, TMRPS=b00; T32=0, CCSEL=0, MOD=0b0000
    .NVMADR.value = 0x0000,
    .NVMADRU.value = 0x0000
};


/*********************************************************************************
 * @ingroup p33c-tdal-nvm-methods
 * @brief   Read the current configuration from the NVM instance registers
 * @return  NVM special function register data object of type P33C_NVM_t
 * 
 * @details
 *  This function reads all registers with their current configuration into
 *  a data structure of type P33C_NVM_t. Users can read and 
 *  verify or modify the configuration to write it back to the NVM 
 *  peripheral.
 * 
 *********************************************************************************/
static inline P33C_NVM_t p33c_Nvm_GetConfig(void)
{
    volatile P33C_NVM_t* nvm;
    
    // Set pointer to memory address of desired NVM instance
    nvm = p33c_Nvm_GetHandle(); 
    return(*nvm);
}

/********************************************************************************
 * @ingroup p33c-tdal-nvm-methods
 * @brief   Writes a user-defined configuration to the NVM registers
 * @param   nvmConfig NVM special function register data object of type P33C_NVM_t
 * @return  0 = failure, writing to NVM instance was not successful
 * @return  1 = success, writing to NVM instance was successful
 * 
 * @details
 *  This function writes a user-defined NVM configuration of  
 *  type P33C_NVM_t to the NVM registers. The individual
 *  register configurations have to be set in user-code before calling
 *  this function. To simplify the configuration process of standard
 *  functions, this driver provides templates, which can be loaded
 *  and written directly.
 * 
 *********************************************************************************/
static inline int p33c_Nvm_SetConfig(P33C_NVM_t nvmConfig)
{
    int retval = 1;
    volatile P33C_NVM_t* nvm;    

    // Set pointer to memory address of desired NVM instance
    nvm = p33c_Nvm_GetHandle(); 
    *nvm = nvmConfig;

    // Verifying configuration process
    retval &= (bool)(nvm->NVMCON.bits.WREN == nvmConfig.NVMCON.bits.WREN);
    
    return(retval);
}

/********************************************************************************
 * @ingroup p33c-tdal-nvm-methods
 * @brief   Returns the status of the Soft Swap status bit
 * @param   nvmConfig NVM special function register data object of type P33C_NVM_t
 * @return  0 = CPU started normally through BOR/POR
 * @return  1 = Firmware started via panel swap
 * 
 * @details
 *  This function returns the status of the Soft Swap status bit of the
 * NVMCON register. It indicates if the firmware started from a normal CPU
 * Reset through BOR/POR or from a runtime panel swap.
 * 
 *********************************************************************************/
static inline int p33c_Nvm_GetSoftSwapState()
{
    return((int)_SFTSWP);
}

/********************************************************************************
 * @ingroup p33c-tdal-nvm-methods
 * @brief   Returns the status of the Soft Swap status bit
 * @param   nvmConfig NVM special function register data object of type P33C_NVM_t
 * @return  0 = failure, clearing the SFTSWP bit in the NVMCON register instance was not successful
 * @return  1 = success, clearing the SFTSWP bit in the NVMCON register was successful
 * 
 * @details
 *  This function clears the status of the Soft Swap status bit of the
 * NVMCON register and returns the success of the operation. This bit 
 * indicates if the firmware started from a normal CPU Reset through 
 * BOR/POR or from a runtime panel swap and must be cleared in software.
 * 
 *********************************************************************************/
static inline int p33c_Nvm_ClearSoftSwapState()
{
    _SFTSWP = 0;
    return((int)(1 - _SFTSWP));
}


#endif	/* P33C_NVM_SFR_INTERFACE_H */

// _____________________
// end of file

