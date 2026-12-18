/**
 * @file    p33c_fmgr.c
 * @see     p33c_fmgr.h, p33c_fmgr-d.h
 * @brief   System Frequency Manager access functions (implementation)
 * @author  M91406
 * @date    December 15, 2022
 */

#include <xc_tdal.h> // include dsPIC device abstraction layer header files (includes p33c_fmgr.h)

// Single, unique instance of the system clock domain frequencies data object.
// Declared 'extern' in p33c_fmgr.h so every translation unit that includes
// that header shares this one, up-to-date instance.
volatile P33C_SYSTEM_FREQUENCIES_t p33c_SystemFrequencies;

/**************************************************************************************************
 * @see p33c_fmgr.h for full documentation
 *************************************************************************************************/
int p33c_SetExtOscFrequency(int32_t extOscFrequency)
{
    int retval = 1;
    
    p33c_SystemFrequencies.Fpri = extOscFrequency;
    
    return(retval);
}

/**************************************************************************************************
 * @see p33c_fmgr.h for full documentation
 *************************************************************************************************/
int p33c_GetMainOscFrequencies(void)
{
    int32_t freq=0;
    uint_t vbuf=0;
    OSCCON_xOSC_TYPE_t otype;
    P33C_OSC_MODULE_t* osc;
    
    // Capture SFR memory address of main oscillator register set
    osc = p33c_Osc_GetHandle();
    
    // read currently selected oscillator
    otype = osc->OSCCON.bits.COSC; 
    
    // Copy Base FRC frequency into data structure
    p33c_SystemFrequencies.Frc = (int32_t)OSC_FRC_FREQ;   // Set default FRC oscillator frequency 
    
    // Depending on detected oscillator type, set/override oscillator frequency
    
    // For all modes using the internal Fast RC Oscillator (FRC), check input divider and tuning register
    if ((otype == OSCCON_OSC_FRC) || (otype == OSCCON_OSC_BFRC) || (otype == OSCCON_OSC_FRCPLL) || (otype == OSCCON_OSC_FRCDIVN)) {
        
        freq = (int32_t)OSC_FRC_FREQ;   // Oscillator frequency is 8 MHz
        
        // FRC tuning register does not affect Backup FRC clock
        if(otype != OSCCON_OSC_BFRC) {
            #if defined (__P33SMPS_CK__) || defined (__P33SMPS_CHM__)
            freq += OSC_TUN_STEP_FREQUENCY * (int32_t)(osc->OSCTUN.bits.TUN); // Add oscillator tuning value (is singed)
            p33c_SystemFrequencies.Frc = freq;    // Copy updated fast RC oscillator frequency after tuning
            #endif
        }
        
        // Including FRC divider requires the FRCDIV oscillator to be selected
        if (otype == OSCCON_OSC_FRCDIVN)               // If oscillator is using internal divider...
        {
            vbuf = (osc->CLKDIV.bits.FRCDIV & 0x0003);  // Copy divider SFR bits
            freq >>= vbuf; // Right-shift oscillator frequency by divider bits (FRCDIV)
        }
        
    }
    
    // Internal Low-Power RC Oscillator is always fixed to 32 kHz
    else if (otype == OSCCON_OSC_LPRC) {
        freq = (int32_t)32000;        // Oscillator frequency is 32 kHz
    }
    
    // Primary/external oscillator selected (OSCCON_xOSC_PRI or OSCCON_xOSC_PRIPLL) --
    // use the externally-provided base frequency set via p33c_SetExtOscFrequency().
    else {
        freq = (int32_t)p33c_SystemFrequencies.Fpri;
        if (freq == 0) return(0);   // Error: no oscillator frequency of external clock given
    }
    
    // Capture system root clock
    p33c_SystemFrequencies.Fclk = (uint32_t)freq;

    // Check for PLL usage and calculate oscillator frequency based on recent settings
    if ( (otype == OSCCON_OSC_FRCPLL) || (otype == OSCCON_OSC_PRIPLL) ) 
    {
        // Check if PLL is locked in and stable
        if (!osc->OSCCON.bits.LOCK) return(0);    // if incorrect/not valid, return error 
        
        // Check PLL divider N1 for valid value
        vbuf = (osc->CLKDIV.bits.PLLPRE & 0x000F);
        if((vbuf > 8) || (vbuf == 0)) return (0);  // if incorrect/not valid, return error
        freq /= vbuf;   // Divide frequency by divider N1
        
        // Check PLL multiplier M
        vbuf = (osc->PLLFBD.bits.PLLFBDIV & 0x00FF);
        if((vbuf > 200) || (vbuf < 3)) return (0);  // if incorrect/not valid, return error
        freq *= vbuf; // Multiply frequency by Multiplier M

        // Capture VCO frequency
        vbuf = (osc->PLLDIV.bits.VCODIV & 0x0003);
        if(vbuf > 3) return (0);  // if incorrect/not valid, return error
        vbuf = 4-vbuf;  // Subtract value from 4 to get divider ratio
        p33c_SystemFrequencies.Fvco = (uint32_t)(freq/vbuf);   // Divide frequency by VCO divider
        
        // Check PLL divider N2 for valid value
        vbuf = (osc->PLLDIV.bits.POST1DIV & 0x0007);
        if((vbuf > 8) || (vbuf == 0)) return (0);  // if incorrect/not valid, return error
        freq /= vbuf;   // Divide frequency by divider N2

        // Check PLL divider N3 for valid value
        vbuf = (osc->PLLDIV.bits.POST2DIV & 0x0007);
        if((vbuf > 8) || (vbuf == 0)) return (0);  // if incorrect/not valid, return error
        freq /= vbuf;   // Divide frequency by divider N3
        
    }
    
    // Capture PLL output frequency
    p33c_SystemFrequencies.Fpllo = (uint32_t)freq;

    // CPU Clock Divider
    freq >>= 1;   // Divide frequency by 2
    p33c_SystemFrequencies.Fosc = (uint32_t)freq;
    
    // Peripheral Bus Divider
    freq >>= 1;   // Divide frequency by 2
    p33c_SystemFrequencies.Fp = (uint32_t)freq;

    // Reading DOZE setting
    if (osc->CLKDIV.bits.DOZEN)                   // If DOZE divider is enabled
    {
        vbuf = (osc->CLKDIV.bits.DOZE & 0x0003);  // Copy divider SFR bits
        freq >>= vbuf; // Right-shift oscillator frequency by divider bits (DOZE)
    }

    p33c_SystemFrequencies.Fcy = (uint32_t)freq;
    
    // Calculate CPU clock period
    p33c_SystemFrequencies.Tcy = 1.0/((float)p33c_SystemFrequencies.Fcy);

    // Calculate peripheral clock period
    p33c_SystemFrequencies.Tp = 1.0/((float)p33c_SystemFrequencies.Fp);

    return(1);

}

/**************************************************************************************************
 * @see p33c_fmgr.h for full documentation
 *************************************************************************************************/
int p33c_GetAuxClockFrequencies(void)
{
    int32_t freq=0;
    uint_t vbuf=0;
    volatile P33C_ACLK_CONFIG_t* aclk;
    
    // Capture SFR memory address of main oscillator register set
    aclk = p33c_Aclk_GetHandle();

    if (aclk->ACLKCON1.bits.APLLEN) {  // APLL is enabled...
    
        // Select input frequency
        if(aclk->ACLKCON1.bits.FRCSEL) { freq = p33c_SystemFrequencies.Frc; }
        else { freq = p33c_SystemFrequencies.Fpri; }
        
        // Check APLL divider N1 for valid value
        vbuf = (aclk->ACLKCON1.bits.APLLPRE & 0x000F);
        if((vbuf > 8) || (vbuf == 0)) return (0);  // if incorrect/not valid, return error
        freq /= vbuf;   // Divide frequency by divider N1

        // Check PLL multiplier M
        vbuf = (aclk->APLLFBD1.bits.APLLFBDIV & 0x00FF);
        if((vbuf > 200) || (vbuf < 3)) return (0);  // if incorrect/not valid, return error
        freq *= vbuf; // Multiply frequency by Multiplier M

        // Capture VCO frequency
        vbuf = (aclk->APLLDIV1.bits.AVCODIV & 0x0003);
        if(vbuf > 3) return (0);  // if incorrect/not valid, return error
        vbuf = 4-vbuf;  // Subtract value from 4 to get divider ratio
        p33c_SystemFrequencies.AFvco = (uint32_t)(freq/vbuf);   // Divide frequency by VCO divider

        // Check PLL divider N2 for valid value
        vbuf = (aclk->APLLDIV1.bits.APOST1DIV & 0x0007);
        if((vbuf > 8) || (vbuf == 0)) return (0);  // if incorrect/not valid, return error
        freq /= vbuf;   // Divide frequency by divider N2

        // Check PLL divider N3 for valid value
        vbuf = (aclk->APLLDIV1.bits.APOST2DIV & 0x0007);
        if((vbuf > 8) || (vbuf == 0)) return (0);  // if incorrect/not valid, return error
        freq /= vbuf;   // Divide frequency by divider N3
        p33c_SystemFrequencies.AFpllo = freq;    // Capture auxiliary PLL output
        
    }
    else {  // APLL is disabled...
        p33c_SystemFrequencies.AFpllo = 0;    // Reset auxiliary PLL output
        p33c_SystemFrequencies.AFvco = 0;     // Reset auxiliary PLL VCO output
    }
        
    // Return 1=Success, 0=Failure
    return(1); 
    
}

/**************************************************************************************************
 * @see p33c_fmgr.h for full documentation
 *************************************************************************************************/
int p33c_UpdateSystemFrequencies(void) 
{
    int retval = 1;

    retval &= p33c_GetMainOscFrequencies();
    retval &= p33c_GetAuxClockFrequencies();

    return(retval);
}

// __________________
// end of file
