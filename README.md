![Зразки тексту «Їжак ґанок Єва Іі» чотирма шрифтами: SmallUaFont 8×12, BigUaFont 16×16, Isocpeur16x24 та Isocpeur16x24Bold](docs/preview.png)

# UTFT-ua: українська мова для бібліотеки UTFT

Друк українського тексту на TFT-дисплеях з Arduino: пишете звичайний рядок в UTF-8, і літери Ґ Є Ї І виводяться правильно. У комплекті креслярський шрифт ISOCPEUR.

```cpp
#include <UTFT.h>
#include <UTFTUa.h>

UTFTUa tft(SSD1289, 52, 51, 45, 46);
extern uint8_t SmallUaFont[];

void setup() {
  tft.InitLCD(PORTRAIT);
  tft.setFont(SmallUaFont);
  tft.print("Їжак з'їв ґанок", CENTER, 20);
}
void loop() {}
```

## Встановлення

1. Скопіюйте папки `UTFT` і `UTFTUa` в директорію `libraries` вашої Arduino IDE.
2. Перезапустіть IDE та відкрийте приклад `UTFTUa_example.ino`.

## Шрифти

| Шрифт | Клітинка | Пам'ять |
|---|---|---|
| `SmallUaFont` | 8×12 | 2,1 КБ |
| `BigUaFont` | 16×16 | 5,5 КБ |
| `Isocpeur16x16` | 16×16 | 5,5 КБ |
| `Isocpeur16x24`, `Isocpeur16x24Bold` | 16×24 | 8,3 КБ |
| `Isocpeur24x32`, `Isocpeur24x32Bold` | 24×32 | 16,6 КБ |

Шрифти, які не використовуються, до прошивки не потрапляють. На AVR (Mega 2560) усі підключені шрифти разом мають уміститися в перші 64 КБ флешу.

Коди символів однакові в усіх цих шрифтах:

| Коди | Що |
|---|---|
| 32..126 | ASCII, 127 — `°` |
| 128..175 | кирилиця, якої немає в латиниці |
| 176..198 | службові символи: батарея, сигнал, стрілки, смайли |
| 199..204 | Ґ ґ Є є Ї ї |

Літери І та і беруться з латиниці, апостроф ’ друкується як `'`. Символ, якого немає у вибраному шрифті, друкується як `?`.

## Перехід зі старих назв

Бібліотека раніше називалася UTFTRus. У своєму скетчі замініть:

| Було | Стало |
|---|---|
| `UTFTRus`, `UTFTRus.h` | `UTFTUa`, `UTFTUa.h` |
| `SmallRusFont` | `SmallUaFont` |
| `BigRusFont` | `BigUaFont` |

Файл `RussianFonts.c` тепер `UkrainianFonts.c`. Стару папку `UTFTRus` з `libraries` видаліть.

## Генератор шрифтів

`UTFTUa/tools/make_fonts.py` перебудовує шрифти ISOCPEUR з вашого файлу `isocpeur.ttf`:

```
pip install pillow
python3 make_fonts.py шлях/isocpeur.ttf
```

ISOCPEUR належить Autodesk. У репозиторії є лише растрові зображення літер, сам файл шрифту не поширюється.

## Стан перевірки

- Приклад збирається для Arduino Mega 2560: 62,7 КБ, 24 % флешу. Повторити перевірку: `tools/build_avr.sh`.
- Перекодування UTF-8 перевірено тестом на ПК.
- Вивід на дисплей після останніх змін ще не перевірено.

## Походження

- Бібліотека [UTFT](http://henningkarlsen.com/electronics/library.php?id=52), автор Henning Karlsen.
- Форк [twsdwf/UTFT-rus](https://github.com/twsdwf/UTFT-rus), де з'явився друк кирилиці в UTF-8.
- [Кириличні шрифти](http://devicter.blogspot.ru/2013/11/utft-2-bigfont.html), автор Alexey Stepanov.

Більше інструментів для електроніки: [sparsit.com.ua/tools](https://www.sparsit.com.ua/tools/).

---

**English.** UTFT-ua adds Ukrainian UTF-8 text to the UTFT library for Arduino TFT displays, with 8×12 and 16×16 fonts and five bitmap fonts based on ISOCPEUR.
