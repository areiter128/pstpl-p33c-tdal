/* Microchip Technology Inc. and its subsidiaries.  You may use this software 
 * and any derivatives exclusively with Microchip products. 
 * 
 * THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS".  NO WARRANTIES, WHETHER 
 * EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED 
 * WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A 
 * PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION 
 * WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION. 
 *
 * IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
 * INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND 
 * WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS 
 * BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE.  TO THE 
 * FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS 
 * IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF 
 * ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
 *
 * MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE 
 * TERMS. 
 */

/**
 * @file    p33c_nvm-d.h
 * @see     p33c_nvm.h
 * @author  M91406
 * @date    July 13, 2026, 1:20 PM
 * @brief   Nonvolatile Memory (NVM) register access interface declarations
 */

#ifndef P33C_NVM_SFR_DECLARATIONS_H
#define	P33C_NVM_SFR_DECLARATIONS_H

#include <xc.h> // include processor files - each processor file is guarded.  
#include <stdint.h> // include standard integer data types
#include <stdbool.h> // include standard boolean data types
#include <stddef.h> // include standard definition data types

    /***********************************************************************************
     * @addtogroup  p33c-tdal-nvm-inheritance
     * @extends     P33C_NVM_s 
     * @{
     */

    /** 
     * @brief Capture Compare Control Register #1 (Low) inherited from device header file
     */
    union NVMCON_u {
        struct tagNVMCONBITS bits; // Register bit-field
        uint16_t value; // 16-bit wide register value
    } __attribute__((packed)); // NVMCON: NVM CONTROL REGISTER

    union NVMADR_u {
        struct tagNVMADRBITS bits; // Register bit-field
        uint16_t value; // 16-bit wide register value
    } __attribute__((packed)); // NVMADR: NVM LOWER WRITE ACCESS ADDRESS REGISTER
    
    union NVMADRU_u {
        struct tagNVMADRUBITS bits; // Register bit-field
        uint16_t value; // 16-bit wide register value
    } __attribute__((packed)); // NVMADRU: NVM UPPER WRITE ACCESS ADDRESS REGISTER
    
    union NVMKEY_u {
        struct tagNVMKEYBITS {
            uint8_t NVMKEY; // NVM Key Register bits (write-only)
            uint8_t : 8;    // (reserved)
        } bits; 
        uint16_t value; // 16-bit wide register value
    } __attribute__((packed)); // NVMADRU: NVM UPPER WRITE ACCESS ADDRESS REGISTER
    
    /** @} */ // end of inheritance declarations **************************************

    typedef union NVMCON_u  NVMCON_t; // NVMCON: NVM CONTROL REGISTER data type
    typedef union NVMADR_u  NVMADR_t; // NVMADR: NVM LOWER WRITE ACCESS ADDRESS REGISTER data type
    typedef union NVMADRU_u NVMADRU_t;  // NVMADRU: NVM UPPER WRITE ACCESS ADDRESS REGISTER data type
    typedef union NVMKEY_u  NVMKEY_t;  // NVMKEY: NVM KEY WRITE REGISTER data type

    
    /***********************************************************************************
     * @struct  P33C_CCP_INSTANCE_s
     * @ingroup p33c-tdal-ccp-properties
     * @brief   Abstracted set of Special Function Registers of a Capture Compare peripheral instance
     * @details
     *  This structure defines an abstracted set of Special Function Registers of an 
     *  Input Capture/Output Compare peripheral instance. Users can use this abstracted
     *  set of registers to capture register settings from or write generic register 
     *  settings to a specific instance of this peripheral.
     * 
     **********************************************************************************/

    struct P33C_NVM_s {

        NVMCON_t  NVMCON;  ///< NVMCON: NVM CONTROL REGISTER
        NVMADR_t  NVMADR;  ///< NVMADR: NVM LOWER WRITE ACCESS ADDRESS REGISTER
        NVMADRU_t NVMADRU; ///< NVMADRU: NVM UPPER WRITE ACCESS ADDRESS REGISTER
        NVMKEY_t  NVMKEY;  ///< NVMKEY: NVM KEY WRITE ONLY REGISTER
        
    }; ///< CCP INSTANCE SPECIAL FUNCTION REGISTER SET
    typedef struct P33C_NVM_s P33C_NVM_t; ///< NVM SPECIAL FUNCTION REGISTER SET DATA TYPE

    /*********************************************************************************
     * @ingroup p33c-tdal-ccp-instance-methods
     * @brief   Gets pointer to CCP instance SFR set
     * @param   pInstance: Index of the peripheral instance of type unsigned integer
     * @return  Pointer to SCCP/MCCP instance special function register data object of type P33C_CCP_INSTANCE_t
     *  
     * @details
     *  This function returns the pointer to a CCP peripheral instance register 
     *  set in Special Function Register memory space. This pointer can be used 
     *  to directly write to/read from the Special Function Registers of the 
     *  CCP peripheral instance configuration.
     * 
     * @note
     *  To maximize code execution performance, the declared peripheral instance 
     *  index parameter is not validated. Hence, GetHandle could potentially return
     *  an invalid memory address with unclear consequences for the user firmware.
     *  Please use @ref p33c_CcpInstance_Exists() to validate the given peripheral 
     *  instance parameter before using the the returned memory address.
     * 
     * @see
     *  p33c_CcpInstance_Exists()
     * 
     *********************************************************************************/
    #define p33c_Nvm_GetHandle() (P33C_NVM_t*)NVMCON

    
#endif	/* P33C_NVM_SFR_DECLARATIONS_H */

// _____________________
// end of file

