#include <REGX52.H>

#define KEY_DOWN 0
#define uchar unsigned char
#define byte uchar

sbit KEY_1 = P0^0;
sbit KEY_2 = P0^1;
sbit KEY_3 = P0^2;
sbit KEY_4 = P0^3;

void UART_Init() {
	PCON &= 0x7F;		//??????
	SCON = 0x50;		//8???,?????
	TMOD &= 0x0F;		//?????1???
	TMOD |= 0x20;		//?????1?8???????
	TL1 = 0xFD;		//??????
	TH1 = 0xFD;		//????????
	ET1 = 0;		//?????1??
	TR1 = 1;		//?????1
}

void UART_SendByte(byte Byte) {
	SBUF=Byte;
	while(TI==0);
	TI=0;
}

void UART_SendMessage(byte Bytes[], int len) {
	int i;
	for (i = 0; i < len; i++) {
		UART_SendByte(Bytes[i]);
	}
}

void UART_Routine() interrupt 4 {
	if (RI == 1) {
		RI=0;
	}
}

byte PRE[] = {
	0x57, 0xAB, 
	0x00, 0x02, 
	0x08, 
	0x00, 0x00
};

void Key_Scan() {
	int i = 0;
	byte j = 0x0C;
	
	UART_SendMessage(PRE, 7);
	
	if (KEY_1==KEY_DOWN) {
		//0x04; //A
		UART_SendByte(0x04);
		i++;
		j = j + 0x04;
	}
	if (KEY_2==KEY_DOWN) {
		//0x16; //S
		UART_SendByte(0x16);
		i++;
		j = j + 0x16;
	}
	if (KEY_3==KEY_DOWN) {
		//0x0E; //K
		UART_SendByte(0x0E);
		i++;
		j = j + 0x0E;
	}
	if (KEY_4==KEY_DOWN) {
		//0x0F; //L
		UART_SendByte(0x0F);
		i++;
		j = j + 0x0F;
	}
	for(;i < 6; i++) {
		UART_SendByte(0x00);
	}
	j %= 256;
	UART_SendByte(j);
}

void debug() {
	UART_SendByte(KEY_1);
	UART_SendByte(KEY_2);
	UART_SendByte(KEY_3);
	UART_SendByte(KEY_4);
}

void main(){
	UART_Init();
	P0 = 0xFF;
	while(1) {
		//debug();
		Key_Scan();
	}
}