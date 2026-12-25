// *** Hardwarespecific functions ***
#include <rom/ets_sys.h>

void UTFT::_hw_special_init()
{
	if (display_transfer_mode!=1)
		ets_printf("UTFT: на ESP32 працюють лише дисплеї з послідовним підключенням\n");
}

void UTFT::LCD_Writ_Bus(char VH,char VL, byte mode)
{
	if (mode!=1)
		return;		// паралельні шини не підтримуються

	if (display_serial_mode==SERIAL_4PIN)
	{
		// 9-бітний режим: першим іде біт «дані/команда»
		if (VH==1) { sbi(P_SDA, B_SDA); } else { cbi(P_SDA, B_SDA); }
		cbi(P_SCL, B_SCL); cbi(P_SCL, B_SCL);
		sbi(P_SCL, B_SCL); sbi(P_SCL, B_SCL);
	}
	else
	{
		if (VH==1) { sbi(P_RS, B_RS); } else { cbi(P_RS, B_RS); }
	}

	for (uint8_t m=0x80; m; m>>=1)
	{
		if (VL & m) { sbi(P_SDA, B_SDA); } else { cbi(P_SDA, B_SDA); }
		// Подвійний запис подовжує імпульс: на 240 МГц один може бути закоротким для дисплея
		cbi(P_SCL, B_SCL); cbi(P_SCL, B_SCL);
		sbi(P_SCL, B_SCL); sbi(P_SCL, B_SCL);
	}
}

void UTFT::_set_direction_registers(byte mode) {}
void UTFT::_fast_fill_16(int ch, int cl, long pix) {}
void UTFT::_fast_fill_8(int ch, long pix) {}

void UTFT::_convert_float(char *buf, double num, int width, byte prec)
{
	char format[10];

	sprintf(format, "%%%i.%if", width, prec);
	sprintf(buf, format, num);
}
