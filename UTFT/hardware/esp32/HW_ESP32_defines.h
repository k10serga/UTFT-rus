// ESP32, ESP32-S2, S3, C3, C6 та інші мікроконтролери з ядром Arduino-ESP32.
// Підтримуються дисплеї з послідовним підключенням (4 або 5 проводів).
//********************************************************************

// *** Hardwarespecific defines ***
// Поруч із регістром GPIO_OUT лежать GPIO_OUT_W1TS (+1 слово) і GPIO_OUT_W1TC (+2 слова).
// Запис у них міняє лише вказані виводи, тому не заважає іншому ядру та перериванням.
#define sbi(reg, bitmask) *((reg) + 1) = (bitmask)
#define cbi(reg, bitmask) *((reg) + 2) = (bitmask)
#define pulse_high(reg, bitmask) sbi(reg, bitmask); cbi(reg, bitmask);
#define pulse_low(reg, bitmask) cbi(reg, bitmask); sbi(reg, bitmask);

#define cport(port, data) port &= data
#define sport(port, data) port |= data

#define swap(type, i, j) {type t = i; i = j; j = t;}

#define fontbyte(x) cfont.font[x]

#define regtype volatile uint32_t
#define regsize uint32_t
#define bitmapdatatype unsigned short*
