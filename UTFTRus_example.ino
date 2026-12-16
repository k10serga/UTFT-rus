#include <UTFT.h>
#include <memorysaver.h>
#include <UTFTRus.h>

UTFTRus tft(SSD1289, 52, 51, 45, 46);
extern uint8_t SmallRusFont[];
extern uint8_t BigRusFont[];
extern uint8_t Isocpeur16x24[];      // ISOCPEUR: є також Isocpeur16x16, Isocpeur24x32 і жирні *Bold
extern uint8_t Isocpeur24x32Bold[];

void setup()
{
  tft.InitLCD(PORTRAIT);
  tft.clrScr();
  tft.setColor(VGA_BLACK);
  tft.fillRect(0,0, tft.getDisplayXSize()-1, tft.getDisplayYSize()-1);
  tft.setColor(VGA_WHITE);
  tft.setBackColor(VGA_TRANSPARENT);

  tft.setFont(BigRusFont);
  tft.print("АБВГДЕЁЖЗИЙКЛМН", 0, 0);
  tft.print("ОПРСТУФХШЩЬЫЪЭ", 0, 20);
  tft.print("ЮЯабвгдеёжзийкл", 0, 40);
  tft.print("мнопрстуфхцчшщь", 0, 60);
  tft.print("ыъэюя ҐґЄєІіЇї", 0, 80);

  tft.setFont(SmallRusFont);
  tft.print("Їжак з'їв ґанок, а Єва — ні", 0, 100);

  tft.setFont(Isocpeur16x24);
  tft.print("ISOCPEUR: Ґанок Їжака", CENTER, 130);

  tft.setFont(Isocpeur24x32Bold);
  tft.print("U=52.6 В", CENTER, 170);

  // Службові символи 176..198 є в усіх шрифтах: батарея, стрілки, смайли
  tft.setFont(SmallRusFont);
  char sym[] = { (char)176, (char)186, (char)191, 0 };
  tft.print(sym, 0, 220);
}

void loop()
{
}
