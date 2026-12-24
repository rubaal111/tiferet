/* Codificador de ProRes 422 (10 bits, progresivo) para Tiferet, en C para WebAssembly con SIMD. Escrito para esta app a partir de SMPTE RDD 36:2022.
   Trabaja por bandas de renglones de macrobloques: cada worker codifica la suya y la página junta las rebanadas en el cuadro.
   (c) 2026, parte de Tiferet, GPL-3.0-or-later. */
#include <stdint.h>
#include <wasm_simd128.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef int16_t i16; typedef int32_t i32;
#define EX(n) __attribute__((export_name(#n)))
extern u8 __heap_base;
static u32 cima = 0;
/* memoria: se pide una vez por toma (medidas fijas) */
EX(pide) u8 *pide(u32 n) { if (!cima) cima = ((u32)(uintptr_t)&__heap_base + 63) & ~63u; u32 p = cima; cima = (cima + n + 63) & ~63u; u32 hay = (u32)__builtin_wasm_memory_size(0) << 16; if (cima > hay) { u32 mas = (cima - hay + 65535) >> 16; if (__builtin_wasm_memory_grow(0, mas) == (u32)-1) return 0; } return (u8 *)(uintptr_t)p; }

/* ── tablas de RDD 36 ── */
static const u8 SCAN[64] = {0,1,8,9,2,3,10,11,16,17,24,25,18,19,26,27,4,5,12,20,13,6,7,14,21,28,29,22,15,23,30,31,32,33,40,48,41,34,35,42,49,56,57,50,43,36,37,44,51,58,59,52,45,38,39,46,53,60,61,54,47,55,62,63};
static const u8 CB_RUN[16] = {0x06,0x06,0x05,0x05,0x04,0x29,0x29,0x29,0x29,0x28,0x28,0x28,0x28,0x28,0x28,0x4C}, CB_LEV[10] = {0x04,0x0A,0x05,0x06,0x04,0x28,0x28,0x28,0x28,0x4C}, CB_DC[7] = {0x04,0x28,0x28,0x4D,0x4D,0x70,0x70};
#define CB_DC0 0xB8
static const float AAN[8] = {1.0f, 1.387039845f, 1.306562965f, 1.175875602f, 1.0f, 0.785694958f, 0.541196100f, 0.275899379f};
static u8 WY[64], WC[64];                    /* matrices de peso (luma y croma) */
static float NY[64], NC[64];                 /* 1 / (escala AAN · peso), en orden del bloque */
EX(pesosY) u8 *pesosY(void) { return WY; }
EX(pesosC) u8 *pesosC(void) { return WC; }
/* un código (Rice / exp-Golomb) → largo y bits */
static inline u32 cod(u32 cb, u32 v, u32 *n) { u32 sw = (cb & 3) + 1, ro = cb >> 5, eo = (cb >> 2) & 7, lim = sw << ro;
  if (v >= lim) { v -= lim - (1u << eo); u32 e = 31 - __builtin_clz(v); *n = (e - eo + sw) + e + 1; return v; }
  u32 e = v >> ro; *n = e + 1 + ro; return (1u << ro) | (v & ((1u << ro) - 1)); }
#define NT 128
typedef struct { u32 c; u32 n; } VLC;
static VLC TR[16][NT], TL[10][NT]; static u8 LR[16][NT], LL[10][NT];
EX(prepara) void prepara(void) {
  for (int k = 0; k < 64; k++) { float a = AAN[k >> 3] * AAN[k & 7]; NY[k] = 1.f / (a * WY[k]); NC[k] = 1.f / (a * WC[k]); }
  for (int c = 0; c < 16; c++) for (u32 v = 0; v < NT; v++) { u32 n; TR[c][v].c = cod(CB_RUN[c], v, &n); TR[c][v].n = n; LR[c][v] = (u8)n; }
  /* el nivel lleva su signo pegado */
  for (int c = 0; c < 10; c++) for (u32 v = 0; v < NT; v++) { u32 n; TL[c][v].c = cod(CB_LEV[c], v, &n) << 1; TL[c][v].n = n + 1; LL[c][v] = (u8)(n + 1); } }

/* ── DCT de 8 × 8 en flotante (AAN), dos bloques de 4 columnas a la vez ── */
static inline void dct8(v128_t *d) {
  v128_t t0 = wasm_f32x4_add(d[0], d[7]), t7 = wasm_f32x4_sub(d[0], d[7]), t1 = wasm_f32x4_add(d[1], d[6]), t6 = wasm_f32x4_sub(d[1], d[6]), t2 = wasm_f32x4_add(d[2], d[5]), t5 = wasm_f32x4_sub(d[2], d[5]), t3 = wasm_f32x4_add(d[3], d[4]), t4 = wasm_f32x4_sub(d[3], d[4]);
  v128_t a = wasm_f32x4_add(t0, t3), e = wasm_f32x4_sub(t0, t3), b = wasm_f32x4_add(t1, t2), c = wasm_f32x4_sub(t1, t2);
  d[0] = wasm_f32x4_add(a, b); d[4] = wasm_f32x4_sub(a, b); v128_t z1 = wasm_f32x4_mul(wasm_f32x4_add(c, e), wasm_f32x4_const_splat(0.707106781f)); d[2] = wasm_f32x4_add(e, z1); d[6] = wasm_f32x4_sub(e, z1);
  a = wasm_f32x4_add(t4, t5); b = wasm_f32x4_add(t5, t6); c = wasm_f32x4_add(t6, t7);
  v128_t z5 = wasm_f32x4_mul(wasm_f32x4_sub(a, c), wasm_f32x4_const_splat(0.382683433f)), z2 = wasm_f32x4_add(wasm_f32x4_mul(a, wasm_f32x4_const_splat(0.541196100f)), z5), z4 = wasm_f32x4_add(wasm_f32x4_mul(c, wasm_f32x4_const_splat(1.306562965f)), z5), z3 = wasm_f32x4_mul(b, wasm_f32x4_const_splat(0.707106781f)), z11 = wasm_f32x4_add(t7, z3), z13 = wasm_f32x4_sub(t7, z3);
  d[5] = wasm_f32x4_add(z13, z2); d[3] = wasm_f32x4_sub(z13, z2); d[1] = wasm_f32x4_add(z11, z4); d[7] = wasm_f32x4_sub(z11, z4); }
static inline void tr4(v128_t *a, v128_t *b, v128_t *c, v128_t *d) { v128_t x = wasm_i32x4_shuffle(*a, *b, 0, 4, 1, 5), y = wasm_i32x4_shuffle(*a, *b, 2, 6, 3, 7), z = wasm_i32x4_shuffle(*c, *d, 0, 4, 1, 5), w = wasm_i32x4_shuffle(*c, *d, 2, 6, 3, 7);
  *a = wasm_i64x2_shuffle(x, z, 0, 2); *b = wasm_i64x2_shuffle(x, z, 1, 3); *c = wasm_i64x2_shuffle(y, w, 0, 2); *d = wasm_i64x2_shuffle(y, w, 1, 3); }
/* un bloque: 8 renglones de 10 bits → coeficientes ya divididos entre su peso, en orden de barrido y repartidos: sal[k·B] es el coeficiente k */
static void bloque(const u16 *const *r, const float *N, float *sal, int B) {
  v128_t L[8], H[8]; const v128_t m = wasm_f32x4_const_splat(256.f), k = wasm_f32x4_const_splat(.5f);
  for (int i = 0; i < 8; i++) { v128_t x = wasm_v128_load(r[i]); L[i] = wasm_f32x4_sub(wasm_f32x4_mul(wasm_f32x4_convert_i32x4(wasm_u32x4_extend_low_u16x8(x)), k), m); H[i] = wasm_f32x4_sub(wasm_f32x4_mul(wasm_f32x4_convert_i32x4(wasm_u32x4_extend_high_u16x8(x)), k), m); }
  dct8(L); dct8(H);                          /* por columnas */
  tr4(&L[0], &L[1], &L[2], &L[3]); tr4(&L[4], &L[5], &L[6], &L[7]); tr4(&H[0], &H[1], &H[2], &H[3]); tr4(&H[4], &H[5], &H[6], &H[7]);
  /* traspuesta de 8 × 8 = [L0 L4; H0 H4]: renglón j de la traspuesta = columna j */
  v128_t P[8] = {L[0], L[1], L[2], L[3], H[0], H[1], H[2], H[3]}, Q[8] = {L[4], L[5], L[6], L[7], H[4], H[5], H[6], H[7]}; dct8(P); dct8(Q);
  float T[64] __attribute__((aligned(16))); for (int i = 0; i < 8; i++) { wasm_v128_store(T + 8 * i, P[i]); wasm_v128_store(T + 8 * i + 4, Q[i]); }      /* T[u][v]: u = frecuencia horizontal */
  for (int s = 0; s < 64; s++) { int q = SCAN[s]; sal[s * B] = T[(q & 7) * 8 + (q >> 3)] * N[q]; } }

/* ── cuantizar y contar / escribir los coeficientes de una componente de la rebanada ── */
typedef struct { u8 *p; u64 a; int n; } Esc;
static inline void pon(Esc *e, u32 n, u32 v) { e->a = (e->a << n) | v; e->n += n; if (e->n >= 32) { e->n -= 32; u32 x = __builtin_bswap32((u32)(e->a >> e->n)); __builtin_memcpy(e->p, &x, 4); e->p += 4; } }
static inline u32 cierra(Esc *e, u8 *ini) { while (e->n > 0) { int k = e->n >= 8 ? 8 : e->n; *e->p++ = (u8)(((e->a >> (e->n - k)) << (8 - k)) & 255); e->n -= k; } return (u32)(e->p - ini); }
static float RED = .42f;                     /* a partir de qué fracción sube un coeficiente (menos de .5: los más chicos se van a cero y cuestan menos) */
EX(redondeo) void redondeo(float v) { RED = v; }
static i16 QZ[64 * 32] __attribute__((aligned(16))); static u32 MZ[64];
static void cuantiza(const float *A, int B, float inv) {
  const v128_t iv = wasm_f32x4_splat(inv), r = wasm_f32x4_splat(RED), h = wasm_f32x4_const_splat(.5f), sg = wasm_i32x4_const_splat((i32)0x80000000);
  for (int s = 0; s < 64; s++) { const float *a = A + s * B; i16 *q = QZ + s * B; u32 mz = 0; const v128_t rr = s ? r : h;
    if (B == 2) { for (int b = 0; b < 2; b++) { float x = a[b] * inv, y = (x < 0 ? -x : x) + (s ? RED : .5f); int v = (int)y; q[b] = (i16)(x < 0 ? -v : v); if (v) mz |= 1u << b; } MZ[s] = mz; continue; }
    for (int b = 0; b < B; b += 4) { v128_t x = wasm_f32x4_mul(wasm_v128_load(a + b), iv), s1 = wasm_v128_and(x, sg), v = wasm_i32x4_trunc_sat_f32x4(wasm_f32x4_add(wasm_f32x4_abs(x), rr)); mz |= (u32)wasm_i32x4_bitmask(wasm_i32x4_ne(v, wasm_i32x4_const_splat(0))) << b;
      v128_t ng = wasm_i32x4_shr(s1, 31); v = wasm_i32x4_sub(wasm_v128_xor(v, ng), ng); wasm_v128_store64_lane(q + b, wasm_i16x8_narrow_i32x4(v, v), 0); }
    MZ[s] = mz; } }
static inline u32 cuenta1(u32 cb, u32 v) { u32 n; cod(cb, v, &n); return n; }
static u32 cuenta(int B) { u32 t = 0; int pr = 0, sg = 0; const i16 *q = QZ; int d0 = q[0]; t += cuenta1(CB_DC0, (u32)((d0 * 2) ^ (d0 >> 31))); u32 cb = 5;
  for (int b = 1; b < B; b++) { int d = q[b] - q[b - 1], ns = d >> 31; d = (d ^ sg) - sg; u32 c = (u32)((d * 2) ^ (d >> 31)); t += cuenta1(CB_DC[cb], c); cb = c < 6 ? c : 6; sg = ns; }
  int run = 0; pr = 4; int pl = 2;
  for (int s = 1; s < 64; s++) { u32 m = MZ[s]; int u = 0; const i16 *z = QZ + s * B; while (m) { int b = __builtin_ctz(m); m &= m - 1; run += b - u; u = b + 1; int v = z[b]; u32 a = (u32)(v < 0 ? -v : v); t += (u32)run < NT ? LR[pr][run] : cuenta1(CB_RUN[pr], run); t += a <= NT ? LL[pl][a - 1] : cuenta1(CB_LEV[pl], a - 1) + 1; pr = run < 15 ? run : 15; pl = a < 9 ? (int)a : 9; run = 0; } run += B - u; }
  return t; }
static u32 escribe(int B, u8 *sal) { Esc e = {sal, 0, 0}; const i16 *q = QZ; u32 n, c; int d0 = q[0], sg = 0; c = cod(CB_DC0, (u32)((d0 * 2) ^ (d0 >> 31)), &n); pon(&e, n, c); u32 cb = 5;
  for (int b = 1; b < B; b++) { int d = q[b] - q[b - 1], ns = d >> 31; d = (d ^ sg) - sg; u32 v = (u32)((d * 2) ^ (d >> 31)); c = cod(CB_DC[cb], v, &n); pon(&e, n, c); cb = v < 6 ? v : 6; sg = ns; }
  int run = 0, pr = 4, pl = 2;
  for (int s = 1; s < 64; s++) { u32 m = MZ[s]; int u = 0; const i16 *z = QZ + s * B; while (m) { int b = __builtin_ctz(m); m &= m - 1; run += b - u; u = b + 1; int v = z[b]; u32 a = (u32)(v < 0 ? -v : v);
        if (run < NT) pon(&e, TR[pr][run].n, TR[pr][run].c); else { c = cod(CB_RUN[pr], run, &n); pon(&e, n, c); }
        if (a <= NT) pon(&e, TL[pl][a - 1].n, TL[pl][a - 1].c | (u32)(v < 0)); else { c = cod(CB_LEV[pl], a - 1, &n); pon(&e, n, c); pon(&e, 1, (u32)(v < 0)); }
        pr = run < 15 ? run : 15; pl = a < 9 ? (int)a : 9; run = 0; } run += B - u; }
  return cierra(&e, sal); }
static float AY[64 * 32] __attribute__((aligned(16))), AU[64 * 16] __attribute__((aligned(16))), AV[64 * 16] __attribute__((aligned(16)));

/* bloques de una rebanada; lo que se sale del cuadro repite el último pixel */
static void lee(const u16 *P, int st, int w, int h, int x0, int y0, int nb, int bw, const float *N, float *A, int B, int luma) {
  int b = 0; for (int m = 0; m < nb; m++) for (int k = 0; k < (luma ? 4 : 2); k++, b++) { int x = x0 + m * bw + (luma ? (k & 1) * 8 : 0), y = y0 + (luma ? k >> 1 : k) * 8; const u16 *r[8]; u16 tmp[64];
    if (x + 8 <= w && y + 8 <= h) for (int i = 0; i < 8; i++) r[i] = P + (y + i) * st + x;
    else { for (int i = 0; i < 8; i++) { int yy = y + i < h ? y + i : h - 1; for (int j = 0; j < 8; j++) { int xx = x + j < w ? x + j : w - 1; tmp[8 * i + j] = P[yy * st + xx]; } r[i] = tmp + 8 * i; } }
    bloque(r, N, A + b, B); } }
/* una banda: Y (w × h, paso st) y croma (w/2 × h: Cb en la mitad izquierda del renglón, Cr en la derecha, mismo paso). q0: el cuantizador base; tope: bits por macrobloque arriba
   de los cuales la rebanada usa q0 + 1. inf (4 números por rebanada): macrobloques, bits con q0, bytes, cuantizador. → bytes escritos en sal (las rebanadas, una tras otra) */
EX(banda) u32 banda(const u16 *Y, const u16 *C, int st, int w, int h, int q0, float tope, u8 *sal, u32 *inf) {
  int mbw = (w + 15) >> 4, mbh = (h + 15) >> 4, cw = w >> 1, k = 0; u8 *p = sal; const u16 *U = C, *V = C + (st >> 1);
  for (int my = 0; my < mbh; my++) for (int mx = 0; mx < mbw;) { int n = 8; while (mx + n > mbw) n >>= 1; int BY = 4 * n, BC = 2 * n; lee(Y, st, w, h, mx * 16, my * 16, n, 16, NY, AY, BY, 1); lee(U, st, cw, h, mx * 8, my * 16, n, 8, NC, AU, BC, 0); lee(V, st, cw, h, mx * 8, my * 16, n, 8, NC, AV, BC, 0);
      #define ESC_Q(q) (1.f / (float)((q) <= 128 ? (q) : 128 + 4 * ((q) - 128)))
      float iv = ESC_Q(q0); u32 bt = 0; cuantiza(AY, BY, iv); bt += cuenta(BY); cuantiza(AU, BC, iv); bt += cuenta(BC); cuantiza(AV, BC, iv); bt += cuenta(BC); int q = q0; if (bt > tope * n && q0 < 224) q = q0 + 1;
      iv = ESC_Q(q); u8 *s = p; s[0] = 6 << 3; s[1] = (u8)q; u8 *d = s + 6; cuantiza(AY, BY, iv); u32 a = escribe(BY, d); cuantiza(AU, BC, iv); u32 b = escribe(BC, d + a); cuantiza(AV, BC, iv); u32 c = escribe(BC, d + a + b);
      s[2] = (u8)(a >> 8); s[3] = (u8)a; s[4] = (u8)(b >> 8); s[5] = (u8)b; p = d + a + b + c; inf[k * 4] = n; inf[k * 4 + 1] = bt; inf[k * 4 + 2] = (u32)(p - s); inf[k * 4 + 3] = q; k++; mx += n; }
  return (u32)(p - sal); }
