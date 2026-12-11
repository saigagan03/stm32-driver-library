/*
 * uart_driver.h
 *
 *  Created on: 02-Aug-2026
 *      Author: Lenovo
 */

#ifndef INC_UART_DRIVER_H_
#define INC_UART_DRIVER_H_
#include<stdint.h>
#include "stm32f446xx.h"

#define UART_MODE_TX_ONLY 0
#define UART_MODE_RX_ONLY 1
#define UART_MODE_TX_RX   2

#define UART_WORDLENGTH_8B 0
#define UART_WORDLENGTH_9B 1

#define UART_PARITY_NONE 0
#define UART_PARITY_EVEN 1
#define UART_PARITY_ODD 2

#define UART_STOPBITS_1 0
#define UART_STOPBITS_2 1

#define UART_OVERSAMPLING_16 0
#define UART_OVERSAMPLING_8  1

#define UART_RX_BUFFER_SIZE 8
#define UART_TX_BUFFER_SIZE 8

typedef struct{

	uint32_t Baudrate;
	uint32_t Mode;
	uint32_t Parity;
	uint32_t Stopbits;
	uint32_t Wordlength;
	uint32_t Oversampling;
}UART_Config_t;

typedef struct{
	uint8_t uart_rx_buffer[UART_RX_BUFFER_SIZE];
	volatile uint8_t head;
	volatile uint8_t tail;
	volatile uint8_t overflow;
	volatile uint8_t error;
	volatile uint8_t idle_detected;
}UART_RX_Buffer_t;
typedef struct{
	uint8_t uart_tx_buffer[UART_TX_BUFFER_SIZE];
	volatile uint8_t head;
	volatile uint8_t tail;
	volatile uint8_t overflow;

	volatile uint8_t uart_tx_complete;
	volatile uint8_t uart_tx_buffer_available;
	volatile uint8_t uart_tx_complete_notification;
	volatile uint8_t uart_tx_all_data_queued;
}UART_TX_Buffer_t;

typedef struct UART_Handle{
	USART_TypeDef* Instance;
	UART_Config_t Init;
	UART_RX_Buffer_t RX_Buffer;
	UART_TX_Buffer_t TX_Buffer;
	void(*TxBufferAvailableCallback)(struct UART_Handle*huart);
	void(*TxCompleteCallback)(struct UART_Handle* huart);
}UART_Handle_t;

typedef enum{
    UART_OK,
    UART_TIMEOUT,
    UART_ERROR,
	UART_NO_DATA,
	UART_BUFFER_FULL,
	UART_PARTIAL,

}UART_Status;

void UART_Init(UART_Handle_t*huart);

UART_Status UART_SendChar(UART_Handle_t*huart,char ch,uint32_t timeout);

UART_Status UART_SendString(UART_Handle_t*huart,const char*str,uint32_t timeout);

UART_Status UART_ReceiveChar(UART_Handle_t*huart,char* data,uint32_t timeout);

UART_Status UART_ReceiveString(UART_Handle_t*huart,char*str,uint32_t timeout,uint32_t max_length);

void UART_RX_Interrupt_Init(UART_Handle_t*huart);

void UART_TX_Interrupt_Init(UART_Handle_t* huart);

void USART2_IRQHandler(void);

UART_Status UART_GetReceivedChar(UART_Handle_t*huart,char *data);

uint8_t UART_GetRxOverflowStatus(UART_Handle_t*huart);

UART_Status UART_Transmit_IT(UART_Handle_t* huart,uint8_t* data,uint16_t length,uint16_t *bytes_queued);

void UART_Register_Tx_BufferCallback(UART_Handle_t *huart,void(*callback)(UART_Handle_t*));


uint8_t UART_GetTxBufferAvailability(UART_Handle_t* huart);

void UART_Tx_Complete_Callback(UART_Handle_t *huart,void(*callback)(UART_Handle_t*));

uint8_t UART_GetTxComplete(UART_Handle_t*huart);

uint8_t UART_GetIdleStatus(UART_Handle_t* huart);





#endif /* INC_UART_DRIVER_H_ */
