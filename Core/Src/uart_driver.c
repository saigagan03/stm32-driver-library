#include "uart_driver.h"
#include "gpio_driver.h"
#include "rcc_driver.h"
#include"systick.h"


void UART_Init(UART_Handle_t*huart){
	 /* Enable UART Peripheral Clock */
	if(huart->Instance==USART2){
	RCC->APB1ENR |=(1<<17);
	/* Configure GPIO Pins */

	GPIO_AFInit(GPIOA,GPIO_PIN_2,7);
	GPIO_AFInit(GPIOA,GPIO_PIN_3,7);
	}

	    /* Configure Baud Rate */
	uint32_t pclk;
//	uint32_t usartdiv;
	pclk=RCC_GetPCLK1Freq();


//	usartdiv = (pclk + (huart->Init.Baudrate/2)) / huart->Init.Baudrate;
//
//	huart->Instance->BRR = usartdiv;
	float divider;
	uint32_t mantissa;
	uint32_t fraction;

	pclk=RCC_GetPCLK1Freq();
	if(huart->Init.Oversampling==UART_OVERSAMPLING_16){
		divider=(float)pclk/(16*huart->Init.Baudrate);
	}
	else if(huart->Init.Oversampling==UART_OVERSAMPLING_8){
		divider=(float)pclk/(8*huart->Init.Baudrate);
	}

	mantissa=(uint32_t)divider;
	fraction=(uint32_t)((divider-mantissa)*16+0.5f);

	huart->Instance->BRR=((mantissa<<4)|fraction);
	/* Configure Word Length */

	if(huart->Init.Wordlength==UART_WORDLENGTH_8B){
		huart->Instance->CR1 &= ~(1<<12);
	}
	else if(huart->Init.Wordlength==UART_WORDLENGTH_9B){
		huart->Instance->CR1 |= (1<<12);
	}
	/* Configure Parity */

	if(huart->Init.Parity==UART_PARITY_NONE){
		huart->Instance->CR1 &= ~(1<<10);
	}
	else if(huart->Init.Parity==UART_PARITY_EVEN){
		huart->Instance->CR1 &= ~(3<<9);
		huart->Instance->CR1 |=(1<<10);
	}
	else if(huart->Init.Parity==UART_PARITY_ODD){
		huart->Instance->CR1 &= ~(3<<9);
		huart->Instance->CR1 |= (3<<9);
	}
	/* Configure Stop Bits */

	if(huart->Init.Stopbits==UART_STOPBITS_1){
		huart->Instance->CR2 &= ~(3<<12);
	}
	else if(huart->Init.Stopbits==UART_STOPBITS_2){
		huart->Instance->CR2 &= ~(3<<12);
		huart->Instance->CR2 |= (1<<13);
	}
	/* Enable Transmitter */
	huart->Instance->CR1 &= ~((1<<3) | (1<<2));
	if(huart->Init.Mode==UART_MODE_TX_ONLY){
		huart->Instance->CR1 |=(1<<3);
	}
	/* Enable Receiver */
	else if(huart->Init.Mode==UART_MODE_RX_ONLY){
		huart->Instance->CR1 |=(1<<2);
	}
	else if(huart->Init.Mode==UART_MODE_TX_RX){
		huart->Instance->CR1 |=(1<<3);
		huart->Instance->CR1 |=(1<<2);
	}
	/* Enable UART */
	huart->Instance->CR1 |=(1<<13);

	huart->RX_Buffer.head=0;
	huart->RX_Buffer.tail=0;
	huart->RX_Buffer.overflow=0;
	huart->RX_Buffer.error=0;
	huart->RX_Buffer.idle_detected=0;

	huart->TX_Buffer.head=0;
	huart->TX_Buffer.tail=0;
	huart->TX_Buffer.overflow;
	huart->TX_Buffer.uart_tx_complete=1;
	huart->TX_Buffer.uart_tx_buffer_available=0;
	huart->TX_Buffer.uart_tx_complete_notification=1;
	huart->TX_Buffer.uart_tx_all_data_queued=0;

}

UART_Status UART_SendChar(UART_Handle_t*huart,char ch,uint32_t timeout){
	uint32_t start=system_ms;
	while(!(huart->Instance->SR & (1<<7))){
//		Wait until txe becomes 1
		if((system_ms-start)>=timeout){
			return UART_TIMEOUT;
		}
	}
	huart->Instance->DR=(uint8_t)ch;
	return UART_OK;

	 while(!(huart->Instance->SR & (1<<6)));

}

UART_Status UART_SendString(UART_Handle_t*huart,const char*str,uint32_t timeout){

	while(*str!='\0'){
		UART_Status status;
		status=UART_SendChar(huart,*str,timeout);
		if(status!=UART_OK){
			return UART_TIMEOUT;
		}
		str++;
	}
	uint32_t start=system_ms;
	while(!(huart->Instance->SR &(1<<6)))
	    {
	        if((system_ms-start)>=timeout)
	        {
	            return UART_TIMEOUT;
	        }
	    }
	return UART_OK;


}

UART_Status UART_ReceiveChar(UART_Handle_t*huart,char* data,uint32_t timeout){
	uint32_t start=system_ms;
	while(1){
//		Wait Until RXE becomes 1
		uint32_t status=huart->Instance->SR;
		if(status &((1<<3)|(1<<2)|(1<<1)|(1<<0))){
					uint32_t dummy=huart->Instance->DR;
					(void)dummy;
					return UART_ERROR;

		}
		else if(status & (1<<5)){
				*data=huart->Instance->DR;
				return UART_OK;
		}

		else if((system_ms-start)>=timeout){
					return UART_TIMEOUT;

				}



	}


}

UART_Status UART_ReceiveString(UART_Handle_t*huart,char*str,uint32_t timeout,uint32_t max_length){
	char data;
	uint32_t i=0;
	while(i<max_length-1){
		UART_Status sr=UART_ReceiveChar(huart,&data,timeout);
		if(sr==UART_ERROR){
			return UART_ERROR;
		}
		else if(sr==UART_TIMEOUT){
			return UART_TIMEOUT;
		}

		str[i]=data;
		i++;

		if(data=='\n' || data=='\r'){
			break;

		}


	}
	str[i]='\0';
	return UART_OK;


}
static UART_Handle_t *uart_handle;
void UART_RX_Interrupt_Init(UART_Handle_t*huart){

	if(huart->Instance==USART2){
		uart_handle=huart;
		NVIC_SetPriority(USART2_IRQn,5);

		NVIC_EnableIRQ(USART2_IRQn);

		USART2->CR1 |=(1<<5);

		USART2->CR1 |=(1<<4);
	}
}

void UART_TX_Interrupt_Init(UART_Handle_t* huart){
	if(huart==NULL){
		return;
	}
	if(huart->Instance==USART2){
		uart_handle=huart;
		NVIC_SetPriority(USART2_IRQn,5);

		NVIC_EnableIRQ(USART2_IRQn);

		USART2->CR1 &= ~(1<<7);
	}
}





void USART2_IRQHandler(void){
	UART_Handle_t* huart=uart_handle;
	uint32_t sr=huart->Instance->SR;
	if(sr &((1<<3)|(1<<2)|(1<<1)|(1<<0))){
		uint32_t dummy=huart->Instance->DR;
		(void)dummy;
		huart->RX_Buffer.error=1;
	}
	else if((sr &(1<<5))&&(huart->Instance->CR1 &(1<<5))){
		uint8_t data=(uint8_t)huart->Instance->DR;
		uint8_t next_head=((huart->RX_Buffer.head+1)%UART_RX_BUFFER_SIZE);
		if(next_head!=huart->RX_Buffer.tail){
			huart->RX_Buffer.uart_rx_buffer[huart->RX_Buffer.head]=data;
			huart->RX_Buffer.head=next_head;
		}
		else{
			huart->RX_Buffer.overflow=1;
		}

	}
	if((sr &(1<<4)) &&(huart->Instance->CR1 &(1<<4))){
		if(!(sr &(1<<5))){
			uint32_t dummy=huart->Instance->DR;
			(void)dummy;
		}
		huart->RX_Buffer.idle_detected=1;
	}
	if((sr & (1<<7))&&(huart->Instance->CR1 &(1<<7))){

		if(huart->TX_Buffer.head!=huart->TX_Buffer.tail){
			huart->Instance->DR=huart->TX_Buffer.uart_tx_buffer[huart->TX_Buffer.tail];
			huart->TX_Buffer.tail=(huart->TX_Buffer.tail+1)%UART_TX_BUFFER_SIZE;
		}
		else{
			huart->Instance->CR1 &= ~(1<<7);

			huart->TX_Buffer.uart_tx_buffer_available=1;

		}


	}

	if((sr &(1<<6))&&(huart->Instance->CR1 &(1<<6))){
		huart->Instance->CR1 &= ~(1<<6);
		huart->TX_Buffer.uart_tx_complete=1;
		huart->TX_Buffer.uart_tx_complete_notification=1;

	}
}
uint8_t UART_GetRxOverflowStatus(UART_Handle_t*huart)
{
    if(huart->RX_Buffer.overflow)
    {
        huart->RX_Buffer.overflow = 0;
        return 1;
    }

    return 0;
}

UART_Status UART_GetReceivedChar(UART_Handle_t*huart,char *data){

	if(data==NULL){
		return UART_ERROR;
	}

	else if(huart->RX_Buffer.error==1){
		huart->RX_Buffer.error=0;
		return UART_ERROR;


	}
	else if(huart->RX_Buffer.tail==huart->RX_Buffer.head){
		return UART_NO_DATA;
	}
	*data=(char)huart->RX_Buffer.uart_rx_buffer[huart->RX_Buffer.tail];
	huart->RX_Buffer.tail=(huart->RX_Buffer.tail+1)%UART_RX_BUFFER_SIZE;
	return UART_OK;

}
UART_Status UART_Transmit_IT(UART_Handle_t* huart,uint8_t *data,uint16_t length,uint16_t *bytes_queued){
	if(huart==NULL || data==NULL || bytes_queued==NULL){
		return UART_ERROR;
	}
	*bytes_queued=0;
	uint16_t bytes_to_copy;

	uint16_t buffer_len;
	if(length==0){
		return UART_OK;
	}
	buffer_len=(UART_TX_BUFFER_SIZE-huart->TX_Buffer.head+huart->TX_Buffer.tail-1)%UART_TX_BUFFER_SIZE;
	if(length>buffer_len){
		bytes_to_copy=buffer_len;
	}
	else{
		bytes_to_copy=length;
	}
	*bytes_queued=bytes_to_copy;
	if(bytes_to_copy==0){
		return UART_BUFFER_FULL;
	}
	for(uint8_t i=0;i<bytes_to_copy;i++){
		uint8_t next_head=((huart->TX_Buffer.head+1)%UART_TX_BUFFER_SIZE);

		if(next_head!=huart->TX_Buffer.tail){
			huart->TX_Buffer.uart_tx_buffer[huart->TX_Buffer.head]=data[i];
			huart->TX_Buffer.head=next_head;

		}
		else{
				huart->TX_Buffer.overflow=1;
			}
	}

	huart->TX_Buffer.uart_tx_complete=0;
	huart->Instance->CR1 &= ~(1<<6);
	huart->Instance->SR &= ~(1<<6);
	huart->Instance->CR1 |=(1<<7);
	if(bytes_to_copy<length){
		return UART_PARTIAL;
	}
	return UART_OK;
}

void UART_Register_Tx_BufferCallback(UART_Handle_t *huart,void(*callback)(UART_Handle_t*)){
	if(huart==NULL){
		return;
	}
	huart->TxBufferAvailableCallback=callback;
}

uint8_t UART_GetTxBufferAvailability(UART_Handle_t* huart){
	if(huart->TX_Buffer.uart_tx_buffer_available){
		huart->TX_Buffer.uart_tx_buffer_available=0;
		return 1;
	}
	return 0;
}

void UART_Tx_Complete_Callback(UART_Handle_t *huart,void(*callback)(UART_Handle_t*)){
	if(huart==NULL){
		return;

	}
	huart->TxCompleteCallback=callback;

}

uint8_t UART_GetTxComplete(UART_Handle_t*huart){
	if(huart->TX_Buffer.uart_tx_complete_notification){
		huart->TX_Buffer.uart_tx_complete_notification=0;
		return 1;
	}
	return 0;
}

uint8_t UART_GetIdleStatus(UART_Handle_t* huart){
	if(huart==NULL){
		return 0;
	}
	if(huart->RX_Buffer.idle_detected){
		huart->RX_Buffer.idle_detected=0;
		return 1;
	}
	return 0;
}



