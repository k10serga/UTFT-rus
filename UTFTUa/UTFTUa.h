#ifndef _UTFT_UA_INCLUDED_
#define _UTFT_UA_INCLUDED_

#include <Arduino.h>
#include <UTFT.h>

/*
	UTFTUa — друк тексту в UTF-8 (українська та інша кирилиця) шрифтами UkrainianFonts.c / IsocpeurFonts.c.

	Коди символів у шрифтах:
	  32..126  ASCII, 127 — '°'
	  128..175 кирилиця, якої немає в латиниці (А, В, Е, К, М, Н, О, Р, С, Т, Х, а, е, о, р, с, у, х — з латиниці)
	  176..198 службові символи (батарея, сигнал, стрілки, смайли, квадрати)
	  199..204 Ґ ґ Є є Ї ї  (І і — латинські I i; апостроф ’ ʼ — ')
	Символ, якого немає в поточному шрифті, друкується як '?'.
*/

#define UTFTUA_GHE_UP_CAP   199  // Ґ
#define UTFTUA_GHE_UP_SMALL 200  // ґ
#define UTFTUA_YE_CAP       201  // Є
#define UTFTUA_YE_SMALL     202  // є
#define UTFTUA_YI_CAP       203  // Ї
#define UTFTUA_YI_SMALL     204  // ї

class UTFTUa : public UTFT {
public:
	UTFTUa(byte model, int RS, int WR, int CS, int RST, int SER=0);
	void print(const char *st, int x, int y, int deg=0);
	void print(String st, int x, int y, int deg=0);
	// Кількість символів (а не байтів) у рядку UTF-8 — для вирівнювання
	static int utf8Length(const char *st);
	// Перекодувати один символ: повертає код у шрифті, *len — скільки байтів з'їдено
	static uint8_t decodeChar(const char *st, uint8_t *len);
};

#endif
