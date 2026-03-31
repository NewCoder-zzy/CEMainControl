#include "wk2124.h"
#include "stm32f4xx.h"
#include "main.h"
#include "DNA.h"
#include "spi.h"


//---------------------------------------------------------------------------
// WK2124 SPI
//---------------------------------------------------------------------------
#define WK2124_CMD_WR_REG       0x00    // 写寄存器
#define WK2124_CMD_RD_REG       0x40    // 读寄存器
#define WK2124_CMD_WR_FIFO      0x80    // 写FIFO
#define WK2124_CMD_RD_FIFO      0xC0    // 读FIFO


WK2124_Port_TypeDef wk2124_ports[4] = {
    {.port = 1}, {.port = 2}, {.port = 3}, {.port = 4}
};

void Wk2124RstInit(void)  //硬件初始化
{
    HAL_GPIO_WritePin(WK2124_RST_GPIO_Port, WK2124_RST_Pin, RESET);
    HAL_Delay(10);
    HAL_GPIO_WritePin(WK2124_RST_GPIO_Port, WK2124_RST_Pin, SET);
    HAL_Delay(50);
}

void RS485_RX_ENABLE(uint8_t channel)     // 接收模式0
{
	switch(channel)
	{
		case 1:
			 HAL_GPIO_WritePin(RS485_DIR1_GPIO_Port, RS485_DIR1_Pin, GPIO_PIN_RESET); 
			 break;
        case 2:
             HAL_GPIO_WritePin(RS485_DIR2_GPIO_Port, RS485_DIR2_Pin, GPIO_PIN_RESET); 
             break; 
        case 3:
             HAL_GPIO_WritePin(RS485_DIR3_GPIO_Port, RS485_DIR3_Pin, GPIO_PIN_RESET); 
             break; 
        case 4:
             HAL_GPIO_WritePin(RS485_DIR4_GPIO_Port, RS485_DIR4_Pin, GPIO_PIN_RESET); 
             break; 
        default:
             break;

	}
}
void RS485_TX_ENABLE(uint8_t channel)   // 发送模式1
{
    switch(channel)
	{
        case 1:
             HAL_GPIO_WritePin(RS485_DIR1_GPIO_Port, RS485_DIR1_Pin, GPIO_PIN_SET); 
             break; 
        case 2:
             HAL_GPIO_WritePin(RS485_DIR2_GPIO_Port, RS485_DIR2_Pin, GPIO_PIN_SET); 
             break;
        case 3:
             HAL_GPIO_WritePin(RS485_DIR3_GPIO_Port, RS485_DIR3_Pin, GPIO_PIN_SET);
                break;      
        case 4:
             HAL_GPIO_WritePin(RS485_DIR4_GPIO_Port, RS485_DIR4_Pin, GPIO_PIN_SET);
                break;
        default:
                break;
    }
}

static void WK2124_cs_control(FunctionalState state)
{
    HAL_GPIO_WritePin(WK2124_CS_GPIO_Port, WK2124_CS_Pin, !state);
}

static uint8_t WK2124_SPI_ReadWriteByte(uint8_t TxData)
{
    uint8_t RxData;
    HAL_SPI_TransmitReceive(&hspi1, &TxData, &RxData, 1, HAL_MAX_DELAY);
    return RxData;
}

/**
 * @brief 写 WK2124 寄存器
 */
void WK2124_WriteReg(uint8_t port, uint8_t reg, uint8_t data)
{
    uint8_t cmd = WK2124_CMD_WR_REG | ((port - 1) << 4) | reg;

    WK2124_cs_control(ENABLE);
    WK2124_SPI_ReadWriteByte(cmd);
    WK2124_SPI_ReadWriteByte(data);
    WK2124_cs_control(DISABLE);
}

/**
 * @brief 读 WK2124 寄存器
 */
uint8_t WK2124_ReadReg(uint8_t port, uint8_t reg)
{
    uint8_t cmd = WK2124_CMD_RD_REG | ((port - 1) << 4) | reg;
    uint8_t data;

    WK2124_cs_control(ENABLE);
    WK2124_SPI_ReadWriteByte(cmd);
    data = WK2124_SPI_ReadWriteByte(0xFF);//写入任意数据以读数据

    WK2124_cs_control(DISABLE);
    return data;
}

/**
 * @brief 向FIFO写数据
 */
static void WK2124_WriteFifo(uint8_t port, uint8_t *pData, uint16_t len)
{
    uint8_t cmd = WK2124_CMD_WR_FIFO | ((port - 1) << 4);

    WK2124_cs_control(ENABLE);
    WK2124_SPI_ReadWriteByte(cmd);
    for (uint16_t i = 0; i < len; i++) {
        WK2124_SPI_ReadWriteByte(pData[i]);
    }
    WK2124_cs_control(DISABLE);
}

/**
 * @brief 从FIFO读数据
 */
static void WK2124_ReadFifo(uint8_t port, uint8_t *pData, uint16_t len)
{
    uint8_t cmd = WK2124_CMD_RD_FIFO | ((port - 1) << 4);

    WK2124_cs_control(ENABLE);
    WK2124_SPI_ReadWriteByte(cmd);
    for (uint16_t i = 0; i < len; i++) {
        pData[i] = WK2124_SPI_ReadWriteByte(0xFF);//写入任意数据以读数据
    }
    WK2124_cs_control(DISABLE);
}
/**************************WK_RxChars*******************************************/
//函数功能:读取子串口fifo中的数据
// port:端口号
// recbuf:接收到的数据
// 返回值：接收数据的长度
/**************************WK_RxChars********************************************/
int WkUartRxChars(uint8_t port,uint8_t *recbuf)
{
	uint8_t  fsr=0,rfcnt=0,rfcnt2=0,sifr=0;
    int len = 0;

	sifr= WK2124_ReadReg(port,WK2XXX_SIFR_REG);
	if((sifr&SIFR_RFTRIG_INT_BIT)||(sifr&SIFR_RXOVT_INT_BIT))//有接收中断和接收超时中断
	{ 
		fsr  = WK2124_ReadReg(port,WK2XXX_FSR_REG);
		if (fsr & FSR_RDAT_BIT)  //有数据
        {
            rfcnt = WK2124_ReadReg(port,WK2XXX_RFCNT_REG);
            if(rfcnt == 0)
            {
                rfcnt=WK2124_ReadReg(port,WK2XXX_RFCNT_REG);
            }
            rfcnt2 = WK2124_ReadReg(port,WK2XXX_RFCNT_REG);
            if(rfcnt2==0)
            {
                rfcnt2=WK2124_ReadReg(port,WK2XXX_RFCNT_REG);
            }
            /*判断fifo中数据个数*/
            rfcnt = (rfcnt2 >= rfcnt)?rfcnt:rfcnt2;
            len=(rfcnt==0)?256:rfcnt;	
            WK2124_ReadFifo(port,recbuf,len);
            return len;
		}
        else
        {
			return len;
		}
	}
	return len;
}

/*******WkInit*******************************************/
//函数功能：初始化子串口
/*******************************************************/
void Wk2124UartInit(uint8_t port)
{
    uint8_t gena,grst,gier,sier,scr;
	// 1、使能子串口时钟
    gena = WK2124_ReadReg(WK2XXX_G_PORT,WK2XXX_GENA_REG);
	gena = gena|(1<<(port-1));
	WK2124_WriteReg(WK2XXX_G_PORT,WK2XXX_GENA_REG,gena);
	// 2、软件复位子串口
	grst = WK2124_ReadReg(WK2XXX_G_PORT,WK2XXX_GRST_REG);
	grst = grst|(1<<(port-1));
	WK2124_WriteReg(WK2XXX_G_PORT,WK2XXX_GRST_REG,grst);
	// 3、使能串口总中断
	gier = WK2124_ReadReg(WK2XXX_G_PORT,WK2XXX_GIER_REG);
	gier = gier|(1<<(port-1));
	WK2124_WriteReg(WK2XXX_G_PORT,WK2XXX_GIER_REG,gier);

	// 4、使能子串口接收触点中断和超时中断
	sier = WK2124_ReadReg(port,WK2XXX_SIER_REG); 
	sier |= SIER_RFTRIG_IEN_BIT|SIER_RXOUT_IEN_BIT;
	WK2124_WriteReg(port,WK2XXX_SIER_REG,sier);

	// 5、初始化FIFO和设置固定中断触点
	WK2124_WriteReg(port,WK2XXX_FCR_REG,0XFF); 
	//设置任意中断触点，如果下面的设置有效，
	//那么上面FCR寄存器中断的固定中断触点将失效
	WK2124_WriteReg(port,WK2XXX_SPAGE_REG,1);//切换到page1
	WK2124_WriteReg(port,WK2XXX_RFTL_REG,0X40);//设置接收触点为64个字节
	WK2124_WriteReg(port,WK2XXX_TFTL_REG,0X10);//设置发送触点为16个字节
	WK2124_WriteReg(port,WK2XXX_SPAGE_REG,0);//切换到page0 

	// 6、使能子串口的发送和接收使能
	scr = WK2124_ReadReg(port,WK2XXX_SCR_REG); 
	scr |= SCR_TXEN_BIT|SCR_RXEN_BIT;
	WK2124_WriteReg(port,WK2XXX_SCR_REG,scr);	 
    
    // 7、485切换成接收模式
    RS485_RX_ENABLE(port);
}


/******************************Wk_DeInit*******************************************/
//函数功能：初始化子串口
/*********************************************************************************/
void Wk2124UartDeInit(uint8_t port)
{
	 uint8_t gena,grst,gier;
	//关闭子串口总时钟
	gena = WK2124_ReadReg(WK2XXX_G_PORT,WK2XXX_GENA_REG);
	gena = gena&(~(1<<(port-1)));
	WK2124_WriteReg(WK2XXX_G_PORT,WK2XXX_GENA_REG,gena);
	//使能子串口总中断
	gier = WK2124_ReadReg(WK2XXX_G_PORT,WK2XXX_GIER_REG);
	gier = gier&(~(1<<(port-1)));
	WK2124_WriteReg(WK2XXX_G_PORT,WK2XXX_GIER_REG,gier);
	//软件复位子串口
	grst = WK2124_ReadReg(WK2XXX_G_PORT,WK2XXX_GRST_REG);
	grst = grst|(1<<(port-1));
	WK2124_WriteReg(WK2XXX_G_PORT,WK2XXX_GRST_REG,grst);
	
}

/**
 * @brief 设置波特率
 * @note 假设WK2124晶振频率为11.0592MHz
 *       分频系数 = 晶振频率 / (16 * 波特率) - 1
 *       整数部分 = floor(分频系数)
 *       小数部分 = round((分频系数 - 整数部分) * 10)
 */
void WK2124_SetBaudRate(uint8_t port, uint32_t baudrate)
{
    uint16_t divisor_int;
    uint8_t divisor_frac;
    uint8_t scr;
    uint32_t crystal = WK2XXX_FREQ_CLK;  // 11.0592MHz，请根据实际晶振修改

    // 计算分频系数
    float divisor = (float)crystal / (16.0f * baudrate) - 1;

    // 分离整数和小数部分
    divisor_int = (uint16_t)divisor;
    divisor_frac = (uint8_t)((divisor - divisor_int) * 10);


//    printf("divisor_int = %d\r\n",divisor_int);
//    printf("divisor_frac = %d\r\n",divisor_frac);

    //关掉子串口收发使能
	scr = WK2124_ReadReg(port,WK2XXX_SCR_REG); 
	WK2124_WriteReg(port,WK2XXX_SCR_REG,0);

    //设置波特率相关寄存器
    WK2124_WriteReg(port, WK2XXX_SPAGE_REG, 0x01);   //切到第1页
    WK2124_WriteReg(port, WK2XXX_BAUD0_REG, divisor_int & 0xFF);
    WK2124_WriteReg(port, WK2XXX_BAUD1_REG, (divisor_int >> 8) & 0xFF);
    WK2124_WriteReg(port, WK2XXX_PRES_REG, divisor_frac);
    uint8_t baud0 = WK2124_ReadReg(port, WK2XXX_BAUD0_REG);
    uint8_t baud1 = WK2124_ReadReg(port, WK2XXX_BAUD1_REG);
    uint8_t pres = WK2124_ReadReg(port, WK2XXX_PRES_REG);
    printf("baud0 = %d\r\n",baud0);
    printf("baud1 = %d\r\n",baud1);
    printf("pres = %d\r\n",pres);

    //切回第0页
    WK2124_WriteReg(port, WK2XXX_SPAGE_REG , 0x00);  //切回第0页

    //使能子串口收发使能
    WK2124_WriteReg(port,WK2XXX_SCR_REG,scr);
}


/**************************设置数据格式*******************************************************/
//函数功能：设置子串口通信数据格式。设置停止位和校验方式
//参数：
/**********************************************************************************************/
// stopformat:支持一位停止位和两位停止位，参数如下：
//WK2XXX_UART_STOPBITS_1 ,WK2XXX_UART_STOPBITS_2
/**********************************************************************************************/
//paritytype:校验方式：支持多种校验方式：NONE(无校验),ODD,EVEN,MARK,SPACE，具体函数参数如下：
//WK2XXX_UART_PARITY_NONE,  无校验
//WK2XXX_UART_PARITY_ODD,   奇校验
//WK2XXX_UART_PARITY_EVEN,  偶校验
//WK2XXX_UART_PARITY_MARK ，MARK校验,1校验
//WK2XXX_UART_PARITY_SPACE，SPACE校验，0校验
/***********************************************************************************************/
/**************************Wk2xxxFormatSet()*******************************************************/
unsigned char WkUartFormatSet(uint8_t port,uint8_t stopformat,uint8_t paritytype)
{  
	unsigned char scr=0,sier=0,lcr=0;

	//关闭串口收发使能、中断使能
	scr = WK2124_ReadReg(port,WK2XXX_SCR_REG); 
	WK2124_WriteReg(port,WK2XXX_SCR_REG,0);
	sier = WK2124_ReadReg(port,WK2XXX_SIER_REG); 
	WK2124_WriteReg(port,WK2XXX_SIER_REG,0);

    if(stopformat==WK2XXX_UART_STOPBITS_1)
    {
        lcr=lcr|0;
    }
	else if(stopformat==WK2XXX_UART_STOPBITS_2)
    {
		lcr=lcr|LCR_STPL_BIT;
	}
	else 
    {
		return 1;
	}

    /**/
    if(paritytype==WK2XXX_UART_PARITY_NONE){
        lcr=lcr|0;
    }
    else if(paritytype==WK2XXX_UART_PARITY_ODD){
        lcr=lcr|(LCR_PAM0_BIT | LCR_PAEN_BIT);
    }
    else if(paritytype==WK2XXX_UART_PARITY_EVEN){
        lcr=lcr|(LCR_PAM1_BIT | LCR_PAEN_BIT);
    }
    else if(paritytype==WK2XXX_UART_PARITY_MARK){
        lcr=lcr|(LCR_PAM0_BIT | LCR_PAM1_BIT|LCR_PAEN_BIT);
    }
    else if(paritytype==WK2XXX_UART_PARITY_SPACE){
        lcr=lcr|LCR_PAEN_BIT;
    }
    else {
        return 1;
    }

    WK2124_WriteReg(port,WK2XXX_LCR_REG,lcr);
    //使能子串口收发使能
    WK2124_WriteReg(port,WK2XXX_SCR_REG,scr);
    WK2124_WriteReg(port,WK2XXX_SIER_REG,sier);
            
    printf("Wk_FormatSet--LCR:%x,SCR:%x,SIER:%x\n",lcr,scr,sier);
    return 0;
		
}



/**
 * @brief 发送N个字节
 */
HAL_StatusTypeDef WK2124_SendArray(uint8_t port, uint8_t *pData, uint16_t len)
{
    uint8_t fsr;
    uint32_t timeout = 0;

    RS485_TX_ENABLE(port);  // 切换成发送模式
    fsr = WK2124_ReadReg(port, WK2XXX_FSR_REG);
    printf("PORT%d-fsr = %x\r\n",port,fsr);


    WK2124_WriteFifo(port, pData, len);
    
    RS485_RX_ENABLE(port);  // 切换回接收模式
    return HAL_OK;
}

/**
 * @brief 接收数据
 * @return 实际接收到的字节数
 */
uint16_t WK2124_ReceiveArray(uint8_t port, uint8_t *pBuffer, uint16_t maxLen)
{
    uint8_t fsr;
    uint16_t rfcnt;
    uint16_t toRead;

    fsr = WK2124_ReadReg(port, WK2XXX_FSR_REG);

    if (!(fsr & FSR_RDAT_BIT)) {
        return 0;  // 没有数据
    }

    rfcnt = WK2124_ReadReg(port, WK2XXX_RFCNT_REG);
    if (rfcnt == 0) {
        rfcnt = 256;  // 0表示256字节
    }

    toRead = (rfcnt < maxLen) ? rfcnt : maxLen;
    WK2124_ReadFifo(port, pBuffer, toRead);

    return toRead;
}




// /**
//  * @brief 获取接收FIFO中的数据个数
//  */
// uint16_t WK2124_GetRxCount(uint8_t port)
// {
//     uint8_t cnt = WK2124_ReadReg(port, WK2124_RFCNT);
//     if (cnt == 0) return 256;
//     return cnt;
// }

/**
 * @brief 获取发送FIFO中的数据个数
 */
int WkUartTxLen(uint8_t port)
{
	uint8_t fsr,tfcnt;
	int len = 0;
	fsr   = WK2124_ReadReg(port,WK2XXX_FSR_REG);
	tfcnt = WK2124_ReadReg(port,WK2XXX_TFCNT_REG);
	if(fsr & FSR_TFULL_BIT)
    { 
	  len = 0;
	}
	else
	{
		len = 256-tfcnt;
	}
    return len;
}




static uint8_t receiving = 0;  // 是否在接收帧中
static uint8_t frame_buffer[256];  // 完整帧缓冲区
static uint16_t frame_len = 0;     // 当前帧长度

void DNA_UART_IRQHandler(WK2124_Port_TypeDef *Pport)
{ 
    // 逐字节处理
    for(int i = 0; i < Pport->rx_count; i++) 
    {
        uint8_t data = Pport->rx_buffer[i];

        if(data == STX) 
        {
            receiving = 1;
            frame_len = 0;
            frame_buffer[frame_len++] = data;
        }
        else if(receiving) 
        {
            // 继续接收当前帧
            if(frame_len < sizeof(frame_buffer)) 
            {
                frame_buffer[frame_len++] = data;
                
                if(data == ETX) 
                {
                    // 收到完整一帧！
                    receiving = 0;
                    
                    // 处理完整帧
                    //ProcessCompleteFrame(frame_buffer, frame_len);
                    
                    // 通知上层任务
                    rx_complete = 1;
                }
            } 
            else 
            {
                receiving = 0;
                frame_len = 0;
            }
        }
        else
        {
            return;  // 未收到帧头，忽略数据
        }
    }
}

/**
 * @brief 初始化 WK2124 芯片
 */
void WK2124_Init(void)
{
    Wk2124RstInit();  // 硬件复位

    Wk2124UartInit(1);  // 初始化串口1
    Wk2124UartInit(2);  // 初始化串口2
    Wk2124UartInit(3);  // 初始化串口3
    Wk2124UartInit(4);  // 初始化串口4

    // 设置默认波特率和数据格式
    WK2124_SetBaudRate(1,115200);   //波特率115200, 默认8数据位, 1停止位, 无校验
    WK2124_SetBaudRate(2,115200);   //波特率115200, 默认8数据位, 1停止位, 无校验
    WK2124_SetBaudRate(3,115200);   //波特率115200, 默认8数据位, 1停止位, 无校验
    WK2124_SetBaudRate(4,115200);   //波特率115200, 默认8数据位, 1停止位, 无校验

    // //设置子串口数据格式
    // /*不调用下面设置函数，默认为8位数据位，1位停止位，无校验*/	
	// /*一位停止位实例*/
    // WkUartFormatSet(1,WK2XXX_UART_STOPBITS_1,WK2XXX_UART_PARITY_NONE);//串口1，1停止位，无校验
	// WkUartFormatSet(2,WK2XXX_UART_STOPBITS_1,WK2XXX_UART_PARITY_ODD);//串口2 ，1位停止位，奇校验
	// WkUartFormatSet(3,WK2XXX_UART_STOPBITS_1,WK2XXX_UART_PARITY_EVEN);//串口3 ，1位停止位，偶校验
	// WkUartFormatSet(4,WK2XXX_UART_STOPBITS_1,WK2XXX_UART_PARITY_MARK);//串口4 ， 1位停止位，mark校验
	// WkUartFormatSet(4,WK2XXX_UART_STOPBITS_1,WK2XXX_UART_PARITY_SPACE);//串口4 ， 1位停止位，space校验
	
    // /*两位停止位的实例*/		
    // WkUartFormatSet(1,WK2XXX_UART_STOPBITS_2,WK2XXX_UART_PARITY_NONE);//串口1，2停止位，无校验
	// WkUartFormatSet(2,WK2XXX_UART_STOPBITS_2,WK2XXX_UART_PARITY_ODD);//串口2 ，2位停止位，奇校验
	// WkUartFormatSet(3,WK2XXX_UART_STOPBITS_2,WK2XXX_UART_PARITY_EVEN);//串口3 ，2位停止位，偶校验
	// WkUartFormatSet(4,WK2XXX_UART_STOPBITS_2,WK2XXX_UART_PARITY_MARK);//串口4 ， 2位停止位，mark校验
	// WkUartFormatSet(4,WK2XXX_UART_STOPBITS_2,WK2XXX_UART_PARITY_SPACE);//串口4 ， 2位停止位，space校验

    RS485_RX_ENABLE(1);  // 切换成接收模式
    RS485_RX_ENABLE(2);  // 切换成接收模式
    RS485_RX_ENABLE(3);  // 切换成接收模式
    RS485_RX_ENABLE(4);  // 切换成接收模式
    printf("WK2124 INIT! \r\n");

}

uint8_t WkUartProcess(void)
{ 
	int rxlen=0;
	uint8_t gifr,rxbuf[260];
	gifr= WK2124_ReadReg(WK2XXX_G_PORT, WK2XXX_GIFR_REG);
	do{
			//判断子串口1是否有中断
			if(gifr&GIFR_UT1INT_BIT){ /*数据处理*/
					/*数据接收*/
					 rxlen=WkUartRxChars(1,rxbuf);//一次接收的数据不会超过256Byte
					/*数据发送*/
					//把接收的数据发送出去
					 if(rxlen>0)
					 {
							WK2124_ReadFifo(1,rxbuf,rxlen);
							DNA_UART_IRQHandler(1);  // 将接收到的数据存入端口缓冲区或进行其他处理
					 }
				 
			 }
			
			//判断子串口2是否有中断
			if(gifr&GIFR_UT2INT_BIT){
				/*数据接收*/
						rxlen=WkUartRxChars(2,rxbuf);//一次接收的数据不会超过256Byte
						/*数据发送*/
						//把接收的数据发送出去
						if(rxlen>0){
						  WK2124_ReadFifo(2,rxbuf,rxlen);
						  DNA_UART_IRQHandler(2);  // 将接收到的数据存入端口缓冲区或进行其他处理
						}
			
			 }
			//判断子串口3是否有中断
			if(gifr&GIFR_UT3INT_BIT){
				    /*数据接收*/
						rxlen=WkUartRxChars(3,rxbuf);//一次接收的数据不会超过256Byte
						/*数据发送*/
						//把接收的数据发送出去
				    if(rxlen>0){
						  WK2124_ReadFifo(3,rxbuf,rxlen);
						  DNA_UART_IRQHandler(3);  // 将接收到的数据存入端口缓冲区或进行其他处理
						}
			}
			//判断子串口4是否有中断
			if(gifr&GIFR_UT4INT_BIT){
				    /*数据接收*/
						rxlen=WkUartRxChars(4,rxbuf);//一次接收的数据不会超过256Byte
						/*数据发送*/
						//把接收的数据发送出去
				    if(rxlen>0){
						  WK2124_ReadFifo(4,rxbuf,rxlen);
						  DNA_UART_IRQHandler(4);  // 将接收到的数据存入端口缓冲区或进行其他处理
						}
			}
			
		  gifr= WK2124_ReadReg(WK2XXX_G_PORT, WK2XXX_GIFR_REG);
	}while(gifr&0x0f);
	
	return gifr;
}

uint8_t rx_buffer[4][WK2124_BuffMaxLen];

/**
 * @brief 中断处理函数 (在外部中断回调中调用)
 */
void WK2124_IRQHandler(void)
{

	WkUartProcess();
}

/**
 * @brief 外部中断回调函数 (在stm32f4xx_it.c中调用)
 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == WK2124_IRQ_Pin) {
        WK2124_IRQHandler();
    }
}

