// Український текст на дисплеї ILI9341 (240×320, SPI) з ESP32.
// Живлення й логіка дисплея: 3,3 В. Вивід LED дисплея підключіть до 3,3 В.
#include <UTFT.h>
#include <UTFTUa.h>

#if defined(CONFIG_IDF_TARGET_ESP32)
const int SDA_PIN = 23, SCL_PIN = 18, CS_PIN = 5, RST_PIN = 4, DC_PIN = 21;
#else
const int SDA_PIN = 6, SCL_PIN = 7, CS_PIN = 5, RST_PIN = 4, DC_PIN = 3;
#endif

// Порядок: модель, SDA (MOSI), SCL (SCK), CS, RESET, DC (RS)
UTFTUa tft(ILI9341_S5P, SDA_PIN, SCL_PIN, CS_PIN, RST_PIN, DC_PIN);

extern uint8_t SmallUaFont[];
extern uint8_t BigUaFont[];
extern uint8_t Isocpeur16x24[];
extern uint8_t Isocpeur24x32Bold[];

void setup()
{
  tft.InitLCD(PORTRAIT);
  tft.clrScr();
  tft.setColor(VGA_WHITE);
  tft.setBackColor(VGA_BLACK);

  tft.setFont(BigUaFont);
  tft.print("ҐґЄєІіЇї", CENTER, 10);

  tft.setFont(SmallUaFont);
  tft.print("Їжак з'їв ґанок", CENTER, 50);

  tft.setFont(Isocpeur16x24);
  tft.print("Ґанок Їжака", CENTER, 90);

  tft.setFont(Isocpeur24x32Bold);
  tft.print("U=52.6 В", CENTER, 140);

  tft.setColor(VGA_LIME);
  tft.drawRect(0, 0, tft.getDisplayXSize()-1, tft.getDisplayYSize()-1);
}

void loop()
{
}
