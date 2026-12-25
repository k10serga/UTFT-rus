#!/usr/bin/env python3
"""
Генератор шрифтів UTFTUa.

1. Додає українські літери (коди 199..204: Ґ ґ Є є Ї ї) у SmallUaFont і BigUaFont
   (у BigUaFont також додаються символи 176..198, масштабовані з SmallUaFont,
   щоб коди символів збігалися в усіх шрифтах).
2. Створює IsocpeurFonts.c з файлу шрифту ISOCPEUR (isocpeur.ttf, у репозиторій не входить).

Запуск:  python3 make_fonts.py path/to/isocpeur.ttf
Потрібно: pip install pillow
Раскладка кодів (однакова для всіх шрифтів):
  32..126  ASCII, 127 '°'
  128..175 кирилиця, якої немає в латиниці (порядок — як у utf8_cyr_charmap)
  176..198 службові символи (батарея, сигнал, стрілки, смайли, квадрати)
  199..204 Ґ ґ Є є Ї ї   (І і — латинські I i; апостроф — ')
"""
import copy, os, re, sys
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, '..', 'UkrainianFonts.c')
CYR = "БГДЁЖЗИЙЛПУФЦЧШЩЪЫЬЭЮЯбвгдёжзийклмнптфцчшщъыьэюя"
UKR = "ҐґЄєЇї"
FIRST, LAST = 32, 204

# ---------- читання/запис масивів ----------
def read_src():
    with open(SRC, encoding='cp1251', newline='') as f:
        return f.read()

def get_font(src, name):
    m = re.search(r'fontdatatype\s+' + name + r'\s*\[(\d+)\]\s*PROGMEM\s*=\s*\{(.*?)\};', src, re.S)
    body = re.sub(r'//[^\n]*', '', m.group(2))
    return [int(x, 16) for x in re.findall(r'0x[0-9A-Fa-f]+', body)]

def to_glyphs(vals):
    xs, ys = vals[0], vals[1]; bpg = xs * ys // 8; data = vals[4:]
    out = []
    for i in range(len(data) // bpg):
        g = data[i * bpg:(i + 1) * bpg]
        out.append([[(g[r * (xs // 8) + b] >> (7 - k)) & 1 for b in range(xs // 8) for k in range(8)] for r in range(ys)])
    return out

def glyph_bytes(g):
    res = []
    for row in g:
        for b in range(len(row) // 8):
            v = 0
            for k in range(8): v = (v << 1) | row[b * 8 + k]
            res.append(v)
    return res

def c_line(g, comment):
    return ','.join('0x%02X' % b for b in glyph_bytes(g)) + ', // ' + comment

# ---------- малювання українських літер з наявних ----------
def bbox(g):
    pts = [(x, y) for y, r in enumerate(g) for x, b in enumerate(r) if b]
    return min(p[0] for p in pts), max(p[0] for p in pts), min(p[1] for p in pts), max(p[1] for p in pts)

def mirror(g):
    x0, x1, _, _ = bbox(g); out = [[0] * len(r) for r in g]
    for y, r in enumerate(g):
        for x in range(x0, x1 + 1): out[y][x0 + x1 - x] = r[x]
    return out

def diff(a, b):
    return [[1 if a[y][x] and not b[y][x] else 0 for x in range(len(a[0]))] for y in range(len(a))]

def place(base, mark, dx):
    out = copy.deepcopy(base)
    for y, r in enumerate(mark):
        for x, b in enumerate(r):
            if b and 0 <= x + dx < len(r): out[y][x + dx] = 1
    return out

def center_dx(mark, target):
    mx0, mx1, _, _ = bbox(mark); tx0, tx1, _, _ = bbox(target)
    return round(((tx0 + tx1) - (mx0 + mx1)) / 2)

def upturn(g, h):
    x0, x1, y0, y1 = bbox(g)
    right = max(x for x, b in enumerate(g[y0]) if b)
    w = max(1, sum(g[y1]))
    out = copy.deepcopy(g)
    for k in range(1, h + 1):
        if y0 - k >= 0:
            for x in range(right - w + 1, right + 1): out[y0 - k][x] = 1
    return out

def ukrainian(gl, h_up):
    G = lambda c: gl[c - FIRST]
    dots_cap = diff(G(131), G(69))      # Ё - E
    dots_low = diff(G(154), G(101))     # ё - e
    I, i = G(73), G(105)
    _, _, xh, _ = bbox(G(110))          # верх x-висоти (n)
    i_nodot = [[0] * len(r) if y < xh else r[:] for y, r in enumerate(i)]
    return [upturn(G(129), h_up), upturn(G(152), h_up), mirror(G(147)), mirror(G(173)),
            place(I, dots_cap, center_dx(dots_cap, I)), place(i_nodot, dots_low, center_dx(dots_low, i_nodot))]

def scale(g, xs, ys):
    sy, sx = len(g), len(g[0])
    return [[g[min(sy - 1, y * sy // ys)][min(sx - 1, x * sx // xs)] for x in range(xs)] for y in range(ys)]

def patch_font(src, name, add_lines, count):
    m = re.search(r'(fontdatatype\s+' + name + r'\s*\[)(\d+)(\]\s*PROGMEM\s*=\s*\{)(.*?)(\};)', src, re.S)
    body = m.group(4)
    nl = '\r\n' if '\r\n' in body else '\n'
    # заголовок: 4-й байт = кількість символів
    hdr = re.search(r'^(0x[0-9A-F]{2},0x[0-9A-F]{2},0x20,)0x[0-9A-F]{2},', body, re.M | re.I)
    body = body[:hdr.start()] + hdr.group(1) + '0x%02X,' % count + body[hdr.end():]
    body = body.rstrip() + nl + nl.join(add_lines) + nl
    size = len(re.findall(r'0x[0-9A-Fa-f]+', re.sub(r'//[^\n]*', '', body)))
    return src[:m.start()] + m.group(1) + str(size) + m.group(3) + body + m.group(5) + src[m.end():]

def update_ukrainian():
    src = read_src()
    if 'Ґ' in src:
        print('UkrainianFonts.c уже містить українські літери — пропускаю'); return
    small = to_glyphs(get_font(src, 'SmallUaFont'))
    big = to_glyphs(get_font(src, 'BigUaFont'))
    assert len(small) == 198 - 32 + 1 and len(big) == 175 - 32 + 1
    names = ['Ґ 199', 'ґ 200', 'Є 201', 'є 202', 'Ї 203', 'ї 204']
    s_add = [c_line(g, n) for g, n in zip(ukrainian(small, 1), names)]
    sym = [scale(small[c - FIRST], 16, 16) for c in range(176, 199)]
    b_add = [c_line(g, 'символ %d' % c) for g, c in zip(sym, range(176, 199))]
    b_add += [c_line(g, n) for g, n in zip(ukrainian(big, 2), names)]
    cnt = LAST - FIRST + 1
    src = patch_font(src, 'SmallUaFont', s_add, cnt)
    src = patch_font(src, 'BigUaFont', b_add, cnt)
    with open(SRC, 'w', encoding='cp1251', newline='') as f:
        f.write(src)
    print('UkrainianFonts.c оновлено')

# ---------- ISOCPEUR ----------
def charset():
    cs = {c: chr(c) for c in range(32, 127)}
    cs[127] = '°'
    for i, ch in enumerate(CYR): cs[128 + i] = ch
    for i, ch in enumerate(UKR): cs[199 + i] = ch
    return cs

def raster(ttf, xs, ys):
    best = None
    for size in range(4, 200):
        f = ImageFont.truetype(ttf, size)
        top = min(f.getbbox(c)[1] for c in 'ЁЙЇÅ|'); bot = max(f.getbbox(c)[3] for c in 'yуЩДgj|')
        wid = max(f.getbbox(c)[2] - f.getbbox(c)[0] for c in 'WMЖШЩЮmшщжю')
        if bot - top <= ys and wid <= xs: best = (size, top)
        else: break
    size, top = best; f = ImageFont.truetype(ttf, size)
    out = {}
    for code, ch in charset().items():
        im = Image.new('L', (xs, ys), 0); d = ImageDraw.Draw(im); d.fontmode = '1'
        l, t, r, b = f.getbbox(ch)
        d.text(((xs - (r - l)) // 2 - l, -top), ch, font=f, fill=255)
        out[code] = [[1 if im.getpixel((x, y)) >= 128 else 0 for x in range(xs)] for y in range(ys)]
    return out

def make_iso(ttf):
    src = read_src()
    small = to_glyphs(get_font(src, 'SmallUaFont'))
    variants = [('Isocpeur16x16', 16, 16, False), ('Isocpeur16x24', 16, 24, False), ('Isocpeur24x32', 24, 32, False),
                ('Isocpeur16x24Bold', 16, 24, True), ('Isocpeur24x32Bold', 24, 32, True)]
    hdr = ('#if defined(__AVR__)\n\t#include <avr/pgmspace.h>\n\t#define fontdatatype const uint8_t\n'
           '#elif defined(__PIC32MX__)\n\t#define PROGMEM\n\t#define fontdatatype const unsigned char\n'
           '#elif defined(__arm__) || defined(ESP32)\n\t#define PROGMEM\n\t#define fontdatatype const unsigned char\n#endif\n\n'
           '// Растрові шрифти на основі ISOCPEUR (Autodesk) для UTFT / UTFTUa.\n'
           '// Згенеровано tools/make_fonts.py. Коди: 32..127 ASCII, 128..175 кирилиця,\n'
           '// 176..198 символи (як у SmallUaFont), 199..204 Ґ ґ Є є Ї ї.\n'
           '// Невикористані шрифти лінкер Arduino до прошивки не включає.\n\n')
    cs = charset(); parts = [hdr]
    for name, xs, ys, bold in variants:
        gl = raster(ttf, xs, ys)
        if bold:
            gl = {k: [[1 if (r[x] or (x > 0 and r[x - 1])) else 0 for x in range(xs)] for r in g] for k, g in gl.items()}
        for c in range(176, 199): gl[c] = scale(small[c - FIRST], xs, ys)
        cnt = LAST - FIRST + 1; total = 4 + cnt * xs * ys // 8
        lines = ['// %s — %dx%d, %d символів, %d байт' % (name, xs, ys, cnt, total),
                 'fontdatatype %s[%d] PROGMEM={' % (name, total), '0x%02X,0x%02X,0x%02X,0x%02X,' % (xs, ys, FIRST, cnt)]
        for c in range(FIRST, LAST + 1):
            lab = cs.get(c, 'символ %d' % c)
            if c == 92: lab = 'зворотна риска'  # «\\» у кінці коментаря склеює рядки C і губить наступний символ
            lines.append(c_line(gl[c], '%d %s' % (c, lab if c in cs else '')))
        lines.append('};\n')
        parts.append('\n'.join(lines) + '\n')
    out = os.path.join(HERE, '..', 'IsocpeurFonts.c')
    with open(out, 'w', encoding='utf-8', newline='\n') as f:
        f.write(''.join(parts))
    print('IsocpeurFonts.c створено')

if __name__ == '__main__':
    update_ukrainian()
    if len(sys.argv) > 1: make_iso(sys.argv[1])
    else: print('Шлях до isocpeur.ttf не вказано — IsocpeurFonts.c не створюю')
