

#ifndef INC_UART_CLI_H_
#define INC_UART_CLI_H_

#include"uart_driver.h"
void CLI_ParseCommand(char *cmd, UART_Handle_t *huart);

void CLI_ProcessChar(char ch,UART_Handle_t* huart);
void GetBlinkStatus(void);



#endif /* INC_UART_CLI_H_ */
