#ifndef INC_PARSER_H_
#define INC_PARSER_H_

#include "main.h"
#include <stdint.h>

#define MAX_BUFFER_SIZE 30

typedef enum {
    CMD_NONE = 0,
    RST,
    OK
} CommandType;

extern uint8_t temp;
extern uint8_t buffer[MAX_BUFFER_SIZE];
volatile extern uint8_t index_buffer;
volatile extern uint8_t buffer_flag;

extern uint8_t command_flag;
extern CommandType command_data;

void command_parser_fsm(void);

#endif
