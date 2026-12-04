#include "command_parser.h"
#include <string.h>

#define MAX_CMD_LEN 10

uint8_t command_flag = 0;
CommandType command_data = CMD_NONE;

typedef enum {
    WAIT,
    READ_DATA
} ParserState;

static ParserState parser_state = WAIT;
static uint8_t read_index = 0;
static char cmd_str[MAX_CMD_LEN];
static uint8_t cmd_idx = 0;

void command_parser_fsm(void){
    while (read_index != index_buffer && command_flag == 0){
        uint8_t ch = buffer[read_index++];
        if (read_index >= MAX_BUFFER_SIZE) read_index = 0;

        switch (parser_state) {
            case WAIT:
                if (ch == '!') {
                    cmd_idx = 0;
                    parser_state = READ_DATA;
                }
                break;

            case READ_DATA:
                if (ch == '#'){
                    cmd_str[cmd_idx] = '\0';
                    if (strcmp(cmd_str, "RST") == 0){
                        command_data = RST;
                        command_flag = 1;
                    }
                    else if (strcmp(cmd_str, "OK") == 0){
                        command_data = OK;
                        command_flag = 1;
                    }
                    parser_state = WAIT;
                }
                else if (ch == '!') cmd_idx = 0;
                else{
                    if (cmd_idx < MAX_CMD_LEN - 1) cmd_str[cmd_idx++] = (char)ch;
                    else parser_state = WAIT;
                }
                break;
        }
    }
}
