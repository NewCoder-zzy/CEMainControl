#include "WK2124/wk2124.h"

//wkxxxx  Global rigister address defines
#define 	WK2124_GENA     0X00    //General register address
#define 	WK2124_GRST     0X01	//General register reset
#define 	WK2124_GIER     0X10	//General register interrupt enable
#define 	WK2124_GIFR     0X11    //General register interrupt flag
#define 	WK2124_GPORT    1		//wk2124  Global rigister of PORT

//WK2124  子串口控制寄存器
//PAGE0
#define 	WK2124_SPAGE    0X03	//子串口寄存器页选择寄存器
#define 	WK2124_SCR      0X04	//子串口使能寄存器
#define 	WK2124_LCR      0X05	//子串口配置寄存器
#define 	WK2124_FCR      0X06	//子串口 FIFO 控制寄存器
#define 	WK2124_SIER     0X07	//子串口中断使能寄存器
#define 	WK2124_SIFR     0X08	//子串口中断标志寄存器
#define 	WK2124_TFCNT    0X09	//子串口发送 FIFO 计数器
#define 	WK2124_RFCNT    0X0A	//子串口接收 FIFO 计数器
#define 	WK2124_FSR      0X0B	//子串口 FIFO 状态寄存器
#define 	WK2124_LSR      0X0C	//子串口接收状态寄存器
#define 	WK2124_FDAT     0X0D	//子串口 FIFO 数据寄存器
//PAGE1
#define 	WK2124_BAUD1    0X04	//子串口波特率配置寄存器高字节
#define 	WK2124_BAUD0    0X05    //子串口波特率配置寄存器低字节
#define 	WK2124_PRES     0X06	//子串口波特率配置寄存器小数部分
#define 	WK2124_RFTL     0X07	//子串口接收 FIFO 中断触发点配置寄存器
#define 	WK2124_TFTL     0X08	//子串口发送 FIFO 中断触发点配置寄存器

//WK串口扩展芯片的寄存器的位定义
//wkxxx register bit defines
// GENA
#define 	WK2124_UT4EN	0x08	//UT4通道使能位
#define 	WK2124_UT3EN	0x04	//UT3通道使能位
#define 	WK2124_UT2EN	0x02	//UT2通道使能位
#define 	WK2124_UT1EN	0x01	//UT1通道使能位
//GRST
#define 	WK2124_UT4SLEEP	0x80
#define 	WK2124_UT3SLEEP	0x40
#define 	WK2124_UT2SLEEP	0x20
#define 	WK2124_UT1SLEEP	0x10
#define 	WK2124_UT4RST	0x08
#define 	WK2124_UT3RST	0x04
#define 	WK2124_UT2RST	0x02
#define 	WK2124_UT1RST	0x01
//GIER
#define 	WK2124_UT4IE	0x08
#define 	WK2124_UT3IE	0x04
#define 	WK2124_UT2IE	0x02
#define 	WK2124_UT1IE	0x01
//GIFR
#define 	WK2124_UT4INT	0x08
#define 	WK2124_UT3INT	0x04
#define 	WK2124_UT2INT	0x02
#define 	WK2124_UT1INT	0x01
//SPAGE
#define 	WK2124_SPAGE0	0x00
#define 	WK2124_SPAGE1   0x01
//SCR
#define 	WK2124_SLEEPEN	0x04
#define 	WK2124_TXEN     0x02
#define 	WK2124_RXEN     0x01
//LCR
#define 	WK2124_BREAK	0x20
#define 	WK2124_IREN     0x10
#define 	WK2124_PAEN     0x08
#define 	WK2124_PAM1     0x04
#define 	WK2124_PAM0     0x02
#define 	WK2124_STPL     0x01
//FCR
//SIER
#define 	WK2124_FERR_IEN      0x80
#define 	WK2124_CTS_IEN       0x40
#define 	WK2124_RTS_IEN       0x20
#define 	WK2124_XOFF_IEN      0x10
#define 	WK2124_TFEMPTY_IEN   0x08
#define 	WK2124_TFTRIG_IEN    0x04
#define 	WK2124_RXOUT_IEN     0x02
#define 	WK2124_RFTRIG_IEN    0x01
//SIFR
#define 	WK2124_FERR_INT      0x80
#define 	WK2124_CTS_INT       0x40
#define 	WK2124_RTS_INT       0x20
#define 	WK2124_XOFF_INT      0x10
#define 	WK2124_TFEMPTY_INT   0x08
#define 	WK2124_TFTRIG_INT    0x04
#define 	WK2124_RXOVT_INT     0x02
#define 	WK2124_RFTRIG_INT    0x01


//TFCNT
//RFCNT
//FSR
#define 	WK2124_RFOE     0x80
#define 	WK2124_RFBI     0x40
#define 	WK2124_RFFE     0x20
#define 	WK2124_RFPE     0x10
#define 	WK2124_RDAT     0x08
#define 	WK2124_TDAT     0x04
#define 	WK2124_TFULL    0x02
#define 	WK2124_TBUSY    0x01
//LSR
#define 	WK2124_OE       0x08
#define 	WK2124_BI       0x04
#define 	WK2124_FE       0x02
#define 	WK2124_PE       0x01

#define 	B600   		0
#define 	B1200  		1
#define 	B2400   	2
#define 	B4800   	3
#define 	B9600   	4
#define 	B19200   	5
#define 	B38400   	6
#define 	B76800   	7
#define 	B1800   	8
#define 	B3600   	9
#define 	B7200   	10
#define 	B14400   	11
#define 	B28800   	12
#define 	B57600   	13
#define 	B115200   	14
#define 	B230400   	15


uint8_t WK2124_SPI_ReadWriteByte(uint8_t txData);

void WK2124_IO_Init(void) 
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(	WK2124_RST_RCC , ENABLE );	
	GPIO_InitStructure.GPIO_Pin = WK2124_RST_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP ;  //推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(WK2124_RST_PORT, &GPIO_InitStructure);	

	RCC_APB2PeriphClockCmd(	WK2124_CS_RCC , ENABLE );	
	GPIO_InitStructure.GPIO_Pin = WK2124_CS_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP ;  //推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(WK2124_CS_PORT, &GPIO_InitStructure);
	
  	RCC_APB2PeriphClockCmd(	WK2124_SCK_RCC, ENABLE );	
	GPIO_InitStructure.GPIO_Pin = WK2124_SCK_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP ;  //推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(WK2124_SCK_PORT, &GPIO_InitStructure);	

	RCC_APB2PeriphClockCmd(	WK2124_MOSI_RCC, ENABLE );	
	GPIO_InitStructure.GPIO_Pin = WK2124_MOSI_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP ;  //推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(WK2124_MOSI_PORT, &GPIO_InitStructure);

	RCC_APB2PeriphClockCmd(	WK2124_MISO_RCC, ENABLE );	
	GPIO_InitStructure.GPIO_Pin = WK2124_MISO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU  ;  //浮空输入
	GPIO_Init(WK2124_MISO_PORT, &GPIO_InitStructure);
	
	
	WK2124_RST_1;
	WK2124_CS_1;
	WK2124_SPI_ReadWriteByte(0xff);
}

uint8_t WK2124_SPI_ReadWriteByte(uint8_t txData)
{		
	uint8_t i;
	uint8_t rxData = 0;
	for(i = 0; i < 8; i++)
	{
		WK2124_SCK_0;
		//数据发送
		if(txData & 0x80){        
			WK2124_MOSI_1;
		}else{
			WK2124_MOSI_0;
		}
		txData <<= 1;
		WK2124_SCK_1;
		//数据接收
		rxData <<= 1;
		if(WK2124_MISO_READ) {
			rxData |= 0x01;
		}
	}
	WK2124_SCK_0;
	return rxData;		
}

void WK2124_Reset(void)
{
	uint16_t i;
	WK2124_RST_1;
	WK2124_RST_0;
	i=720;
	while(--i);
	WK2124_RST_1;
	i=65500;
	while(--i);
}

void WK2124_Init(void)
{
	WK2124_IO_Init();
	WK2124_Reset();
}

void WK2124_Usart1_Init(uint32_t bound)
{
	Wk2124Init(1);
	Wk2124SetBaud(1,bound);
}

void WK2124_Usart2_Init(uint32_t bound)
{
	Wk2124Init(2);
	Wk2124SetBaud(2,bound);
}

void WK2124_Usart3_Init(uint32_t bound)
{
	Wk2124Init(3);
	Wk2124SetBaud(3,bound);
}

void WK2124_Usart4_Init(uint32_t bound)
{
	Wk2124Init(4);
	Wk2124SetBaud(4,bound);
}

/*************************************************************************/
//函数功能：写寄存器函数（前提是该寄存器可写，某些寄存器如果你写1，可能会自动置1，具体见数据手册)
//参数：port:为子串口的数(C0C1)
//      reg:为寄存器的地址(A3A2A1A0)
//      dat:为写入寄存器的数据
//注意：在子串口被打通的情况下，向FDAT写入的数据会通过TX引脚输出
//*************************************************************************/
void Wk2124WriteReg(uint8_t port,uint8_t reg,uint8_t dat)
{	 
	WK2124_CS_0;//片选使能
	WK2124_SPI_ReadWriteByte(((port-1)<<4)+reg); //写控制字节
	WK2124_SPI_ReadWriteByte(dat); //写数据
	WK2124_CS_1;//片选无效
}

/*************************************************************************/
//函数功能：读寄存器函数
//参数：port:为子串口的数(C0C1)
//      reg:为寄存器的地址(A3A2A1A0)
//      rec_data:为读取到的寄存器值
//注意：在子串口被打通的情况下，读FDAT，实际上就是读取uart的rx接收的数据
/*************************************************************************/
uint8_t Wk2124ReadReg(uint8_t port,uint8_t reg)
{	
	uint8_t rec_data; 
	WK2124_CS_0;	//片选使能
	WK2124_SPI_ReadWriteByte(0x40+((port-1)<<4)+reg);//写控制字节，控制命令构成见数据手册
	rec_data=WK2124_SPI_ReadWriteByte(0);//接收返回的数据
	WK2124_CS_1;	//片选无效	
	return rec_data;
}
/**************************** Wk2124WriteFifo*********************************************/
//函数功能：该函数为写FIFO函数，通过该函数写入的数据会直接进入子串口的发送FIFO，然后通过TX引脚发送
//参数：port：为子串口的端口号(C0\C1)
//      *wbuf:写入数据部分
//      len：  写入数据长度
//
/*************************************************************************/
void Wk2124WriteFifo(uint8_t port,uint8_t *wbuf,uint16_t len)
{	 
	uint16_t n;
	WK2124_CS_0; // 片选有效
	WK2124_SPI_ReadWriteByte(0x80+((port-1)<<4)); //写FIFO控制指令
	for(n=0;n<len;n++) {
		WK2124_SPI_ReadWriteByte(*(wbuf+n));
	} 
	WK2124_CS_1;	//片选无效
}

/**************************** Wk2124ReadFifo*********************************************/
//函数功能：该函数为读FIFO函数，通过该函数可以一次读出多个接收FIFO中的数据，最多256个字节
//参数：port：为子串口的端口号(C0\C1)
//      *rbuf:写入数据部分
//      len：  写入数据长度
//
/*************************************************************************/
void Wk2124ReadFifo(uint8_t port,uint8_t *rbuf,uint16_t len)
{	 
	uint16_t n;
	WK2124_CS_0;//片选有效
	WK2124_SPI_ReadWriteByte(0xc0+((port-1)<<4));	//写读fifo控制指令
	for(n=0;n<len;n++) {
		*(rbuf+n) = WK2124_SPI_ReadWriteByte(0); 
	}
	WK2124_CS_1;//片选无效										
}

/*************************************************************************/
//函数功能:此函数主要是通过读写wk2124的寄存器来判断主接口的通信时序是否有问题
//参数：无
//返回值：0成功  1失败
/*************************************************************************/
uint8_t Wk2124Test(void)
{
	uint8_t rec_data;
   //主接口为SPI	
	rec_data = Wk2124ReadReg(WK2124_GPORT,WK2124_GENA);
	if(rec_data==0x30)	return 0;
	else return 1;
}

/******************************Wk2124Init*******************************************/
//函数功能：本函数主要会初始化一些芯片基本寄存器；
/*********************************************************************************/
void Wk2124Init(uint8_t port)
{
	unsigned char gena,grst,gier,sier,scr;
	//使能子串口时钟
  	gena=Wk2124ReadReg(WK2124_GPORT,WK2124_GENA); 
	switch (port) {
		case 1://使能子串口1的时钟
			gena|=WK2124_UT1EN;
			Wk2124WriteReg(WK2124_GPORT,WK2124_GENA,gena);
		break;
		case 2://使能子串口2的时钟
			gena|=WK2124_UT2EN;
			Wk2124WriteReg(WK2124_GPORT,WK2124_GENA,gena);
		break;
		case 3://使能子串口3的时钟
      gena|=WK2124_UT3EN;
		  Wk2124WriteReg(WK2124_GPORT,WK2124_GENA,gena);
    break;
		case 4://使能子串口4的时钟
      gena|=WK2124_UT4EN;
		  Wk2124WriteReg(WK2124_GPORT,WK2124_GENA,gena);
     break;
	}	
	//软件复位子串口
	grst=Wk2124ReadReg(WK2124_GPORT,WK2124_GRST); 
	switch (port) {
		case 1://软件复位子串口1
			grst|=WK2124_UT1RST;
		  Wk2124WriteReg(WK2124_GPORT,WK2124_GRST,grst);
    break;
		case 2://软件复位子串口2
      grst|=WK2124_UT2RST;
		  Wk2124WriteReg(WK2124_GPORT,WK2124_GRST,grst);
    break;
		case 3://软件复位子串口3
      grst|=WK2124_UT3RST;
		  Wk2124WriteReg(WK2124_GPORT,WK2124_GRST,grst);
    break;
		case 4://软件复位子串口4
      grst|=WK2124_UT4RST;
		  Wk2124WriteReg(WK2124_GPORT,WK2124_GRST,grst);
    break;
	}	
  //使能子串口中断，包括子串口总中断和子串口内部的接收中断，和设置中断触点
	gier=Wk2124ReadReg(WK2124_GPORT,WK2124_GIER); 
	switch (port) {
    case 1://子串口1中断使能
      	gier|=WK2124_UT1IE;
		Wk2124WriteReg(WK2124_GPORT,WK2124_GIER,gier);
    	break;
	case 2://子串口2中断使能
      	gier|=WK2124_UT2IE;
		Wk2124WriteReg(WK2124_GPORT,WK2124_GIER,gier);
    	break;
	case 3://子串口3中断使能
      	gier|=WK2124_UT3IE;
		Wk2124WriteReg(WK2124_GPORT,WK2124_GIER,gier);
    	break;
	case 4://子串口4中断使能
      	gier|=WK2124_UT4IE;
		Wk2124WriteReg(WK2124_GPORT,WK2124_GIER,gier);
    	break;
	 }	 
	 //使能子串口接收触点中断和超时中断
	 sier=Wk2124ReadReg(port,WK2124_SIER); 
	 sier |= WK2124_RFTRIG_IEN|WK2124_RXOUT_IEN; //超时中断
	 sier |= WK2124_RFTRIG_IEN;
	 Wk2124WriteReg(port,WK2124_SIER,sier);
	 // 初始化FIFO和设置固定中断触点
	 Wk2124WriteReg(port,WK2124_FCR,0XFF);
	 //设置任意中断触点，如果下面的设置有效，那么上面FCR寄存器中断的固定中断触点将失效
	 Wk2124WriteReg(port,WK2124_SPAGE,1);//切换到page1
	 Wk2124WriteReg(port,WK2124_RFTL,0Xff);//设置接收触点256个字节
//	 Wk2124WriteReg(port,WK2124_RFTL,0X08);//设置接收触点8个字节
	 Wk2124WriteReg(port,WK2124_TFTL,0Xff);//设置发送触点为256个字节
	 Wk2124WriteReg(port,WK2124_SPAGE,0);//切换到page0 
	 //使能子串口的发送和接收使能
	 scr=Wk2124ReadReg(port,WK2124_SCR); 
	 scr|=WK2124_TXEN|WK2124_RXEN;
	 Wk2124WriteReg(port,WK2124_SCR,scr);
}

/******************************Wk2124Close*******************************************/
//函数功能：本函数会关闭当前子串口，和复位初始值；
/*********************************************************************************/
void Wk2124Close(uint8_t port)
{
  uint8_t gena,grst;
	//复位子串口
	grst=Wk2124ReadReg(WK2124_GPORT,WK2124_GRST); 
	switch(port) {
		case 1://软件复位子串口1
			grst|=WK2124_UT1RST;
		  Wk2124WriteReg(WK2124_GPORT,WK2124_GRST,grst);
    break;
		case 2://软件复位子串口2
      grst|=WK2124_UT2RST;
		  Wk2124WriteReg(WK2124_GPORT,WK2124_GRST,grst);
    break;
		case 3://软件复位子串口3
      grst|=WK2124_UT3RST;
		  Wk2124WriteReg(WK2124_GPORT,WK2124_GRST,grst);
    break;
		case 4://软件复位子串口4
      grst|=WK2124_UT4RST;
		  Wk2124WriteReg(WK2124_GPORT,WK2124_GRST,grst);
    break;
	 }	
	//关闭子串口时钟
  gena=Wk2124ReadReg(WK2124_GPORT,WK2124_GENA); 
	switch(port) {
  case 1://使能子串口1的时钟
		gena&=~WK2124_UT1EN;
		Wk2124WriteReg(WK2124_GPORT,WK2124_GENA,gena);
  break;
	case 2://使能子串口2的时钟
    gena&=~WK2124_UT2EN;
		Wk2124WriteReg(WK2124_GPORT,WK2124_GENA,gena);
  break;
	case 3://使能子串口3的时钟
    gena&=~WK2124_UT3EN;
		Wk2124WriteReg(WK2124_GPORT,WK2124_GENA,gena);
  break;
	case 4://使能子串口4的时钟
    gena&=~WK2124_UT4EN;
		Wk2124WriteReg(WK2124_GPORT,WK2124_GENA,gena);
  break;
	}	
}






/**************************Wk2124SetBaud*******************************************************/
//函数功能：设置子串口波特率函数、此函数中波特率的匹配值是根据11.0592Mhz下的外部晶振计算的
// port:子串口号
// baud:波特率大小.波特率表示方式，
//
/**************************Wk2124SetBaud*******************************************************/
void Wk2124SetBaud(uint8_t port,uint32_t baud)
{  
	uint8_t baud1,baud0,pres,scr;
	//如下波特率相应的寄存器值，是在外部时钟为11.0592的情况下计算所得，如果使用其他晶振，需要重新计算
	switch (baud)	{
	case 600:   	baud1=0x4;  baud0=0x7f; pres=0; break;
    case 1200:  	baud1=0x2;  baud0=0x3F; pres=0; break;
    case 2400:		baud1=0x1;	baud0=0x1f;	pres=0;	break;
    case 4800:		baud1=0x00;	baud0=0x8f;	pres=0;	break;
    case 9600:		baud1=0x00;	baud0=0x47;	pres=0;	break;
    case 19200:		baud1=0x00;	baud0=0x23;	pres=0;	break;
    case 38400:		baud1=0x00;	baud0=0x11;	pres=0;	break;	
    case 76800:		baud1=0x00;	baud0=0x08;	pres=0;	break; 
    case 1800:		baud1=0x01;	baud0=0x7f;	pres=0;	break;
    case 3600:		baud1=0x00;	baud0=0xbf;	pres=0;	break;
    case 7200:		baud1=0x00;	baud0=0x5f;	pres=0;	break;
    case 14400:		baud1=0x00;	baud0=0x2f;	pres=0;	break;
    case 28800:		baud1=0x00;	baud0=0x17;	pres=0;	break;
    case 57600:	 	baud1=0x00;	baud0=0x0b;	pres=0; break;
    case 115200:	baud1=0x00;	baud0=0x05;	pres=0;	break;
    case 230400:	baud1=0x00;	baud0=0x02;	pres=0;	break;
    default:		baud1=0x00;	baud0=0x00;	pres=0; break;	
  }
	//关掉子串口收发使能
	scr=Wk2124ReadReg(port,WK2124_SCR); 
	Wk2124WriteReg(port,WK2124_SCR,0);
	//设置波特率相关寄存器
	Wk2124WriteReg(port,WK2124_SPAGE,1);//切换到page1
	Wk2124WriteReg(port,WK2124_BAUD1,baud1);
	Wk2124WriteReg(port,WK2124_BAUD0,baud0);
	Wk2124WriteReg(port,WK2124_PRES,pres);
	Wk2124WriteReg(port,WK2124_SPAGE,0);//切换到page0 
	//使能子串口收发使能
	Wk2124WriteReg(port,WK2124_SCR,scr);
}

/*****************************Wk2124SendBuf****************************************/
//本函数为子串口发送数据的函数，发送数据到子串口的FIFO.然后通过再发送
//参数说明：port：子串口端口号
//          *sendbuf:需要发送的数据buf
//          len：需要发送数据的长度
// 函数返回值：实际成功发送的数据
//说明：调用此函数只是把数据写入子串口的发送FIFO，然后再发送。1、首先确认子串口的发送FIFO有多少数据，根据具体情况、
//确定写入FIFO数据的个数，
/*********************************************************************/
uint32_t Wk2124SendBuf(uint8_t port,uint8_t *sendbuf,uint32_t len)
{
	uint32_t ret,tfcnt,sendlen;
	uint8_t  fsr;
	fsr = Wk2124ReadReg(port,WK2124_FSR);
	if(~fsr&WK2124_TFULL ) {    //子串口发送FIFO未满
		tfcnt=Wk2124ReadReg(port,WK2124_TFCNT);//读子串口发送fifo中数据个数
		sendlen=256-tfcnt;//FIFO能写入的最多字节数
		if(sendlen<len) {
			ret=sendlen; 
			Wk2124WriteFifo(port,sendbuf,sendlen);
		}
		else {
			Wk2124WriteFifo(port,sendbuf,len);
			ret=len;
		}
	}
	return ret;
}

/*****************************Wk2124GetBuf****************************************/
//本函数为子串口接收数据函数
//参数说明：port：子串口端口号
//          *getbuf:接收到的数据buf
// 函数返回值：实际接收到的数据个数
/*********************************************************************/
uint32_t Wk2124GetBuf(uint8_t port,uint8_t *getbuf)
{
	uint32_t ret=0,rfcnt;
	uint8_t fsr;
	fsr=Wk2124ReadReg(port,WK2124_FSR);
	if(fsr&WK2124_RDAT ) { //子串口发送FIFO未满
		rfcnt=Wk2124ReadReg(port,WK2124_RFCNT);//读子串口发送fifo中数据个数
		if(rfcnt==0) { //当RFCNT寄存器为0的时候，有两种情况，可能是256或者是0，这个时候通过FSR来判断，如果FSR显示接收FIFO不为空，就为256个字节
			rfcnt=256;
		}
		Wk2124ReadFifo(port,getbuf,rfcnt);
		ret=rfcnt;
	}
	return ret;	
}

void WK2124_Usart1_SendArray(uint8_t *array, uint16_t num)
{
	uint16_t i;
	for(i=0; i<num; i++) {
	  Wk2124WriteReg(1,WK2124_FDAT,array[i]);	 
  }
}

void WK2124_Usart1_SendString(char *str)
{
	uint16_t k=0;
  do 
  {
		Wk2124WriteReg(1,WK2124_FDAT,*(str + k));	 
    k++;
  } 
	while(*(str + k)!='\0');
}

void WK2124_Usart2_SendArray(uint8_t *array, uint16_t num)
{
	uint16_t i;
	for(i=0; i<num; i++) {
	  Wk2124WriteReg(2,WK2124_FDAT,array[i]);	 
  }
}

void WK2124_Usart2_SendString(char *str)
{
	uint16_t k=0;
  do 
  {
		Wk2124WriteReg(2,WK2124_FDAT,*(str + k));	 
    k++;
  } 
	while(*(str + k)!='\0');
}

void WK2124_Usart3_SendArray(uint8_t *array, uint16_t num)
{
	uint16_t i;
	for(i=0; i<num; i++) {
	  Wk2124WriteReg(3,WK2124_FDAT,array[i]);	 
  }
}

void WK2124_Usart3_SendString(char *str)
{
	uint16_t k=0;
  do 
  {
		Wk2124WriteReg(3,WK2124_FDAT,*(str + k));	 
    k++;
  } 
	while(*(str + k)!='\0');
}

void WK2124_Usart4_SendArray(uint8_t *array, uint16_t num)
{
	uint16_t i;
	for(i=0; i<num; i++) {
	  Wk2124WriteReg(4,WK2124_FDAT,array[i]);	 
  }
}

void WK2124_Usart4_SendString(char *str)
{
	uint16_t k=0;
  do 
  {
		Wk2124WriteReg(4,WK2124_FDAT,*(str + k));	 
    k++;
  } 
	while(*(str + k)!='\0');
}

uint16_t WK2124_Usart1_Get_Data(uint8_t *dat)
{
	uint16_t i=0;
	while((Wk2124ReadReg(1,WK2124_FSR)&WK2124_RDAT))//判断接收fifo中是否有数据，直到把FIFO读空
	{
		dat[i++] = Wk2124ReadReg(1,WK2124_FDAT);
		__NOP();__NOP();__NOP();__NOP();__NOP();
	}
	dat[i] = 0;
  return i;				
}

uint16_t WK2124_Usart2_Get_Data(uint8_t *dat)
{
	uint16_t i=0;
	while((Wk2124ReadReg(2,WK2124_FSR)&WK2124_RDAT))//判断接收fifo中是否有数据，直到把FIFO读空
	{
		dat[i++] = Wk2124ReadReg(2,WK2124_FDAT);
		__NOP();__NOP();__NOP();__NOP();__NOP();
	}
	dat[i] = 0;
  return i;				
}

uint16_t WK2124_Usart3_Get_Data(uint8_t *dat)
{
	uint16_t i=0;
	while((Wk2124ReadReg(3,WK2124_FSR)&WK2124_RDAT))//判断接收fifo中是否有数据，直到把FIFO读空
	{
		dat[i++] = Wk2124ReadReg(3,WK2124_FDAT);
		__NOP();__NOP();__NOP();__NOP();__NOP();
	}
	dat[i] = 0;
  return i;				
}

uint16_t WK2124_Usart4_Get_Data(uint8_t *dat)
{
	uint16_t i=0;
	while((Wk2124ReadReg(4,WK2124_FSR)&WK2124_RDAT))//判断接收fifo中是否有数据，直到把FIFO读空
	{
		dat[i++] = Wk2124ReadReg(4,WK2124_FDAT);
		__NOP();__NOP();__NOP();__NOP();__NOP();
	}
	dat[i] = 0;
  return i;				
}

