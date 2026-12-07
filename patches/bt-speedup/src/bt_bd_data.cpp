#include <twu_transport.h>

namespace {

const int BD_DATA_LMP_FEATURES = 3 + 14;
const UINT8 LMP_FEATURES_0_ROLE_SWITCH = 0x20;
const UINT8 LMP_FEATURES_1_PARK = 0x01;
const UINT8 LMP_FEATURES_3_EDR_ACL_2M = 0x02;
const UINT8 LMP_FEATURES_4_EDR_3_SLOT = 0x80;
const UINT8 LMP_FEATURES_5_EDR_5_SLOT = 0x01;
const int BD_DATA_UART_BAUDRATE = 3 + 36;
const UINT8 UART_BAUDRATE_1843200 = 0x08;

const UINT16 TWU_SEND_COMMAND = 0x100;
const UINT8 CREATE_CONNECTION[] = {0x05, 0x04, 0x0d};
const int CREATE_CONNECTION_ALLOW_ROLE_SWITCH = 3 + 12;

}

extern "C" {

void bt_read_bd_data_command(UINT8 *command) {
	twu_read_bd_data_command(command);
	UINT8 *features = command + BD_DATA_LMP_FEATURES;
	features[0] &= ~LMP_FEATURES_0_ROLE_SWITCH;
	features[1] &= ~LMP_FEATURES_1_PARK;
	features[3] |= LMP_FEATURES_3_EDR_ACL_2M;
	features[4] |= LMP_FEATURES_4_EDR_3_SLOT;
	features[5] |= LMP_FEATURES_5_EDR_5_SLOT;
	command[BD_DATA_UART_BAUDRATE] = UART_BAUDRATE_1843200;
}

INT bt_handle_twu_message(TwuMessage *message) {
	UINT8 *command = message->command;
	if (message->type == TWU_SEND_COMMAND && command[0] == CREATE_CONNECTION[0] && command[1] == CREATE_CONNECTION[1] &&
			command[2] == CREATE_CONNECTION[2])
		command[CREATE_CONNECTION_ALLOW_ROLE_SWITCH] = 0;
	return twu_handle_message(message);
}

}
