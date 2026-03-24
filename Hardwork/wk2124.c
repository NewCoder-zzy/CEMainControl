#include "wk2124.h"
#include "stm32f4xx.h"
#include "main.h"
#include "DNA.h"

//wkxxxx  Global rigister address defines
#define 	WK2124_GENA     0X00    //General register                    
#define 	WK2124_GRST     0X01	//General register reset   
#define 	WK2124_GIER     0X10	//General register interrupt enable
#define 	WK2124_GIFR     0X11    //General register interrupt flag
#define 	WK2124_GPORT    1		//wk2124  Global rigister of PORT
//PAGE0
#define 	WK2124_SPAGE    0X03	//页
#define 	WK2124_SCR      0X04	
#define 	WK2124_LCR      0X05	
#define 	WK2124_FCR      0X06	
#define 	WK2124_SIER     0X07	
#define 	WK2124_SIFR     0X08	
#define 	WK2124_TFCNT    0X09	
#define 	WK2124_RFCNT    0X0A	
#define 	WK2124_FSR      0X0B	
#define 	WK2124_LSR      0X0C	
#define 	WK2124_FDAT     0X0D	
//PAGE1
#define 	WK2124_BAUD1    0X04	
#define 	WK2124_BAUD0    0X05    
#define 	WK2124_PRES     0X06	
#define 	WK2124_RFTL     0X07	
#define 	WK2124_TFTL     0X08	

//wkxxx register bit defines
// GENA
#define 	WK2124_GENA_UT4EN	    0x08	
#define 	WK2124_GENA_UT3EN	    0x04	
#define 	WK2124_GENA_UT2EN	    0x02	
#define 	WK2124_GENA_UT1EN	    0x01	
//GRST
#define 	WK2124_GRST_UT4SLEEP	0x80
#define 	WK2124_GRST_UT3SLEEP	0x40
#define 	WK2124_GRST_UT2SLEEP	0x20
#define 	WK2124_GRST_UT1SLEEP	0x10
#define 	WK2124_GRST_UT4RST	    0x08
#define 	WK2124_GRST_UT3RST	    0x04
#define 	WK2124_GRST_UT2RST	    0x02
#define 	WK2124_GRST_UT1RST	    0x01
//GIER
#define 	WK2124_GIER_UT4IE	    0x08
#define 	WK2124_GIER_UT3IE	    0x04
#define 	WK2124_GIER_UT2IE	    0x02
#define 	WK2124_GIER_UT1IE	    0x01
//GIFR
#define 	WK2124_GIFR_UT4INT	    0x08
#define 	WK2124_GIFR_UT3INT	    0x04
#define 	WK2124_GIFR_UT2INT	    0x02
#define 	WK2124_GIFR_UT1INT	    0x01
//SPAGE
#define 	WK2124_SPAGE0	        0x00
#define 	WK2124_SPAGE1           0x01
//SCR
#define 	WK2124_SCR_SLEEPEN	    0x04
#define 	WK2124_SCR_TXEN         0x02
#define 	WK2124_SCR_RXEN         0x01
//LCR
#define 	WK2124_LCR_BREAK	    0x20
#define 	WK2124_LCR_IREN         0x10
#define 	WK2124_LCR_PAEN         0x08
#define 	WK2124_LCR_PAM1         0x04
#define 	WK2124_LCR_PAM0         0x02
#define 	WK2124_LCR_STPL         0x01
//FCR
#define     WK2124_FCR_TFTRIG_28B     0xC0 
#define     WK2124_FCR_TFTRIG24B      0x80 
#define     WK2124_FCR_TFTRIG16B      0x40 
#define     WK2124_FCR_TFTRIG8B       0x00
#define     WK2124_FCR_RFTRIG28B      0x30 
#define     WK2124_FCR_RFTRIG24B      0x20 
#define     WK2124_FCR_RFTRIG16B      0x10 
#define     WK2124_FCR_RFTRIG8B       0x00  
#define     WK2124_FCR_TFEN           0x80  
#define     WK2124_FCR_RFEN           0x40  
#define     WK2124_FCR_TFRST          0x20  
#define     WK2124_FCR_RFRST          0x01  
//SIER
#define 	WK2124_SIER_FERR_IEN      0x80
#define 	WK2124_SIER_TFEMPTY_IEN   0x08
#define 	WK2124_SIER_TFTRIG_IEN    0x04
#define 	WK2124_SIER_RXOUT_IEN     0x02
#define 	WK2124_SIER_RFTRIG_IEN    0x01
//SIFR
#define 	WK2124_SIFR_FERR_INT      0x80
#define 	WK2124_SIFR_TFEMPTY_INT   0x08
#define 	WK2124_SIFR_TFTRIG_INT    0x04
#define 	WK2124_SIFR_RXOVT_INT     0x02
#define 	WK2124_SIFR_RFTRIG_INT    0x01

//TFCNT  
//RFCNT
//FSR
#define 	WK2124_FSR_RFOE    0x80
#define 	WK2124_FSR_RFBI    0x40
#define 	WK2124_FSR_RFFE    0x20
#define 	WK2124_FSR_RFPE    0x10
#define 	WK2124_FSR_RDAT    0x08
#define 	WK2124_FSR_TDAT    0x04
#define 	WK2124_FSR_TFULL   0x02
#define 	WK2124_FSR_TBUSY   0x01
//LSR
#define 	WK2124_LSR_OE       0x08
#define 	WK2124_LSR_BI       0x04
#define 	WK2124_LSR_FE       0x02
#define 	WK2124_LSR_PE       0x01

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
 * @brief 初始化 WK2124 芯片
 */
void WK2124_Init(void)
{
    // 1、硬件复位
    HAL_GPIO_WritePin(WK2124_RST_GPIO_Port, WK2124_RST_Pin, RESET);
    HAL_Delay(10);
    HAL_GPIO_WritePin(WK2124_RST_GPIO_Port, WK2124_RST_Pin, SET);
    HAL_Delay(50);

    // 2、软复位
    WK2124_WriteReg(WK2124_GPORT, WK2124_GRST, WK2124_GRST_UT4RST|WK2124_GRST_UT3RST|WK2124_GRST_UT2RST|WK2124_GRST_UT1RST);
    HAL_Delay(1);
    WK2124_WriteReg(WK2124_GPORT, WK2124_GRST, 0x00);

    // 3. 使能4路串口时钟
    WK2124_WriteReg(WK2124_GPORT, WK2124_GENA, WK2124_GENA_UT4EN|WK2124_GENA_UT3EN|WK2124_GENA_UT2EN|WK2124_GENA_UT1EN);

    // 5. 使能4路串口中断
    WK2124_WriteReg(WK2124_GPORT, WK2124_GIER, WK2124_GIER_UT4IE|WK2124_GIER_UT3IE|WK2124_GIER_UT2IE|WK2124_GIER_UT1IE);
}
/**
/**
 * @brief 初始化指定串口
 * @param port 串口号 1-4
 * @param baudrate 波特率
 * @param databits 数据位 5-8
 * @param stopbits 停止位 1-2
 * @param parity 校验位 0:无,1:奇,2:偶
 */
void WK2124_Port_Init(uint8_t port, uint32_t baudrate, uint8_t databits, uint8_t stopbits, uint8_t parity)
{
    if (port < 1 || port > 4) return;

    wk2124_ports[port-1].baudrate = baudrate;
    wk2124_ports[port-1].databits = databits;
    wk2124_ports[port-1].stopbits = stopbits;
    wk2124_ports[port-1].parity = parity;

    // 设置波特率
    WK2124_SetBaudRate(port, baudrate);

    // 设置数据格式
    WK2124_SetLineCode(port, databits, stopbits, parity);

    // 使能接收 28BYTE触发中断
    WK2124_WriteReg(port, WK2124_FCR, WK2124_FCR_RFEN | WK2124_FCR_TFEN | WK2124_FCR_RFTRIG28B);

    // 使能接收中断(触点+超时)
    WK2124_EnableInterrupt(port, WK2124_SIER_RFTRIG_IEN);
    WK2124_EnableInterrupt(port, WK2124_SIER_RXOUT_IEN);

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

/**
 * @brief 设置波特率
 * @note 假设WK2124晶振频率为11.0592MHz
 *       分频系数 = 晶振频率 / (2 * 波特率)
 *       整数部分 = floor(分频系数)
 *       小数部分 = round((分频系数 - 整数部分) * 16)
 */
void WK2124_SetBaudRate(uint8_t port, uint32_t baudrate)
{
    uint16_t divisor_int;
    uint8_t divisor_frac;
    uint32_t crystal = 11059200;  // 11.0592MHz，请根据实际晶振修改

    // 计算分频系数
    float divisor = (float)crystal / (2.0f * baudrate);

    // 分离整数和小数部分
    divisor_int = (uint16_t)divisor;
    divisor_frac = (uint8_t)((divisor - divisor_int) * 16 + 0.5f);  // 四舍五入

    // 限制范围
    if (divisor_frac > 15) divisor_frac = 15;

    // 写入寄存器
    WK2124_WriteReg(port, WK2124_BAUD0, divisor_int & 0xFF);
    WK2124_WriteReg(port, WK2124_BAUD1, (divisor_int >> 8) & 0xFF);
    WK2124_WriteReg(port, WK2124_PRES, divisor_frac);
}

// #define 	B600   		0
// #define 	B1200  		1
// #define 	B2400   	2
// #define 	B4800   	3
// #define 	B9600   	4
// #define 	B19200   	5
// #define 	B38400   	6
// #define 	B76800   	7
// #define 	B1800   	8
// #define 	B3600   	9
// #define 	B7200   	10
// #define 	B14400   	11
// #define 	B28800   	12
// #define 	B57600   	13
// #define 	B115200   	14
// #define 	B230400   	15
// void Wk2124SetBaud(uint8_t port,uint32_t baud)
// {  
// 	uint8_t baud1,baud0,pres,scr;
// 	switch (baud)	{
// 	case 600:   	baud1=0x4;  baud0=0x7f; pres=0; break;
//     case 1200:  	baud1=0x2;  baud0=0x3F; pres=0; break;
//     case 2400:		baud1=0x1;	baud0=0x1f;	pres=0;	break;
//     case 4800:		baud1=0x00;	baud0=0x8f;	pres=0;	break;
//     case 9600:		baud1=0x00;	baud0=0x47;	pres=0;	break;
//     case 19200:		baud1=0x00;	baud0=0x23;	pres=0;	break;
//     case 38400:		baud1=0x00;	baud0=0x11;	pres=0;	break;	
//     case 76800:		baud1=0x00;	baud0=0x08;	pres=0;	break; 
//     case 1800:		baud1=0x01;	baud0=0x7f;	pres=0;	break;
//     case 3600:		baud1=0x00;	baud0=0xbf;	pres=0;	break;
//     case 7200:		baud1=0x00;	baud0=0x5f;	pres=0;	break;
//     case 14400:		baud1=0x00;	baud0=0x2f;	pres=0;	break;
//     case 28800:		baud1=0x00;	baud0=0x17;	pres=0;	break;
//     case 57600:	 	baud1=0x00;	baud0=0x0b;	pres=0; break;
//     case 115200:	baud1=0x00;	baud0=0x05;	pres=0;	break;
//     case 230400:	baud1=0x00;	baud0=0x02;	pres=0;	break;
//     default:		baud1=0x00;	baud0=0x00;	pres=0; break;	
//   }
// 	//关使能
// 	scr=Wk2124ReadReg(port,WK2124_SCR); 
// 	Wk2124WriteReg(port,WK2124_SCR,0);
// 	//设置波特率
// 	Wk2124WriteReg(port,WK2124_SPAGE,1);//切page1
// 	Wk2124WriteReg(port,WK2124_BAUD1,baud1);
// 	Wk2124WriteReg(port,WK2124_BAUD0,baud0);
// 	Wk2124WriteReg(port,WK2124_PRES,pres);
// 	Wk2124WriteReg(port,WK2124_SPAGE,0);//切page0 
// 	//开使能
// 	Wk2124WriteReg(port,WK2124_SCR,scr);
// }


/**
 * @brief 设置数据格式
 */
void WK2124_SetLineCode(uint8_t port, uint8_t databits, uint8_t stopbits, uint8_t parity)
{
    uint8_t scr = 0;

    // 数据位 (5-8)
    if (databits >= 5 && databits <= 8) {
        scr |= (databits - 5);
    }

    // 停止位 (1:1位, 2:2位)
    if (stopbits == 2) {
        scr |= (1 << 2);
    }

    // 校验位
    if (parity != 0) {
        scr |= (1 << 3);  // 使能校验
        if (parity == 1) {
            scr |= (1 << 4);  // 奇校验
        } else {
            scr &= ~(1 << 4); // 偶校验
        }
    }

    WK2124_WriteReg(port, WK2124_SCR, scr);
}

/**
 * @brief 使能串口中断
 * @param int_type 中断类型: WK2124_INT_RX, WK2124_INT_TX, WK2124_INT_RX_TIMEOUT
 */
void WK2124_EnableInterrupt(uint8_t port, uint8_t int_type)
{
    uint8_t sier = WK2124_ReadReg(port, WK2124_SIER);
    sier |= int_type;
    WK2124_WriteReg(port, WK2124_SIER, sier);
}
/**
 * @brief 禁用串口中断
 */
void WK2124_DisableInterrupt(uint8_t port, uint8_t int_type)
{
    uint8_t sier = WK2124_ReadReg(port, WK2124_SIER);
    sier &= ~int_type;
    WK2124_WriteReg(port, WK2124_SIER, sier);
}

/**
 * @brief 发送单个字节
 */
HAL_StatusTypeDef WK2124_SendByte(uint8_t port, uint8_t data)
{
    uint8_t fsr = WK2124_ReadReg(port, WK2124_FSR);

    if (fsr & WK2124_FSR_TFULL) {
        return HAL_BUSY;  // 发送FIFO满
    }

    WK2124_WriteFifo(port, &data, 1);
    return HAL_OK;
}

/**
 * @brief 发送多个字节
 */
HAL_StatusTypeDef WK2124_SendArray(uint8_t port, uint8_t *pData, uint16_t len)
{
    uint16_t sent = 0;
    uint8_t fsr;
    uint8_t tfcnt;
    uint16_t chunk;

    while (sent < len) {
        fsr = WK2124_ReadReg(port, WK2124_FSR);

        if (fsr & WK2124_FSR_TFULL) 
        {
            // FIFO满，等待一小段时间
            HAL_Delay(1);
            continue;
        }

        tfcnt = WK2124_ReadReg(port, WK2124_TFCNT);  // 当前FIFO中的数据计数
        chunk = 4 - tfcnt;  // FIFO深度为4
        if (chunk > (len - sent)) {
            chunk = len - sent;
        }

        WK2124_WriteFifo(port, &pData[sent], chunk);
        sent += chunk;
    }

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

    fsr = WK2124_ReadReg(port, WK2124_FSR);

    if (!(fsr & WK2124_FSR_RDAT)) {
        return 0;  // 没有数据
    }

    rfcnt = WK2124_ReadReg(port, WK2124_RFCNT);
    if (rfcnt == 0) {
        rfcnt = 256;  // 0表示256字节
    }

    toRead = (rfcnt < maxLen) ? rfcnt : maxLen;
    WK2124_ReadFifo(port, pBuffer, toRead);

    return toRead;
}

/**
 * @brief 获取全局中断状态
 * @return 中断标志位
 */
uint8_t WK2124_GetIRQStatus(void)
{
    return WK2124_ReadReg(WK2124_GPORT, WK2124_GIFR) & 0x0F;
}

/**
 * @brief 获取FIFO状态
 */
uint8_t WK2124_GetFIFOStatus(uint8_t port)
{
    return WK2124_ReadReg(port, WK2124_FSR);
}

/**
 * @brief 获取接收FIFO中的数据个数
 */
uint16_t WK2124_GetRxCount(uint8_t port)
{
    uint8_t cnt = WK2124_ReadReg(port, WK2124_RFCNT);
    if (cnt == 0) return 256;
    return cnt;
}

/**
 * @brief 获取发送FIFO中的数据个数
 */
uint16_t WK2124_GetTxCount(uint8_t port)
{
    return WK2124_ReadReg(port, WK2124_TFCNT);
}

uint8_t rx_buffer[4][WK2124_BuffMaxLen];

/**
 * @brief 中断处理函数 (在外部中断回调中调用)
 */
void WK2124_IRQHandler(void)
{
    uint8_t irq_status = WK2124_GetIRQStatus();

    // 处理串口1中断
    if (irq_status & WK2124_GIFR_UT1INT)
    {
    	wk2124_ports[0].rx_count = WK2124_ReceiveArray(1, wk2124_ports[0].rx_buffer, WK2124_BuffMaxLen);
        if (wk2124_ports[0].rx_count > 0)
		{
            DNA_UART_IRQHandler(1);  // 将接收到的数据存入端口缓冲区或进行其他处理   
        }
    }
    if (irq_status & WK2124_GIFR_UT2INT) 
	{

    }
    if (irq_status & WK2124_GIFR_UT3INT)
    {

    }
    if (irq_status & WK2124_GIFR_UT4INT)
    {

    }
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
