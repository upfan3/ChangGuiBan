#include "globalval.h"
extern u8 netdatbuf[2048];

//recv code
#define  PACK_LENTH  4 //包数据长度
#define  ADRR_FLAG   6  //单无标识
#define  FUNTION_CODE 7 //功能码
#define  START_REG 8  //起始寄存器
#define  REG_COUNT 10 //读取寄存器数目

//send code
#define  ERR_CODE  8 //错误码
#define  DATA_LEN  8 //数据字节长度
#define  DATA_START 9//数据起始位


//————————————————————————————————
//大小端格式转换
//------------------------------------------------------------
u16 LittleToBig(u16 dat,u8 single=0)
{ u8 sdat[2]={0,0};
    if(single==0)
		{
	    sdat[0]=dat>>8;
		}
	   sdat[1]=(u8)dat;
	
	return *((u16 *)&sdat[0]);
}
//————————————————————————————————
//读取modbus 寄存器中的数据
//------------------------------------------------------------
u16 ModbusGetData( u8 * pdat)
{
	   return ((pdat[0]<<8)| pdat[1]);
}

//————————————————————————————————
//读取 功能码 3 4数据返回
//gdat ：数据首地址
//pdat ：请求数据地址 
//plen ：包长度指针 用以返回包长
//max_count ：可访问的最大寄存器数目
//single    ：默认 0 按双字节处理，1 按单字节处理
//------------------------------------------------------------
u8 *SetModbusData(u16 *gdat,u8*pdat,u16 *plen,u16 max_count,u8 single=0)
{
	
	 u16 datlen=0;//数据长度
	

	u16  getDataStarReg=ModbusGetData(&pdat[START_REG]);//起始寄存器
	u16  getDataCount=ModbusGetData(&pdat[REG_COUNT]);//读取寄存器数目
	
	

	  for(u8 i=0;i<8;i++)    //复制 ModbusTCP头+单元标识+功能码到发送缓冲区
		{
	    netdatbuf[i]=pdat[i];
		}
		

		u16 maxaddr=(s16)(getDataStarReg+getDataCount-1);//计器最大存器
	  if(maxaddr>=max_count) //请求寄存器不在范围内,有效寄存器地址范围是0~max_count-1
		{

			*((u16 *)&netdatbuf[PACK_LENTH])=LittleToBig(3);     //报文数据长度固定为3
			netdatbuf[FUNTION_CODE]=netdatbuf[FUNTION_CODE]|0x80;//加上错误标识
		  netdatbuf[ERR_CODE]=2;                               //错误码
			 *plen=9;                                            //包总长为9
			return netdatbuf;
		}
		
		datlen=getDataCount*2+3;//计算新的报文数据长度
		*((u16 *)&netdatbuf[PACK_LENTH])=LittleToBig(datlen);
		
	  netdatbuf[DATA_LEN]=getDataCount*2;//数据字节长度
		
		u8 *pdat8=NULL;
	
	  if(single==1)
		{
			  pdat8=(u8 *)gdat;
		}
		
		
	  for(u16 i=0;i<getDataCount;i++)
		{
			  if(single==0)
				{
			     *((u16 *)&netdatbuf[DATA_START]+i)=LittleToBig(gdat[getDataStarReg+i]);
				}
				else if(single==1)
				{
					*((u16 *)&netdatbuf[DATA_START]+i)=LittleToBig(pdat8[getDataStarReg+i]);
				}
		}
	   *plen=6+datlen;
	  return  netdatbuf;
}
//————————————————————————————————
//读取 功能码 3 4数据返回
//gdat ：数据首地址  无效
//pdat ：请求数据地址
//plen ：包长度指针 用以返回包长
//max_count ：可访问的最大寄存器数目
//module_type:模块类型    ACDC  DCDC
//------------------------------------------------------------
u8 *SetModbusModuleData(u16 *gdat,u8*pdat,u16 *plen,u16 max_count ,u8 module_type)
{
	 u16 datlen=0;//数据长度
	

	u16  getDataStarReg=ModbusGetData(&pdat[START_REG]);//起始寄存器
	u16  getDataCount=ModbusGetData(&pdat[REG_COUNT]);//读取寄存器数目
	
	

	  for(u8 j=0;j<8;j++)    //复制 ModbusTCP头+单元标识+功能码到发送缓冲区
		{
	    netdatbuf[j]=pdat[j];
		}
		

		u16 maxaddr=(s16)(getDataStarReg+getDataCount-1);//计器最大存器
	  if((maxaddr>=max_count)||(getDataStarReg%5!=0)||(getDataCount%5!=0)||(getDataCount>150)) //请求寄存器不在范围内,有效寄存器地址范围是0~max_count-1
		{

			*((u16 *)&netdatbuf[PACK_LENTH])=LittleToBig(3);     //报文数据长度固定为3
			netdatbuf[FUNTION_CODE]=netdatbuf[FUNTION_CODE]|0x80;//加上错误标识
		  netdatbuf[ERR_CODE]=2;                               //错误码
			 *plen=9;                                            //包总长为9
			return netdatbuf;
		}
		
			datlen=getDataCount*2+3;//计算新的报文数据长度
		*((u16 *)&netdatbuf[PACK_LENTH])=LittleToBig(datlen);
		
	  netdatbuf[DATA_LEN]=getDataCount*2;//数据字节长度
		
		
		u8 moduleStart=0;
		u8 moduleCount=0;
		u8  *moduletype=((u8*)pModuledata->GetDataAddr(MODULETYPE));
		u8 i=0;
			  for(i=0;i<ModuleOnlineMessage[2];i++)
				{
					    if((moduletype[i]==module_type)||(moduletype[i]==(u8)(~module_type)))
							{
								 moduleStart++;
								 if(moduleStart>=((getDataStarReg/5)+1))//从起寄存器位置开始写数据
								 {
										 gdat=((u16 *)pModuledata->GetDataAddr(VOLTAGE_AC));
									 *((u16 *)&netdatbuf[DATA_START]+moduleCount*5+0)=LittleToBig(gdat[i]);
										 gdat=((u16 *)pModuledata->GetDataAddr(CURRENT_AC));
									 *((u16 *)&netdatbuf[DATA_START]+moduleCount*5+1)=LittleToBig(gdat[i]/10);
										 gdat=((u16 *)pModuledata->GetDataAddr(VOLTAGE));
									 *((u16 *)&netdatbuf[DATA_START]+moduleCount*5+2)=LittleToBig(gdat[i]);
										 gdat=((u16 *)pModuledata->GetDataAddr(CURRENT));
									 *((u16 *)&netdatbuf[DATA_START]+moduleCount*5+3)=LittleToBig(gdat[i]);
										 gdat=((u16 *)pModuledata->GetDataAddr(TEMP));
									 *((u16 *)&netdatbuf[DATA_START]+moduleCount*5+4)=LittleToBig(gdat[i]);
									 moduleCount++;
								 }
								 
								
								if(moduleCount==getDataCount/5)
								{
									break;
								}
							}
							
				}
				
				if((i==ModuleOnlineMessage[2])&&(moduleCount==0))
				{
					*((u16 *)&netdatbuf[PACK_LENTH])=LittleToBig(3);     //报文数据长度固定为3
						netdatbuf[FUNTION_CODE]=netdatbuf[FUNTION_CODE]|0x80;//加上错误标识
						netdatbuf[ERR_CODE]=4;                               //错误码
						 *plen=9;                                            //包总长为9
						return netdatbuf;
				}
				else
				{
					   for(i=moduleCount;i<getDataCount/5;i++)//把剩余未找到模块的数据位置清零
						{
							    *((u16 *)&netdatbuf[DATA_START]+i*5+0)=0;
							    *((u16 *)&netdatbuf[DATA_START]+i*5+1)=0;
							    *((u16 *)&netdatbuf[DATA_START]+i*5+2)=0;
							    *((u16 *)&netdatbuf[DATA_START]+i*5+3)=0;
							    *((u16 *)&netdatbuf[DATA_START]+i*5+4)=0;
						}
					
					
					
				}
				
	  *plen=6+datlen;
	  return  netdatbuf;   
			     
			
			
		
		
		
		
		
		
}



//------------------------------------------------------------
//Modbus 写数据
//fun ：功能码
//-------------------------------------------------------------
 void GetDataFromModbus(u16 *gdat,u8*pdat,u16 *plen,u16 max_count,u8 single=0)
{


	u16  getDataStarReg=ModbusGetData(&pdat[START_REG]);//起始寄存器
	u16  valData=ModbusGetData(&pdat[REG_COUNT]);//获取数据
	     if(getDataStarReg>=max_count)
				 {

						*((u16 *)&netdatbuf[PACK_LENTH])=LittleToBig(3);     //报文数据长度固定为3
						netdatbuf[FUNTION_CODE]=netdatbuf[FUNTION_CODE]|0x80;//加上错误标识
						netdatbuf[ERR_CODE]=2;                               //错误码
						 *plen=9;                                            //包总长为9
						
					}
				 
			u8 *pdat8=NULL;
	
			if(single==1)//设置单字节
			{
					pdat8=(u8 *)gdat;
				
				  pdat8[getDataStarReg]=(u8)valData;
				
				  pgh52c0->savePara(&pdat8[getDataStarReg]);
			}
      else//设置双字节
      {
				  gdat[getDataStarReg]=valData;
				
				  pgh52c0->savePara(&gdat[getDataStarReg]);
			}				
				
   
					
					
}


//————————————————————————————————
//读取 Modbus 数据包解释
//------------------------------------------------------------
u8 * ModbusDulewithData(u8 *pdat,u16 *plen)
{
	u16 datlen=ModbusGetData(&pdat[PACK_LENTH]);//数据长度
	u8  Naddr=pdat[ADRR_FLAG]; //单元标识
	u8  FuntionCode=pdat[FUNTION_CODE];//功能码
	
	u16  getDataStarReg=ModbusGetData(&pdat[START_REG]);//起始寄存器
	u16  getDataCount=ModbusGetData(&pdat[REG_COUNT]);//读取寄存器数目
	 u8 *psend=NULL; 
	
	    if(datlen>0)//长度
			{
				
				   if(Naddr==1)//单元标识
					 {
						   if(FuntionCode==1)
							 {
							 }
							 else if(FuntionCode==2)
							 {
							 }
							 else if(FuntionCode==3)//读保持寄存器，读参数
							 {
								   if(getDataStarReg<30)//22个寄存器有效 单字节参数
										{
											  psend=SetModbusData((u16 *)&gAutoBootEnable,pdat,plen,22,1);
										}
										else if((getDataStarReg>=30)&&(getDataStarReg<100))//52个寄存器有效 单字节参数
										{
											   getDataStarReg=getDataStarReg-30;
											    *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											     psend=SetModbusData((u16 *)&gSetfloatV,pdat,plen,52);
											
										}
										else if((getDataStarReg>=100)&&(getDataStarReg<170))// 70个寄存器 65个寄存器有效，错峰时段
										{
											  getDataStarReg=getDataStarReg-100;
											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											     psend=SetModbusData((u16 *)&gsPeakTimeInteval,pdat,plen,65);
										}
										else if((getDataStarReg>=170)&&(getDataStarReg<200))//模块 30个寄存器 错峰类型
										{
											  getDataStarReg=getDataStarReg-170;
											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											     psend=SetModbusData((u16 *)&gSpeakFlag,pdat,plen,30,1);
										}
										else if((getDataStarReg>=200)&&(getDataStarReg<240))//模块 30个寄存器 下电控制参数0，1（定时，免责）
										{
											  getDataStarReg=getDataStarReg-200;
											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											     psend=SetModbusData((u16 *)&gDcParam0,pdat,plen,40);
										}

										else if((getDataStarReg>=240)&&(getDataStarReg<270))//模块 30个寄存器  下电控制参数2（定时，免责）
										{
											  getDataStarReg=getDataStarReg-240;
											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											     psend=SetModbusData((u16 *)&gDcParam2,pdat,plen,30,1);
										}

										
										
										
							 }
							 else if(FuntionCode==4)//l输入寄存器，读实时数据
							 {
								 
								    if(getDataStarReg<30)// 直流瓶 //100个寄器
										{
											  psend=SetModbusData((u16 *)gpSysData,pdat,plen,24);
										}
										else if((getDataStarReg>=30)&&(getDataStarReg<40))//模块 10个寄存器 告警内容
										{
												getDataStarReg=getDataStarReg-30;

											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											  
											   psend=SetModbusData((u16 *)pwarnRecored,pdat,plen,10);
											
										}
										else if((getDataStarReg>=40)&&(getDataStarReg<50))
										{   u16 tmp16[6];
											  //u32 tes1=0x12345678;
											
										    tmp16[0]=*((u16*)&gTotalOcrEnergy+1);
											  tmp16[1]=*((u16*)&gTotalOcrEnergy);
											  
											  tmp16[2]=*((u16*)&gDayOcrEnergy+1);
											  tmp16[3]=*((u16*)&gDayOcrEnergy);
											
											  tmp16[4]=*((u16*)&gMonOcrEnergy+1);
											  tmp16[5]=*((u16*)&gMonOcrEnergy);
											
											
											  getDataStarReg=getDataStarReg-40;
											  *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											
											 psend=SetModbusData(tmp16,pdat,plen,30);
										}
										else if((getDataStarReg>=100)&&(getDataStarReg<130))//模块 30个寄存器 模块类型
										{
												getDataStarReg=getDataStarReg-100;

											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											
											   u8 *pvdat=((u8 *)pModuledata->GetDataAddr(MODULETYPE));//
											   psend=SetModbusData((u16 *)pvdat,pdat,plen,30,1);
											
										}
										else if((getDataStarReg>=130)&&(getDataStarReg<160))//电池 30个寄器 模块电流
										{
											 	getDataStarReg=getDataStarReg-130;

											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											   u16 *pvdat=((u16 *)pModuledata->GetDataAddr(CURRENT));//
											    psend=SetModbusData(pvdat,pdat,plen,30);
										}
										else if((getDataStarReg>=160)&&(getDataStarReg<190))//电池 30个寄器 模块输入电压
										{
											 	getDataStarReg=getDataStarReg-160;

											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											   u16 *pvdat=((u16 *)pModuledata->GetDataAddr(VOLTAGE_AC));//
											    psend=SetModbusData(pvdat,pdat,plen,30);
										}
										else if((getDataStarReg>=190)&&(getDataStarReg<220))//电池 30个寄器 物理地址
										{
											  getDataStarReg=getDataStarReg-190;

											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											   u8 *pvdat=((u8 *)pModuledata->GetDataAddr(PHASEPOSITION));//
											    psend=SetModbusData((u16 *)pvdat,pdat,plen,30,1);
										}
										
										
							      else if((getDataStarReg>=220)&&(getDataStarReg<370))//整流模块数据
										{
											
											           getDataStarReg=getDataStarReg-220;

											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											  
											          psend=SetModbusModuleData(NULL,pdat,plen,150,ACDC);
										 }
										 else if((getDataStarReg>=370)&&(getDataStarReg<520))//光伏模块数据
										{
											        getDataStarReg=getDataStarReg-370;

											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											  
											          psend=SetModbusModuleData(NULL,pdat,plen,150,DCDC);
										 }
							 
							 
							 
							 
							 }
							 else if(FuntionCode==5)
							 {
							 }
							 else if(FuntionCode==6)//写保持寄存器，设置参数
							 {    
								    	     

     								 for(u8 i=0;i<12;i++)    //复制成功返回的内容
											{
												netdatbuf[i]=pdat[i];
											}
														
	                    *plen=12;
								      psend=netdatbuf;
								 
								 
								    if(getDataStarReg<30)//22个寄存器有效 单字节参数
										{
											  GetDataFromModbus((u16 *)&gAutoBootEnable,pdat,plen,22,1);
										}
									  else if((getDataStarReg>=30)&&(getDataStarReg<100))//52个寄存器有效 单字节参数
										{
											   getDataStarReg=getDataStarReg-30;
											    *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											    GetDataFromModbus((u16 *)&gSetfloatV,pdat,plen,22);

											
										}
										else if((getDataStarReg>=200)&&(getDataStarReg<240))//模块 30个寄存器 下电控制参数0，1
										{
											  getDataStarReg=getDataStarReg-200;
											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											    GetDataFromModbus((u16 *)&gDcParam0,pdat,plen,40);
										}

										else if((getDataStarReg>=240)&&(getDataStarReg<270))//模块 30个寄存器  下电控制参数2（定时）
										{
											  getDataStarReg=getDataStarReg-240;
											   *((u16 *)&pdat[START_REG])=LittleToBig(getDataStarReg);//更新起始地址
											   GetDataFromModbus((u16 *)&gDcParam2,pdat,plen,40,1);
										}
										
								
										
							 }
							 else if(FuntionCode==15)
							 {
							 }
							 else if(FuntionCode==16)
							 {
							 }
					 }
			}
	
	return psend;
}
