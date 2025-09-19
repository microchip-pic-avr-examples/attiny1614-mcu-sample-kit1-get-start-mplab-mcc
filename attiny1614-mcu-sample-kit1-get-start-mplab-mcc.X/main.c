 /*
 * MAIN Generated Driver File
 * 
 * @file main.c
 * 
 * @defgroup main MAIN
 * 
 * @brief This is the generated driver implementation file for the MAIN driver.
 *
 * @version MAIN Driver Version 1.0.2
 *
 * @version Package Version: 3.1.2
*/

/*
© [2025] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/
#include "mcc_generated_files/system/system.h"
#include <util/delay.h>

#define RTC_FREQ        1024
#define PERIOD_500MS    0.5 
#define PERIOD_1S       1 
#define PERIOD_2S       2
#define PERIOD_4S       4

#define RTC_PERIOD_S(period) ((uint16_t)(period*RTC_FREQ) - 1)

typedef enum
{
    LED_SAMPLING_RATE_500MS = 0,
    LED_SAMPLING_RATE_1S = 1,
    LED_SAMPLING_RATE_2S = 2,
    LED_SAMPLING_RATE_4S = 3,
} LED_SAMPLING_RATE;

static LED_SAMPLING_RATE ledSampleRate = LED_SAMPLING_RATE_500MS;
static const char timeouts[4][20] = {"500 milliSeconds", "1 Second",  "2 Seconds",  "4 Seconds"};
static volatile bool changeLedSamplingRate = false;
static volatile bool buttonFlag = false;
/*
    Main application
*/
void RTC_CallbackHandler()
{
    LED_Toggle();
}
void TCA_CallbackHandler()
{
    TCA0_Stop();
    if(~Button_GetValue() & (0x01<<7))
    {
        changeLedSamplingRate = true;
    }
}

void Button_CallbackHandler()
{
    TCA0_CounterSet(0);
    TCA0_Start();
}

int main(void)
{
    SYSTEM_Initialize();
    printf("Toggling LED at 500 milliseconds rate \r\n");
    Button_SetInterruptHandler(Button_CallbackHandler);
    RTC_SetOVFIsrCallback(RTC_CallbackHandler);
    TCA0_OverflowCallbackRegister(TCA_CallbackHandler);
    while(1)
    {
        if(changeLedSamplingRate == true)
        {
            cli();
            changeLedSamplingRate = false;
            sei();
            if(ledSampleRate == LED_SAMPLING_RATE_500MS)
            {
                ledSampleRate = LED_SAMPLING_RATE_1S;
                RTC_WritePeriod(RTC_PERIOD_S(PERIOD_1S));
            }
            else if(ledSampleRate == LED_SAMPLING_RATE_1S)
            {
                ledSampleRate = LED_SAMPLING_RATE_2S;
                RTC_WritePeriod(RTC_PERIOD_S(PERIOD_2S));
            }
            else if(ledSampleRate == LED_SAMPLING_RATE_2S)
            {
                ledSampleRate = LED_SAMPLING_RATE_4S;
                RTC_WritePeriod(RTC_PERIOD_S(PERIOD_4S));
            }
            else if(ledSampleRate == LED_SAMPLING_RATE_4S)
            {
               ledSampleRate = LED_SAMPLING_RATE_500MS;
               RTC_WritePeriod(RTC_PERIOD_S(PERIOD_500MS));
            }
            else
            {
                ;
            }
            RTC_WriteCounter(0);
            printf("LED Toggling rate is changed to %s\r\n", &timeouts[(uint8_t)ledSampleRate][0]);
            printf("Toggling LED at %s rate \r\n", &timeouts[(uint8_t)ledSampleRate][0]);
        }
        
    }
}