#include "uart_communication.h"
#include "command_parser.h"
#include <stdio.h>

#define TIMEOUT_MS 3000

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;
volatile extern int timer0_flag;
extern void setTimer0(int duration);
extern void stopTimer0(void);

typedef enum {
    IDLE,
    WAIT_OK
} CommState;

static CommState comm_state = IDLE;
static uint32_t adc_value = 0;
static char tx_buffer[32];
static int tx_len = 0;

void uart_communication_fsm(void){
    switch (comm_state) {
        case IDLE:
            if (command_flag == 1){
                command_flag = 0;
                if (command_data == RST){
                    adc_value = HAL_ADC_GetValue(&hadc1);
                    tx_len = sprintf(tx_buffer, "!ADC=%lu#\r\n", (unsigned long)adc_value);
                    HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, (uint16_t)tx_len, 1000);
                    setTimer0(3000);
                    comm_state = WAIT_OK;
                }
            }
            break;

        case WAIT_OK:
            if (command_flag == 1){
                command_flag = 0;
                if (command_data == OK){
                	stopTimer0();
                    comm_state = IDLE;
                    break;
                }
                else if (command_data == RST) {
                	HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, (uint16_t)tx_len, 1000);
                	//setTimer0(TIMEOUT_MS);
                	break;
                }
            }

            if(timer0_flag == 1){
            	HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, (uint16_t)tx_len, 1000);
            	setTimer0(3000);
            }
            break;
    }
}
