#pragma once
#include <TwuMessage.h>

extern "C" {
BOOLEAN twu_read_bd_data_command(UINT8 *command);
INT twu_handle_message(TwuMessage *message);
}
