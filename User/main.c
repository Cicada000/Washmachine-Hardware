#include "control.h"


int main(void)
{
	
	/*NVIC中断分组*/
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);			//配置NVIC为分组2
	
	
	Systerm_Init();


	while (1)
	{
		App_Start();
	}
}

