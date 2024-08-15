#include "globalval.h"
u8 connetstatus=0;
void Net_Task(void * pvParameters)
{ static u8 ch=0;
	u8 ret;
    while(1)
	{ 

		if(ptcp->checkConnet())
		{
		  ptcp->OnTick(ipPort, &ptcp->m_rxinfo);
			 connetstatus=1;
			
		}
		else
		{
			 connetstatus=0;
		}
		
	   vTaskDelay(200 / portTICK_RATE_MS);
	}

}
