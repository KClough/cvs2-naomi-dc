/*
 * movelist.c  The moves of the fighter being played, on the RG DS Plus's lower screen: the game's own command lists, by
 * groove, with the buttons as they are set. Written for this port.
 * The lettering, the faces, the groove badges and the gold ground are the game's own, read from the player's disc image as it runs.
 * The game's thread only compares a few bytes a frame. A thread of its own draws a page when it changes, in memory, and copies
 * it into the one buffer that screen shows: no page flip or other display call once it is up, so the game's screen waits for nothing.
 */
#if defined(CVS2_RGDS) || defined(ML_TEST)

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ml_data.h"

enum { W = 1024, H = 768, CARDS = 8 };

typedef struct {
    signed char fighter, groove, snk;   /* fighter below 0: none yet; groove 0 to 5: C A P S N K */
    char button[7][8];                  /* the six attacks' and the taunt's, as printed on the handheld */
} ML_SHOW;

static uint32_t* px;                    /* the page */
static uint16_t face[128 * 128];
static int face_ok;

/* what each groove's supers need (pl_act.c); the grooves in their order */
static const char* const groove_super[6] = { "LV1-3", "LV1", "LV3", "LV1/3", "LV1/3", "LV3" };
static const char* const groove_rule[6] = {
    "Supers: light, medium or heavy button for level 1, 2 or 3",
    "Supers: level 1, for half the gauge",
    "Supers: level 3, on a full gauge",
    "Supers: level 1 when nearly beaten or in MAX, level 3 when both",
    "Supers: level 1 for one stock, level 3 in MAX",
    "Supers: level 3, while in rage",
};
/* what each groove can do (pl_ism_set, pl_sub.c) */
#define THROW { "Throw (close)", "4/6+c/f", 3 }
#define DASH { "Dash / Back Step", "66 / 44", 3 }
#define RUN { "Run / Back Step", "66 / 44", 3 }
#define HOP { "Short Hop", "\"Tap\" 8", 3 }
#define ROLL { "Roll", "a+d", 3 }
#define GCA { "Guard Cancel Attack", "\"While guarding\" 6+b+e", 3 }
#define FALL { "Safe Fall", "a+b \"as you land\"", 3 }
#define LATE { "Delayed Wake-Up", "a+b \"held while down\"", 3 }
static const ML_MOVE groove_moves[6][9] = {
    { ROLL, GCA, { "Guard in the Air", "\"AIR\" 4", 3 }, LATE, DASH, THROW },
    { { "Custom Combo", "c+f \"on a full gauge\"", 3 }, ROLL, GCA, FALL, DASH, THROW },
    { { "Parry (High)", "\"Tap\" 6 \"as it hits\"", 3 }, { "Parry (Low)", "\"Tap\" 2 \"as it hits\"", 3 },
      { "Parry (Air)", "\"AIR\" 6 \"as it hits\"", 3 }, LATE, HOP, DASH, THROW },
    { { "Charge the Gauge", "\"Hold\" c+f", 3 }, { "Dodge", "a+d", 3 }, GCA, LATE, HOP, RUN, THROW },
    { { "MAX", "c+f \"for one stock\"", 3 }, ROLL, GCA, { "Guard Cancel Roll", "\"While guarding\" a+d", 3 }, FALL, HOP, RUN, THROW },
    { { "Just Defend", "\"Guard as it hits\" 4/1", 3 }, { "Just Defend (Air)", "\"AIR\" 4/1 \"as it hits\"", 3 }, FALL, HOP, RUN, THROW },
};

/* ---- the game's pictures, on the player's own disc image (GDL-0008): a texture of a packed file (src/tex_load.c) ---- */
enum { YEL = 0xFFCC08, RED = 0xFF2200, BLU = 0x1144FF, BLK = 0x080808, WHT = 0xFFFFFF, FINE = 4, SHEET = 256 * FINE };
enum { FILES_AT = 0x0014A5A4, FACES_AT = 0x00A2A100, FACES_SIZE = 0x1A3EA0 };
static uint8_t* letters;                /* the slanted alphabet's sheet, FINE times as large, its edges made sharp */
static struct { short x, w; } glyph[64];    /* each letter's place in its cell, from '!' */
static uint32_t badge[6][33 * 55];      /* a groove's badge: its opacity above the colour */
static uint16_t* gold;                  /* the gold plate, 256 by 256, 565 */
static int pictures_ok;

static void unpack(const uint16_t* src, const uint16_t* stop, uint16_t* dst, int room) {       /* lz_unpack16, kept inside both */
    int flag = 0, bit = 0, n, w, at = 0;
    while (src < stop) {
        if (!bit) {
            flag = *src++;
            bit = 0x8000;
            continue;
        }
        if (flag & bit) {
            w = *src++;
            if (w >> 11) {
                n = w >> 11;
                w &= 0x7FF;
            } else {
                n = src < stop ? *src++ : 0;
            }
            if (!w && !n) {
                return;
            }
            for (; n > 0 && at < room; n--, at++) {
                dst[at] = w == 0 || w > at ? 0 : dst[at - w];
            }
        } else if (at < room) {
            dst[at++] = *src++;
        } else {
            return;
        }
        bit >>= 1;
    }
}
/* texture 256 by 256 at byte `at` of file no, unpacked, its rows from the top; NULL when the image isn't that disc's */
static uint16_t* picture(FILE* f, int no, uint32_t where, uint32_t size, uint32_t at) {
    uint32_t entry[2];
    uint16_t *pack, *all, *out = NULL;
    const int words = (int)(at / 2) + 256 * 256;
    int x, y, i;
    if (fseek(f, FILES_AT + no * 8L, SEEK_SET) != 0 || fread(entry, 4, 2, f) != 2 || entry[0] != where || entry[1] != size) {
        return NULL;
    }
    pack = malloc(size);
    all = calloc((size_t)words, 2);
    if (pack != NULL && all != NULL && fseek(f, (long)where, SEEK_SET) == 0 && fread(pack, 1, size, f) == size) {
        out = malloc(256 * 256 * 2);
        if (out != NULL) {
            unpack(pack, pack + size / 2, all, words);
            for (y = 0; y < 256; y++) {
                for (x = 0; x < 256; x++) {
                    int t = 0;
                    for (i = 0; i < 8; i++) {
                        t |= (y >> i & 1) << 2 * i | (x >> i & 1) << (2 * i + 1);
                    }
                    out[(255 - y) * 256 + x] = all[at / 2 + (uint32_t)t];
                }
            }
        }
    }
    free(pack);
    free(all);
    return out;
}

static int ink(const uint16_t* t, int x, int y) {       /* how white a dot of the alphabet is: its shadow left out */
    int c, v;
    if (x < 0 || y < 0 || x > 255 || y > 255) {
        return 0;
    }
    c = t[y * 256 + x];
    v = ((c >> 8 & 15) * 5 + (c >> 4 & 15) * 9 + (c & 15) * 2) * 17 / 16 * (c >> 12) / 15;
    return v < 70 ? 0 : v > 240 ? 255 : (v - 70) * 3 / 2;
}

static void letters_make(const uint16_t* t) {
    float way[FINE][5];
    float* rows = malloc(sizeof(float) * SHEET * 256);
    int x, y, i, k;
    if (rows == NULL) {
        return;
    }
    for (k = 0; k < FINE; k++) {        /* a dot and its neighbours, weighed by how near */
        const float at = (k + 0.5f) / FINE - 0.5f;
        float sum = 0;
        for (i = 0; i < 5; i++) {
            way[k][i] = expf(-(i - 2 - at) * (i - 2 - at) / (2 * 0.52f * 0.52f));
            sum += way[k][i];
        }
        for (i = 0; i < 5; i++) {
            way[k][i] /= sum;
        }
    }
    for (y = 0; y < 256; y++) {
        int v[260];
        for (x = 0; x < 260; x++) {
            v[x] = ink(t, x - 2, y);
        }
        for (x = 0; x < SHEET; x++) {
            const float* w = way[x % FINE];
            const int* p = v + x / FINE;
            rows[y * SHEET + x] = p[0] * w[0] + p[1] * w[1] + p[2] * w[2] + p[3] * w[3] + p[4] * w[4];
        }
    }
    for (y = 0; y < SHEET; y++) {
        const float* w = way[y % FINE];
        for (x = 0; x < SHEET; x++) {
            float s = 0;
            for (i = 0; i < 5; i++) {
                const int r = y / FINE + i - 2;
                s += r >= 0 && r < 256 ? rows[r * SHEET + x] * w[i] : 0;
            }
            s = (s - 92) * 5;
            letters[y * SHEET + x] = s <= 0 ? 0 : s >= 255 ? 255 : (uint8_t)s;
        }
    }
    free(rows);
    for (k = 0; k < 63; k++) {
        const int cx = k % 9 * 28 + 2, cy = k / 9 * 28;
        int lo = 28, hi = -1;
        for (y = 0; y < 28; y++) {
            for (x = 0; x < 28; x++) {
                if (ink(t, cx + x, cy + y)) {
                    lo = x < lo ? x : lo;
                    hi = x > hi ? x : hi;
                }
            }
        }
        glyph[k].x = (short)(hi < 0 ? 0 : lo);
        glyph[k].w = (short)(hi < 0 ? 0 : hi - lo + 1);
    }
}

static void badges_make(const uint16_t* t) {
    int g, x, y;
    for (g = 0; g < 6; g++) {
        for (y = 0; y < 33; y++) {
            for (x = 0; x < 55; x++) {
                const int c = t[(120 + g / 4 * 34 + y) * 256 + g % 4 * 56 + x];
                const int r = (c >> 8 & 15) * 17, gr = (c >> 4 & 15) * 17, b = (c & 15) * 17, low = gr < b ? gr : b;
                /* black and white kept, the red under them left out */
                badge[g][y * 55 + x] = r < 90 ? 0xFF000000u | BLK : r > gr + 40 ? (uint32_t)low << 24 | WHT
                                                                  : 0xFF000000u | (uint32_t)(r << 16 | gr << 8 | b);
            }
        }
    }
}

/* once, by the thread that draws */
static int pictures_read(const char* image) {
    FILE* f = fopen(image, "rb");
    uint16_t *a = NULL, *b = NULL;
    if (f != NULL) {
        a = picture(f, 0xDD, 0x05149740, 0x28DE0, 0);
        b = picture(f, 0xCB, 0x04D7C040, 0x30F60, 0x68000);
        gold = picture(f, 0xD1, 0x04EBF220, 0xBE7A0, 0x140000);
        fclose(f);
    }
    letters = malloc(SHEET * SHEET);
    if (a != NULL && b != NULL && gold != NULL && letters != NULL) {
        letters_make(a);
        badges_make(b);
        pictures_ok = 1;
    }
    free(a);
    free(b);
    return pictures_ok;
}
static void pictures_free(void) {
    free(letters);
    free(gold);
    letters = NULL, gold = NULL, pictures_ok = 0;
}

/* a fighter's face, DM01FAC, read one at a time */
static void face_read(const char* image, int fighter, int snk) {
    static uint16_t raw[128 * 128], pack[0x4800];
    uint32_t tbl[97], n;
    int x, y, i, no = fighter + snk * 48;
    FILE* f = fopen(image, "rb");
    face_ok = 0;
    if (f == NULL) {
        return;
    }
    if (fseek(f, FACES_AT, SEEK_SET) == 0 && fread(tbl, 4, 97, f) == 97 && tbl[0] == 0x200 && tbl[no] < tbl[no + 1] && tbl[no + 1] <= FACES_SIZE) {
        n = tbl[no + 1] - tbl[no];
        n = n > sizeof pack ? sizeof pack : n;
        if (fseek(f, FACES_AT + (long)tbl[no], SEEK_SET) == 0 && fread(pack, 1, n, f) == n) {
            memset(raw, 0, sizeof raw);
            unpack(pack, pack + n / 2, raw, 128 * 128);
            for (y = 0; y < 128; y++) {
                for (x = 0; x < 128; x++) {
                    int t = 0;
                    for (i = 0; i < 7; i++) {
                        t |= (y >> i & 1) << 2 * i | (x >> i & 1) << (2 * i + 1);
                    }
                    face[y * 128 + x] = raw[t];
                }
            }
            face_ok = 1;
        }
    }
    fclose(f);
}

/* ---- drawing ---- */
static uint32_t mix(uint32_t a, uint32_t b, int t) {     /* b over a, t of 255 */
    uint32_t rb = ((a & 0xFF00FF) * (uint32_t)(255 - t) + (b & 0xFF00FF) * (uint32_t)t + 0x800080) >> 8;
    uint32_t g = ((a & 0x00FF00) * (uint32_t)(255 - t) + (b & 0x00FF00) * (uint32_t)t + 0x008000) >> 8;
    return (rb & 0xFF00FF) | (g & 0x00FF00);
}
static void dot(int x, int y, uint32_t c, int a) {
    if (a > 0 && x >= 0 && y >= 0 && x < W && y < H) {
        uint32_t* p = px + y * W + x;
        *p = a >= 255 ? c : mix(*p, c, a);
    }
}
static void box(int x, int y, int w, int h, uint32_t c) {
    int i, j;
    for (j = y; j < y + h; j++) {
        for (i = x; i < x + w; i++) {
            dot(i, j, c, 255);
        }
    }
}
static int part(float inside) {         /* how much of a dot is in a shape whose edge is that far */
    return inside >= 0.5f ? 255 : inside <= -0.5f ? 0 : (int)((inside + 0.5f) * 255);
}
static void diamond(int cx, int cy, float r, uint32_t c) {
    int x, y;
    for (y = (int)-r - 1; y <= r + 1; y++) {
        for (x = (int)-r - 1; x <= r + 1; x++) {
            dot(cx + x, cy + y, c, part((r - abs(x) - abs(y)) * 0.7071f));
        }
    }
}

/* a word, its capitals h high from y; its own width times `thin` of 256. Drawn only with `drawn`; its width */
static int letters_run(const char* s, int x, int y, int h, int thin, uint32_t c, int drawn) {
    const float sy = h / 19.0f, sx = sy * thin / 256;
    const int tall = (int)(28 * sy);
    float pen = 0;
    y -= h * 4 / 25;
    for (; *s; s++) {
        const int ch = *s >= 'a' && *s <= 'z' ? *s - 32 : *s, k = ch - 33;
        int i, j, n, m, first, last;
        if (k < 0 || k > 62 || glyph[k].w == 0) {
            pen += 9 * sx;
            continue;
        }
        first = (int)floorf(pen), last = (int)ceilf(pen + glyph[k].w * sx);
        for (j = 0; drawn && j < tall; j++) {
            for (i = first; i <= last; i++) {
                int sum = 0;
                for (n = 0; n < 3; n++) {
                    const int v = (int)((j + (n + 0.5f) / 3) / sy * FINE);
                    for (m = 0; m < 3; m++) {
                        const float u = (i + (m + 0.5f) / 3 - pen) / sx;
                        if (u >= -0.5f && u < glyph[k].w + 0.5f && v < 28 * FINE) {
                            const int at = (int)((k % 9 * 28 + 2 + glyph[k].x + u) * FINE);
                            sum += at < SHEET ? letters[(k / 9 * 28 * FINE + v) * SHEET + at] : 0;
                        }
                    }
                }
                dot(x + i, y + j, c, sum / 9);
            }
        }
        pen += glyph[k].w * sx;
    }
    return (int)(pen + 0.99f);
}
static int text_w(const char* s, int h) {
    return letters_run(s, 0, 0, h, 256, 0, 0);
}
/* squeezed to `room` where it is longer, as the game's own names are; out: a black edge that wide */
static int text(const char* s, int x, int y, int h, uint32_t c, int room, int out) {
    const int w = text_w(s, h), thin = w > room ? room * 256 / w : 256;
    int i, j;
    for (j = -out; j <= out; j++) {
        for (i = -out; i <= out; i++) {
            if (i || j) {
                letters_run(s, x + i, y + j, h, thin, BLK, 1);
            }
        }
    }
    return letters_run(s, x, y, h, thin, c, 1);
}

/* an arrow as the game's: yellow to orange, edged in black */
static void arrow(int way, int cx, int cy, int size) {
    static const float turn[10][2] = { { 0, 0 }, { -0.7071f, 0.7071f }, { 0, 1 }, { 0.7071f, 0.7071f }, { -1, 0 }, { 0, 0 },
                                       { 1, 0 }, { -0.7071f, -0.7071f }, { 0, -1 }, { 0.7071f, -0.7071f } };
    const float u = size * 40 / 96.0f, edge = size / 24.0f, c = turn[way][0], s = turn[way][1];
    const int half = size / 2 + 1;
    int x, y;
    for (y = -half; y <= half; y++) {
        const int down = (y + half) * 255 / (2 * half);
        for (x = -half; x <= half; x++) {
            const float a = (x * c + y * s) / u, b = fabsf(-x * s + y * c) / u;
            float shaft = a + 0.85f, head = a - 0.05f, slope = (0.72f * (0.95f - a) / 0.9f - b) * 0.7809f;
            shaft = fminf(fminf(shaft, 0.24f - b), 0.5f - a);
            head = fmaxf(shaft, fminf(head, slope)) * u;
            dot(cx + x, cy + y, BLK, part(head + edge));
            dot(cx + x, cy + y, mix(0xFFFA28, 0xFF8C0A, down), part(head));
        }
    }
}
static void turn_mark(int x, int cy, int size) {        /* a full turn of the stick */
    const float r = size * 0.38f, half = size * 0.065f;
    int i, j;
    for (j = -size / 2; j <= size / 2; j++) {
        for (i = -size / 2; i <= size / 2; i++) {
            const float d = half - fabsf(sqrtf((float)(i * i + j * j)) - r);
            if (!(i > 0 && j < 0 && -j < i * 1.2f)) {          /* open where it ends */
                dot(x + size / 2 + i, cy + j, BLK, part(d + 1.5f));
                dot(x + size / 2 + i, cy + j, 0xFFBE14, part(d));
            }
        }
    }
    arrow(2, x + size / 2 + (int)r, cy, size * 5 / 9);
}
/* a button by its label: punches red, kicks blue */
static void chip(const char* label, int k, int x, int cy, int size) {
    const uint32_t c = k < 3 ? RED : k < 6 ? BLU : 0x303030;
    const float r = size / 2.0f;
    const int h = size / 2, room = size * 72 / 100;
    int i, j, w = text_w(label, h);
    for (j = 0; j < size; j++) {
        for (i = 0; i < size; i++) {
            const float d = r - sqrtf((i + 0.5f - r) * (i + 0.5f - r) + (j + 0.5f - r) * (j + 0.5f - r));
            const int y = cy - size / 2 + j;
            dot(x + i, y, BLK, part(d));
            dot(x + i, y, WHT, part(d - 1.25f));
            dot(x + i, y, c, part(d - 3.5f));
        }
    }
    w = w > room ? room : w;
    text(label, x + (size - w) / 2, cy - h / 2, h, WHT, room, 1);
}

/* a line of tokens (gen.py) at a size: drawn from x with its middle at y, or only measured; its width */
static int line(const ML_SHOW* s, const char* in, const char* end, int size, int x, int y, int drawn) {
    static const int ways[3] = { 36, 29, 23 }, chips[3] = { 40, 32, 26 }, words[3] = { 18, 15, 13 };
    const int way = ways[size], ch = chips[size], h = words[size], x0 = x;
    for (; in < end; in++) {
        const char c = *in;
        int k, n;
        if (c >= '1' && c <= '9') {
            if (drawn) {
                arrow(c - '0', x + way / 2, y, way);
            }
            x += way + 1 + (in + 1 < end && !(in[1] >= '1' && in[1] <= '9') ? 4 : 0);
        } else if (c == 'o') {
            if (drawn) {
                turn_mark(x, y, way);
            }
            x += way + 5;
        } else if (c == 'h') {
            if (drawn) {
                text("HOLD", x + 2, y - h / 2, h, YEL, 999, 1);
            }
            x += text_w("HOLD", h) + 8;
        } else if (c == 'P' || c == 'K' || (c >= 'a' && c <= 'f') || c == 'S') {
            k = c == 'P' ? 0 : c == 'K' ? 3 : c == 'S' ? 6 : c - 'a';
            for (n = c == 'P' || c == 'K' ? 3 : 1; n > 0; n--, k++) {
                if (drawn) {
                    chip(s->button[k], k, x, y, ch);
                }
                x += ch + 2;
                if (n > 1) {            /* any one of the three */
                    if (drawn) {
                        text("/", x, y - h / 2, h * 17 / 20, WHT, 999, 1);
                    }
                    x += text_w("/", h * 17 / 20) + 1;
                }
            }
        } else if (c == '+' || c == '/') {
            const char word[2] = { c, 0 };
            if (drawn) {
                text(word, x + 1, y - h / 2, h, WHT, 999, 1);
            }
            x += text_w(word, h) + 5;
        } else if (c == ',') {
            x += ch / 4;
        } else if (c == '"') {
            char word[64];
            for (n = 0, in++; in < end && *in != '"'; in++) {
                if (n < 63) {
                    word[n++] = *in;
                }
            }
            word[n] = 0;
            if (drawn) {
                text(word, x + 2, y - h / 2, h, WHT, 999, 1);
            }
            x += text_w(word, h) + 9;
        }
    }
    return x - x0;
}

/* twice-as-large pictures: a 565 texture's colour between its dots, at 256ths of a dot */
static uint32_t c565(int c) {
    return (uint32_t)((c >> 11) * 255 / 31) << 16 | (uint32_t)((c >> 5 & 63) * 255 / 63) << 8 | (uint32_t)((c & 31) * 255 / 31);
}
static void ground(void) {              /* the gold plate, over and over */
    int x, y;
    for (y = 157; y < 722; y++) {
        const int v = (y - 160 + 340) % 340 * 128, v0 = v >> 8, v1 = v0 < 169 ? v0 + 1 : 169;
        for (x = 0; x < W; x++) {
            const int u = x % 340 * 128, u0 = u >> 8, u1 = u0 < 169 ? u0 + 1 : 169;
            const uint16_t *a = gold + (86 + v0) * 256, *b = gold + (86 + v1) * 256;
            px[y * W + x] = mix(mix(c565(a[u0]), c565(a[u1]), u & 255), mix(c565(b[u0]), c565(b[u1]), u & 255), v & 255);
        }
    }
}

static void frame(int x, int y, int w, int h) {         /* a black panel with a white line in it */
    box(x, y, w, h, BLK);
    box(x + 3, y + 3, w - 6, 2, WHT);
    box(x + 3, y + h - 5, w - 6, 2, WHT);
    box(x + 3, y + 3, 2, h - 6, WHT);
    box(x + w - 5, y + 3, 2, h - 6, WHT);
}

static void card(const ML_SHOW* s, const ML_MOVE* m, int x, int y) {
    enum { CW = 488, CH = 114 };
    static const uint32_t cols[4] = { YEL, RED, BLU, WHT };     /* a special, a super, a level 3 only, the groove's own */
    const int gone = m->kind == 2 && s->groove == 1;            /* the A groove has no level 3 */
    const char* tag = m->kind == 1 ? groove_super[(int)s->groove] : m->kind == 2 ? gone ? "NOT IN A-GROOVE" : "LV3 ONLY" : NULL;
    const char *l1 = m->in, *e1 = strchr(l1, '\n'), *l2 = e1 != NULL ? e1 + 1 : NULL;
    int i, j, size, tw = 0;
    if (e1 == NULL) {
        e1 = l1 + strlen(l1);
    }
    frame(x, y, CW, CH);
    diamond(x + 27, y + 25, 15, WHT);
    diamond(x + 27, y + 25, 12, gone ? 0x505050 : cols[m->kind]);
    if (tag != NULL) {
        tw = text_w(tag, 14) + 26;
        for (j = 8; j < 40; j++) {      /* its left side slanted as the letters are */
            for (i = CW - tw - 21; i < CW - 8; i++) {
                dot(x + i, y + j, gone ? 0x505050 : cols[m->kind], part(i - (CW - tw - 20 + (39.5f - j) / 2)));
            }
        }
        text(tag, x + CW - tw + 4, y + 17, 14, WHT, 999, 0);
        tw += 18;
    }
    i = CW - 62 - tw;                   /* a very long name smaller as well, so it isn't squeezed past reading */
    j = text_w(m->name, 19) * 7 / 10 > i ? 15 : 19;
    text(m->name, x + 50, y + 25 - j / 2, j, gone ? 0x909090 : m->kind == 0 ? YEL : WHT, i, 0);
    for (size = l2 != NULL ? 2 : 0; size < 2 && line(s, l1, e1, size, 0, 0, 0) > CW - 34; size++) {
    }
    line(s, l1, e1, size, x + 16, y + (l2 != NULL ? 59 : 77), 1);
    if (l2 != NULL) {
        line(s, l2, l2 + strlen(l2), size, x + 16, y + 90, 1);
    }
    for (j = 44; gone && j < CH - 5; j++) {
        for (i = 5; i < CW - 5; i++) {
            dot(x + i, y + j, BLK, 140);
        }
    }
}

static void portrait(int cx, int cy, int r) {
    int i, j, k;
    for (j = -r; j <= r; j++) {
        for (i = -r; i <= r; i++) {
            const int a = part((r - abs(i) - abs(j)) * 0.7071f);
            const int u = (i + r) * (127 << 8) / (2 * r), v = (j + r) * (127 << 8) / (2 * r);
            uint32_t c[4];
            for (k = 0; a && k < 4; k++) {
                const int fx = (u >> 8) + (k & 1), fy = 127 - (v >> 8) - (k >> 1);
                const uint16_t t = face_ok && fx < 128 && fy >= 0 ? face[fy * 128 + fx] : 0;
                c[k] = t & 0x8000 ? (uint32_t)((t >> 10 & 31) * 255 / 31) << 16 | (uint32_t)((t >> 5 & 31) * 255 / 31) << 8 | (uint32_t)((t & 31) * 255 / 31)
                                  : WHT;        /* white behind it, as on the select screen */
            }
            if (a) {
                dot(cx + i, cy + j, mix(mix(c[0], c[1], u & 255), mix(c[2], c[3], u & 255), v & 255), a);
            }
        }
    }
}

static void groove_badge(int g, int cx, int cy) {
    enum { BW = 97, BH = 58 };
    int x, y, k;
    diamond(cx, cy, 76, BLK);
    diamond(cx, cy, 74, WHT);
    diamond(cx, cy, 69, BLK);
    diamond(cx, cy, 65, RED);
    for (y = 0; y < BH; y++) {
        for (x = 0; x < BW; x++) {
            const int u = x * (54 << 8) / (BW - 1), v = y * (32 << 8) / (BH - 1);
            int sum[4] = { 0, 0, 0, 0 };
            for (k = 0; k < 4; k++) {
                const int fx = (u >> 8) + (k & 1), fy = (v >> 8) + (k >> 1);
                const int part_of = (k & 1 ? u & 255 : 256 - (u & 255)) * (k >> 1 ? v & 255 : 256 - (v & 255)) >> 8;
                const uint32_t c = fx < 55 && fy < 33 ? badge[g][fy * 55 + fx] : 0;
                const int a = (int)(c >> 24) * part_of;
                sum[3] += a, sum[0] += (int)(c >> 16 & 255) * (a >> 4), sum[1] += (int)(c >> 8 & 255) * (a >> 4), sum[2] += (int)(c & 255) * (a >> 4);
            }
            if (sum[3] >> 4) {
                const int n = sum[3] >> 4, r = sum[0] / n, gr = sum[1] / n, b = sum[2] / n;
                dot(cx - BW / 2 + x, cy - BH / 2 + y, (uint32_t)((r > 255 ? 255 : r) << 16 | (gr > 255 ? 255 : gr) << 8 | (b > 255 ? 255 : b)), sum[3] >> 8);
            }
        }
    }
}

static int moves_of(const ML_MOVE* m) {
    int n = 0;
    while (m[n].name != NULL) {
        n++;
    }
    return n;
}
static int pages_of(const ML_SHOW* s) {
    return s->fighter < 0 ? 1 : (moves_of(ml_fighter[(int)s->fighter].m) + CARDS - 1) / CARDS + 1;
}

static void draw(const ML_SHOW* s, int page) {
    const int pages = pages_of(s);
    int i, j;
    box(0, 0, W, 150, BLK);
    box(0, 150, W, 4, WHT);
    box(0, 154, W, 3, BLK);
    ground();
    box(0, 722, W, 2, WHT);
    box(0, 724, W, H - 724, BLK);
    if (s->fighter < 0) {
        const char* t = "CAPCOM VS. SNK 2";
        text(t, (W - text_w(t, 50)) / 2, 52, 50, WHT, W, 0);
        frame(212, 380, 600, 124);
        t = "COMMAND LIST";
        text(t, (W - text_w(t, 26)) / 2, 404, 26, YEL, W, 0);
        t = "YOUR FIGHTER'S MOVES APPEAR HERE";
        text(t, (W - 540) / 2 + (540 - (text_w(t, 18) < 540 ? text_w(t, 18) : 540)) / 2, 454, 18, WHT, 540, 0);
        return;
    }
    text(ml_fighter[(int)s->fighter].name, 176, 42, 50, WHT, 560, 0);
    text(page == pages - 1 ? "GROOVE MOVES" : "COMMAND LIST", 182, 108, 18, YEL, 500, 0);
    diamond(94, 82, 76, BLK);
    diamond(94, 82, 73, WHT);
    diamond(94, 82, 68, BLK);
    portrait(94, 82, 65);
    groove_badge(s->groove, 926, 82);
    {
        const ML_MOVE* m = page == pages - 1 ? groove_moves[(int)s->groove] : ml_fighter[(int)s->fighter].m + page * CARDS;
        for (i = 0; i < CARDS && m[i].name != NULL; i++) {
            card(s, &m[i], 18 + (i & 1) * 500, 172 + (i >> 1) * 124);
        }
        if (page == pages - 1) {        /* what its supers take, under the cards */
            const char* t = groove_rule[(int)s->groove];
            const int w = text_w(t, 16);
            box(18, 668, 988, 44, BLK);
            text(t, (W - (w > 940 ? 940 : w)) / 2, 682, 16, WHT, 940, 0);
        }
    }
    for (i = 0; i < 20; i++) {
        for (j = -13; j <= 13; j++) {
            dot(26 + i, 745 + j, YEL, part(i * 0.6f - abs(j)));
            dot(997 - i, 745 + j, YEL, part(i * 0.6f - abs(j)));
        }
    }
    text("PREV", 56, 737, 17, WHT, 200, 0);
    text("NEXT", 968 - text_w("NEXT", 17), 737, 17, WHT, 200, 0);
    for (i = 0; i < pages; i++) {
        const int x = W / 2 + i * 34 - (pages - 1) * 17;
        diamond(x, 745, 13, WHT);
        diamond(x, 745, 10, i == page ? YEL : 0x323232);
    }
}

#ifdef ML_TEST
/* movelist_test IMAGE OUTDIR [FIGHTER GROOVE PAGE]... : pages to files; the widths always looked at */
int main(int argc, char** argv) {
    ML_SHOW s = { 0, 0, 0, { "X", "Y", "R1", "A", "B", "R2", "START" } };
    int i, k, n, bad = 0, thin = 256;
    px = malloc(W * H * 4);
    if (!pictures_read(argv[1])) {
        printf("no pictures\n");
        return 1;
    }
    for (i = 0; i < 48 + 6; i++) {
        const ML_MOVE* m = i < 48 ? ml_fighter[i].m : groove_moves[i - 48];
        for (; m->name; m++) {
            const char *a = m->in, *e = strchr(a, '\n');
            const int room = 426 - (m->kind == 1 ? text_w("LV1/3", 14) + 44 : m->kind == 2 ? text_w("LV3 ONLY", 14) + 44 : 0);
            k = line(&s, a, e ? e : a + strlen(a), 2, 0, 0, 0);
            n = e ? line(&s, e + 1, e + 1 + strlen(e + 1), 2, 0, 0, 0) : 0;
            if (k > 460 || n > 460) {
                printf("too wide: %s, %s (%d, %d)\n", i < 48 ? ml_fighter[i].name : "groove", m->name, k, n);
                bad++;
            }
            n = text_w(m->name, 19);
            n = n > room ? room * 256 / n : 256;
            if (n < 170) {
                printf("squeezed to %d%%: %s\n", n * 100 / 256, m->name);
            }
            thin = n < thin ? n : thin;
        }
    }
    printf("lines too wide: %d, names squeezed to %d%% at most\n", bad, thin * 100 / 256);
    for (i = 3; i + 2 < argc; i += 3) {
        char name[256];
        FILE* f;
        s.fighter = (signed char)atoi(argv[i]), s.groove = (signed char)atoi(argv[i + 1]), s.snk = s.groove >= 3;
        if (s.fighter >= 0) {
            face_read(argv[1], s.fighter, s.snk);
        }
        n = atoi(argv[i + 2]) % pages_of(&s);
        draw(&s, n < 0 ? pages_of(&s) + n : n);
        snprintf(name, sizeof name, "%s/%d-%d-%d.ppm", argv[2], s.fighter, s.groove, n);
        f = fopen(name, "wb");
        fprintf(f, "P6 %d %d 255\n", W, H);
        for (k = 0; k < W * H; k++) {
            const unsigned char rgb[3] = { (unsigned char)(px[k] >> 16), (unsigned char)(px[k] >> 8), (unsigned char)px[k] };
            fwrite(rgb, 1, 3, f);
        }
        fclose(f);
    }
    free(px);
    pictures_free();
    return bad != 0;
}
#else
#include "movelist_rgds.inc"
#endif

#endif
