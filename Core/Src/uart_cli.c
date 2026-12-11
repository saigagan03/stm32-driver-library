#include<stdint.h>

#include<string.h>

#include"uart_cli.h"
#include"gpio_driver.h"
#include"systick.h"


#define CLI_BUFFER_SIZE 50

static char cli_buffer[CLI_BUFFER_SIZE];

static uint8_t cli_index=0;

static uint8_t cli_overflow=0;

static uint8_t last_was_cr=0;





void CLI_ProcessChar(char ch,UART_Handle_t* huart){
	uint8_t n=CLI_BUFFER_SIZE;
	if(ch=='\n'&& last_was_cr){
		last_was_cr=0;
		return;

	}
	last_was_cr=0;
	if(ch=='\r' || ch=='\n'){
	   if(cli_overflow){
		  UART_SendString(huart,"\r\nCommand too long\r\n",1000);
		}
	   else if(cli_index>0){
		   cli_buffer[cli_index]='\0';
		   CLI_ParseCommand(cli_buffer,huart);


	   }
	   cli_index=0;
	   cli_overflow=0;
	   if(ch=='\r'){
		   last_was_cr=1;
	   }
	   return;

	}


	if(ch == '\b' || ch == 0x7F){
	  if(cli_index > 0){
		 cli_index--;
		UART_SendString(huart, " \b", 1000);
		    }
	  return;

		}
	if(cli_overflow){
		return;
	}

	if(cli_index<n-1){
		cli_buffer[cli_index]=ch;
		cli_index++;
	}
	else{
		cli_overflow=1;
	}

}

void CLI_ParseCommand(char*cmd,UART_Handle_t* huart){
	 if(strcmp(cmd,"led_on")==0){
		UART_SendString(huart,"\r\nLED ON command received\r\n",1000);
		GPIO_WritePin(GPIOA,GPIO_PIN_5,1);
	 }
	 else if(strcmp(cmd,"led_off")==0){
		 UART_SendString(huart,"\r\nLED OFF command received\r\n",1000);
		 GPIO_WritePin(GPIOA,GPIO_PIN_5,0);
		}
	 else if(strcmp(cmd,"help")==0){
		 UART_SendString(huart,"\r\nDisplay Commands\r\nled_on\r\nled_off\r\nhelp\r\n",1000);
			 }
	 else if(strcmp(cmd,"toggle")==0){
		 UART_SendString(huart,"\r\nToggle command received\r\n",1000);
		 GPIO_TogglePin(GPIOA,GPIO_PIN_5);
	 }
	 else if(strcmp(cmd,"blink")==0){
		 UART_SendString(huart,"\r\nBlink command received\r\n",1000);
		 while(1){
			 GPIO_TogglePin(GPIOA,GPIO_PIN_5);
			 HAL_Delay(100);
		 }
	 }


	 else{
		 UART_SendString(huart,"\r\nInvalid Command\r\n",1000);
			   }
}








