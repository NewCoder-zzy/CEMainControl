#ifndef __CANCMD_H__
#define	__CANCMD_H__


/*-----------------------------------ָ����--------------------------------------*/
#define		CAN1_CMD_MOTOR_RESET				  	  0x01
#define		CAN1_CMD_MOTOR_RUN  				  	  0x02				

/*-----------------------------------������--------------------------------------*/
#define		ERR_2_101							0x201				
#define		ERR_2_102							0x202			
				

void Can1CmdProcess(uint8_t id,uint8_t Command);
void Can1CmdBuf_ExecuteIndex_Inc(void);
void Can2CmdProcess(uint8_t id,uint8_t Command);
void Can2CmdBuf_ExecuteIndex_Inc(void);

#endif

