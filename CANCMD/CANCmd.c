#include "CAN.h"
#include "CANCmd.h"
#include <stdint.h>


void Can1CmdProcess(uint8_t id,uint8_t Command)
{
	switch(Command)
	{		
		case CAN1_CMD_MOTOR_RESET:			
		{
			printf("MOTOR_RESET,%d,%d\n",uwTick,SysTick->VAL);
//			if(Motor_ReturnToZero(id) < 0)
//			{
//				//printf("MOTOR_RESET_FAILED\r\n");
//			}
//			else
//			{
				CAN1SendMsg_ACK(CAN1_ID_M1,CAN1_CMD_MOTOR_RESET);
//			}
			Can1CmdBuf_ExecuteIndex_Inc();
			break;
		}	
		default:

			printf("UNKNOWN_CAN_CMD:%x\r\n",Command);
			CAN1SendMsg_ACK(CAN1_ID_M1 ,0x00);
			Can1CmdBuf_ExecuteIndex_Inc();
		break;
	}	
}
void Can2CmdProcess(uint8_t id,uint8_t Command)
{
	switch(Command)
	{		

	}	
}

void Can1CmdBuf_ExecuteIndex_Inc(void)
{
	if(pCan1MsgInedx->execute_index >= 2)
	{
		pCan1MsgInedx->execute_index = 0;
	}
	else pCan1MsgInedx->execute_index ++;
}
void Can2CmdBuf_ExecuteIndex_Inc(void)
{
	if(pCan2MsgInedx->execute_index >= 2)
	{
		pCan2MsgInedx->execute_index = 0;
	}
	else pCan2MsgInedx->execute_index ++;
}
