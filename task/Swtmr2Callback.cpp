#include "globalval.h"
u32 gtest2=0;
void Swtmr2_Callback(void *parameter)
{
	gtest2++;
	if(gtest2>=2)
	{
	 pgh52c0->GetAdc();
	 gtest2=0;
	}
	pgh52c0->GetUserEnergy();

}
