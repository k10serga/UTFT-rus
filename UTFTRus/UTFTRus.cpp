#include <Arduino.h>
#include <UTFT.h>
#include "UTFTRus.h"

/**
	Таблиця перекодування російських літер у коди шрифту.
	Частина літер бере латинські символи, тому лінійного перетворення немає.
	Індекс: 0..32 — А..Я (Ё на місці 6), 33..65 — а..я (ё на місці 39).
*/
static const uint8_t utf8_rus_charmap[] PROGMEM = {
'A', 128, 'B', 129, 130, 'E', 131, 132, 133, 134,	// А Б В Г Д Е Ё Ж З И
135, 'K', 136, 'M', 'H', 'O', 137, 'P', 'C', 'T',	// Й К Л М Н О П Р С Т
138, 139, 'X', 140, 141, 142, 143, 144, 145, 146,	// У Ф Х Ц Ч Ш Щ Ъ Ы Ь
147, 148, 149,										// Э Ю Я
'a', 150, 151, 152, 153, 'e', 154, 155, 156, 157,	// а б в г д е ё ж з и
158, 159, 160, 161, 162, 'o', 163, 'p', 'c', 164,	// й к л м н о п р с т
'y', 165, 'x', 166, 167, 168, 169, 170, 171, 172,	// у ф х ц ч ш щ ъ ы ь
173, 174, 175										// э ю я
};

UTFTRus::UTFTRus(byte model, int RS, int WR, int CS, int RST, int SER)
	: UTFT(model, RS, WR, CS, RST, SER)
{
}

static uint8_t mapCodepoint(uint16_t cp)
{
	if (cp < 0x80)	return (uint8_t)cp;
	if (cp == 0x00B0) return 127;											// °
	if (cp >= 0x0410 && cp <= 0x0415) return pgm_read_byte(utf8_rus_charmap + (cp - 0x0410));		// А..Е
	if (cp == 0x0401) return pgm_read_byte(utf8_rus_charmap + 6);								// Ё
	if (cp >= 0x0416 && cp <= 0x042F) return pgm_read_byte(utf8_rus_charmap + (cp - 0x0410 + 1));	// Ж..Я
	if (cp >= 0x0430 && cp <= 0x0435) return pgm_read_byte(utf8_rus_charmap + (cp - 0x0430 + 33));	// а..е
	if (cp == 0x0451) return pgm_read_byte(utf8_rus_charmap + 39);								// ё
	if (cp >= 0x0436 && cp <= 0x044F) return pgm_read_byte(utf8_rus_charmap + (cp - 0x0430 + 34));	// ж..я
	switch (cp) {
		case 0x0490: return UTFTRUS_GHE_UP_CAP;		// Ґ
		case 0x0491: return UTFTRUS_GHE_UP_SMALL;	// ґ
		case 0x0404: return UTFTRUS_YE_CAP;			// Є
		case 0x0454: return UTFTRUS_YE_SMALL;		// є
		case 0x0407: return UTFTRUS_YI_CAP;			// Ї
		case 0x0457: return UTFTRUS_YI_SMALL;		// ї
		case 0x0406: return 'I';					// І
		case 0x0456: return 'i';					// і
		case 0x2019: case 0x02BC: case 0x2018: return '\'';	// апострофи
		case 0x00AB: case 0x00BB: case 0x201C: case 0x201D: return '"';	// лапки
		case 0x2013: case 0x2014: return '-';		// тире
	}
	return '?';
}

uint8_t UTFTRus::decodeChar(const char *st, uint8_t *len)
{
	uint8_t b0 = (uint8_t)st[0];
	if (b0 < 0x80) { *len = 1; return b0; }
	if ((b0 & 0xE0) == 0xC0 && (st[1] & 0xC0) == 0x80) {
		*len = 2;
		return mapCodepoint(((uint16_t)(b0 & 0x1F) << 6) | (st[1] & 0x3F));
	}
	if ((b0 & 0xF0) == 0xE0 && (st[1] & 0xC0) == 0x80 && (st[2] & 0xC0) == 0x80) {
		*len = 3;
		return mapCodepoint(((uint16_t)(b0 & 0x0F) << 12) | ((uint16_t)(st[1] & 0x3F) << 6) | (st[2] & 0x3F));
	}
	// 4-байтові або биті послідовності: пропускаємо продовження
	uint8_t n = 1;
	while (st[n] && ((uint8_t)st[n] & 0xC0) == 0x80 && n < 4) n++;
	*len = n;
	return '?';
}

int UTFTRus::utf8Length(const char *st)
{
	int n = 0;
	for (const unsigned char *p = (const unsigned char *)st; *p; p++)
		if ((*p & 0xC0) != 0x80) n++;
	return n;
}

void UTFTRus::print(const char *st, int x, int y, int deg)
{
	int stl = utf8Length(st);
	long w = (orient == PORTRAIT) ? disp_x_size : disp_y_size;

	if (x == RIGHT)  x = (w + 1) - (stl * cfont.x_size);
	if (x == CENTER) x = ((w + 1) - (stl * cfont.x_size)) / 2;

	int pos = 0;
	uint8_t len;
	while (*st) {
		uint8_t ch = decodeChar(st, &len);
		st += len;
		if (ch < cfont.offset || ch - cfont.offset >= cfont.numchars)
			ch = '?';			// символу немає в цьому шрифті
		if (deg == 0)
			printChar(ch, x + (pos * cfont.x_size), y);
		else
			rotateChar(ch, x, y, pos, deg);
		++pos;
	}
}

void UTFTRus::print(String st, int x, int y, int deg)
{
	print(st.c_str(), x, y, deg);
}
