#include "stm32f401re.h"

GPIO_Conf config;

int main (void)
{
	GPIOA_CLK_EN();
	config.pinNumber = GPIO_PIN_5;
	config.mode = GPIO_MODE_OUT;
	config.oType = GPIO_OTYPE_PP;
	GPIO_Init(GPIOA, &config); 
	while(1)
	{
		GPIO_Toggle(GPIOA, GPIO_PIN_5);
		for(int i = 0; i < 100000; i++);
	}
	return 0;
}
