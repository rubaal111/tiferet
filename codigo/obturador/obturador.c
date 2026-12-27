// El obturador, etapa por etapa, igual que en la gráfica (obturador.js, dentro de index.html): cada etapa lee imágenes y escribe una.
// gcc -O3 -march=native -ffast-math -fopenmp -shared -fPIC obturador.c -o libobturador.so -lm
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
typedef float f;
static inline f mn(f a, f b) { return a < b ? a : b; } static inline f mx(f a, f b) { return a > b ? a : b; } static inline int ci(int v, int a, int b) { return v < a ? a : v > b ? b : v; } static inline f cf(f v, f a, f b) { return v < a ? a : v > b ? b : v; }
static inline f hy(f a, f b) { return sqrtf(a * a + b * b); }
static inline f suave(f a, f b, f x) { x = cf((x - a) / (b - a), 0, 1); return x * x * (3 - 2 * x); }
static inline void bil4(const f *I, int w, int h, f x, f y, f *o) { x = cf(x, 0, w - 1.001f); y = cf(y, 0, h - 1.001f); int i = (int)x, j = (int)y; f u = x - i, v = y - j, a = (1 - u) * (1 - v), b = u * (1 - v), c = (1 - u) * v, d = u * v; const f *p = I + (j * w + i) * 4, *q = p + w * 4; for (int k = 0; k < 4; k++) o[k] = p[k] * a + p[k + 4] * b + q[k] * c + q[k + 4] * d; }
static inline void bil3(const f *I, int w, int h, f x, f y, f *o) { x = cf(x, 0, w - 1.001f); y = cf(y, 0, h - 1.001f); int i = (int)x, j = (int)y; f u = x - i, v = y - j, a = (1 - u) * (1 - v), b = u * (1 - v), c = (1 - u) * v, d = u * v; const f *p = I + (j * w + i) * 3, *q = p + w * 3; for (int k = 0; k < 3; k++) o[k] = p[k] * a + p[k + 3] * b + q[k] * c + q[k + 3] * d; }
static inline f ab4(const f *a, const f *b) { return fabsf(a[0] - b[0]) + fabsf(a[1] - b[1]) + fabsf(a[2] - b[2]) + fabsf(a[3] - b[3]); }
#define TOPE .30f
#define FUERA .16f
// las ventanas: puntos salteados. V9 (3×3), V13 (rombo), V21
static const int VX[24] = {0, 1, -1, 0, 0, 2, -2, 2, -2, 3, -3, 0, 0, 1, -1, 3, -3, 1, -1, 3, -3, 4, -4, 0}, VY[24] = {0, 0, 0, 1, -1, 1, -1, -2, 2, 0, 0, 3, -3, 3, -3, 1, -1, -3, 3, -1, 1, 0, 0, 4};
static inline void pesos(const f *B, int w, int h, int x, int y, int n, f sc, f *pe) { const f *b = B + 4 * (y * w + x); for (int k = 0; k < n; k++) { const f *p = B + 4 * (ci(y + VY[k], 0, h - 1) * w + ci(x + VX[k], 0, w - 1)); pe[k] = expf(-ab4(p, b) / sc - (VX[k] * VX[k] + VY[k] * VY[k]) / 22.f); } }
static inline f mal(const f *B, const f *Q, int w, int h, int x, int y, f vx, f vy, int n, const f *pe) { f s = 0, t = 0, q[4]; for (int k = 0; k < n; k++) { int xx = ci(x + VX[k], 0, w - 1), yy = ci(y + VY[k], 0, h - 1); f ux = xx + vx, uy = yy + vy; t += pe[k]; if (ux < -.5f || uy < -.5f || ux > w - .5f || uy > h - .5f) { s += pe[k] * FUERA; continue; } bil4(Q, w, h, ux, uy, q); s += pe[k] * mn(ab4(q, B + 4 * (yy * w + xx)), TOPE); } return s / t; }
static inline int corrige(const f *B, const f *Q, int w, int h, int x, int y, f *vx, f *vy, int n, const f *pe) { f a = 2e-4f, b = 0, c = 2e-4f, p = 0, q = 0, o[4]; for (int k = 0; k < n; k++) { int xx = ci(x + VX[k], 1, w - 2), yy = ci(y + VY[k], 1, h - 2); const f *P = B + (yy * w + xx) * 4; bil4(Q, w, h, xx + *vx, yy + *vy, o); f gx = (P[4] - P[-4]) * .5f, gy = (P[4 * w] - P[-4 * w]) * .5f, d = o[0] - P[0], g = pe[k] / (1 + d * d * 400); a += g * gx * gx; b += g * gx * gy; c += g * gy * gy; p += g * gx * d; q += g * gy * d; }
  f D = a * c - b * b; f ex = -(c * p - b * q) / D, ey = -(a * q - b * p) / D, m = hy(ex, ey); if (!(m < 1e6f)) return 0; if (m > 1.f) { ex /= m; ey /= m; } *vx += ex; *vy += ey; return 1; }
// 1. lo más grueso: probar todos los movimientos posibles, cada lado por su cuenta. G: el movimiento común (2 y 2)
void grueso(const f *A, const f *B, const f *C, int w, int h, int DX, int DY, f *M, f *G) {
  int nd = (2 * DX + 1) * (2 * DY + 1), n = w * h; const f *Q[2] = {C, A}; f *S = calloc(nd * 2, 4);
  // el movimiento común: el que mejor le queda a todo el cuadro
#pragma omp parallel for
  for (int d = 0; d < nd; d++) { int vx = d % (2 * DX + 1) - DX, vy = d / (2 * DX + 1) - DY; for (int l = 0; l < 2; l++) { f s = 0; for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { int X = x + vx, Y = y + vy; s += X < 0 || Y < 0 || X >= w || Y >= h ? FUERA : mn(ab4(B + 4 * (y * w + x), Q[l] + 4 * (Y * w + X)), TOPE); } S[2 * d + l] = s / n; } }
  for (int l = 0; l < 2; l++) { f m = 1e9f; for (int d = 0; d < nd; d++) { f vx = d % (2 * DX + 1) - DX, vy = d / (2 * DX + 1) - DY, s = S[2 * d + l] + .0002f * hy(vx, vy); if (s < m) { m = s; G[2 * l] = vx; G[2 * l + 1] = vy; } } }
#pragma omp parallel for schedule(dynamic, 2)
  for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { f pe[24]; pesos(B, w, h, x, y, 21, .35f, pe); for (int l = 0; l < 2; l++) { f m = 1e9f; for (int d = 0; d < nd; d++) { f vx = d % (2 * DX + 1) - DX, vy = d / (2 * DX + 1) - DY, s = mal(B, Q[l], w, h, x, y, vx, vy, 21, pe) + .0012f * mn(hy(vx - G[2 * l], vy - G[2 * l + 1]), 20); if (s < m) { m = s; M[4 * (y * w + x) + 2 * l] = vx; M[4 * (y * w + x) + 2 * l + 1] = vy; } } } }
  free(S); }
// 2. afinar en un nivel: cada punto prueba lo de sus vecinos (cada vez a otra distancia), lo contrario de cada lado, lo común y una corrección
// S: cuánto cambia la velocidad en cada zona (movimiento a C más movimiento a A; una mano que tiembla acelera a todo el cuadro por igual). Con él se sabe a dónde fue lo que se salió del cuadro
void afina(const f *A, const f *B, const f *C, f *M, f *K, int w, int h, int nv, int vueltas, const int *saltos, f sc, f lisa, f lac, const f *G, const f *S) {
  int n = w * h; f *O = malloc(n * 16);
  for (int v = 0; v < vueltas; v++) { memcpy(O, M, n * 16); int s = saltos[v], di = v & 1;
#pragma omp parallel for schedule(dynamic, 8)
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { int i = y * w + x; const f *b = B + 4 * i; f pe[24], N[8][4], pn[8], sn = 0; pesos(B, w, h, x, y, nv, sc, pe);
        static const int X4[8] = {1, -1, 0, 0, 1, -1, 1, -1}, Y4[8] = {0, 0, 1, -1, 1, 1, -1, -1};
        for (int d = 0; d < 8; d++) { int k = ci(y + Y4[d] * s, 0, h - 1) * w + ci(x + X4[d] * s, 0, w - 1); memcpy(N[d], O + 4 * k, 16); pn[d] = expf(-ab4(B + 4 * k, b) / (1.5f * sc)) + .01f; sn += pn[d]; }
        f me = 1e9f, r[4], k1 = 0, k0 = 0; const f *a0 = S + 2 * i; int nc = 1 + 4 + 2 + 1 + (G != 0);
        for (int c = 0; c < nc; c++) { f q[4]; if (c == 0) memcpy(q, O + 4 * i, 16); else if (c < 5) memcpy(q, N[di ? c + 3 : c - 1], 16); else if (c == 5) { memcpy(q, r, 16); q[2] = a0[0] - r[0]; q[3] = a0[1] - r[1]; } else if (c == 6) { memcpy(q, r, 16); q[0] = a0[0] - r[2]; q[1] = a0[1] - r[3]; } else if (c == 7 && G) memcpy(q, G, 16); else { memcpy(q, r, 16); if (!corrige(B, C, w, h, x, y, q, q + 1, nv, pe) | !corrige(B, A, w, h, x, y, q + 2, q + 3, nv, pe)) continue; }
          if (c && c < 8 - (G == 0) && fabsf(q[0] - r[0]) + fabsf(q[1] - r[1]) + fabsf(q[2] - r[2]) + fabsf(q[3] - r[3]) < .15f) continue; f q1 = mal(B, C, w, h, x, y, q[0], q[1], nv, pe), q0 = mal(B, A, w, h, x, y, q[2], q[3], nv, pe), L = 0; for (int e = 0; e < 8; e++) L += pn[e] * mn(fabsf(q[0] - N[e][0]) + fabsf(q[1] - N[e][1]) + fabsf(q[2] - N[e][2]) + fabsf(q[3] - N[e][3]), 6);
          f g = mn(q1, q0) + .2f * mn(mx(q1, q0), .15f) + lisa * L / sn + lac * mn(hy(q[0] + q[2] - a0[0], q[1] + q[3] - a0[1]), 8); if (g < me - 1e-6f) { me = g; memcpy(r, q, 16); k1 = q1; k0 = q0; } }
        memcpy(M + 4 * i, r, 16); K[2 * i] = k1; K[2 * i + 1] = k0; } }
  free(O); }
// el cambio de velocidad por zonas: de donde se ve bien hacia los dos lados, y lo demás se rellena con lo de alrededor
void cambio(const f *M, const f *K, int w, int h, f *S) {
  int L = 0, W[14], H[14]; f *P[14]; W[0] = w; H[0] = h; P[0] = malloc(w * h * 12); for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { int i = y * w + x; const f *m = M + 4 * i; f k = 1; for (int l = 0; l < 2; l++) { f X = x + m[2 * l], Y = y + m[2 * l + 1]; if (X < 1 || Y < 1 || X > w - 2 || Y > h - 2) k = 0; k *= 1 - suave(.03f, .09f, K[2 * i + l]); } k += 1e-6f; P[0][3 * i] = (m[0] + m[2]) * k; P[0][3 * i + 1] = (m[1] + m[3]) * k; P[0][3 * i + 2] = k; }
  while (W[L] > 2 || H[L] > 2) { int a = W[L], b = H[L], c = (a + 1) / 2, d = (b + 1) / 2; P[L + 1] = calloc(c * d, 12); for (int y = 0; y < b; y++) for (int x = 0; x < a; x++) { f *o = P[L + 1] + 3 * ((y / 2) * c + x / 2); const f *p = P[L] + 3 * (y * a + x); for (int k = 0; k < 3; k++) o[k] += p[k] * .25f; } L++; W[L] = c; H[L] = d; }
  f *R = malloc(W[L] * H[L] * 8); for (int i = 0; i < W[L] * H[L]; i++) for (int k = 0; k < 2; k++) R[2 * i + k] = P[L][3 * i + k] / P[L][3 * i + 2];
  for (int l = L - 1; l >= 0; l--) { f *T = malloc(W[l] * H[l] * 8); int a = W[l + 1], b = H[l + 1]; for (int y = 0; y < H[l]; y++) for (int x = 0; x < W[l]; x++) { f px = cf((x + .5f) * .5f - .5f, 0, a - 1.001f), py = cf((y + .5f) * .5f - .5f, 0, b - 1.001f); if (a < 2) px = 0; if (b < 2) py = 0; int X = (int)px, Y = (int)py; f u = px - X, v = py - Y; const f *p = P[l] + 3 * (y * W[l] + x); f t = l > 2 ? mn(p[2] * 1.5f, 1) * .6f : 0, *o = T + 2 * (y * W[l] + x); for (int k = 0; k < 2; k++) { const f *q = R + 2 * (Y * a + X) + k; int dx = a > 1 ? 2 : 0, dy = b > 1 ? 2 * a : 0; f g = (q[0] * (1 - u) + q[dx] * u) * (1 - v) + (q[dy] * (1 - u) + q[dy + dx] * u) * v; o[k] = t > 0 ? p[k] / p[2] * t + g * (1 - t) : g; } } free(R); R = T; free(P[l + 1]); }
  memcpy(S, R, w * h * 8); free(R); free(P[0]); }
// cuánto se le puede creer al movimiento de cada punto: si hay detalle hacia los dos lados y la imagen se explica bien
void fe(const f *B, const f *K, int w, int h, f *C) {
#pragma omp parallel for
  for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { int i = y * w + x; f pe[24], a = 0, b = 0, c = 0, t = 0; pesos(B, w, h, x, y, 13, .16f, pe); for (int k = 0; k < 13; k++) { int xx = ci(x + VX[k], 1, w - 2), yy = ci(y + VY[k], 1, h - 2); const f *p = B + 4 * (yy * w + xx); f gx = (p[4] - p[-4]) * .5f, gy = (p[4 * w] - p[-4 * w]) * .5f; a += pe[k] * gx * gx; b += pe[k] * gx * gy; c += pe[k] * gy * gy; t += pe[k]; }
      f tr = (a + c) / t, de = (a * c - b * b) / (t * t), l2 = tr * .5f - sqrtf(mx(tr * tr * .25f - de, 0)); C[i] = suave(.006f, .03f, sqrtf(mx(l2, 0))) * (1 - suave(.05f, .12f, mn(K[2 * i], K[2 * i + 1]))); } }
// de un nivel al siguiente: cada punto toma, de los cuatro gruesos que lo rodean, el del que más se le parece
void sube(const f *B, const f *m, int w, int h, const f *B2, f *M, int W, int H) {
#pragma omp parallel for
  for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { f px = (x + .5f) * w / W - .5f, py = (y + .5f) * h / H - .5f, be = 1e9f; int X = (int)floorf(px), Y = (int)floorf(py), bj = 0; const f *b = B2 + 4 * (y * W + x); for (int q = 0; q < 4; q++) { int xx = ci(X + (q & 1), 0, w - 1), yy = ci(Y + (q >> 1), 0, h - 1), j = yy * w + xx; f d = ab4(B + 4 * j, b) + .03f * (fabsf(px - xx) + fabsf(py - yy)); if (d < be) { be = d; bj = j; } } f sx = (f)W / w, sy = (f)H / h; f *o = M + 4 * (y * W + x); const f *p = m + 4 * bj; o[0] = p[0] * sx; o[1] = p[1] * sy; o[2] = p[2] * sx; o[3] = p[3] * sy; } }
// 3. quién va adelante. Al llevar cada punto de B a C (y a A) unos caen encima de otros: el que se ve allá es el que mejor le atina al color; el otro quedó tapado, va atrás. Eso se junta entre los que se mueven igual. → Z: -1 atrás … 1 adelante; V: tapado en C y tapado en A
void orden(const f *M, const f *K, int w, int h, f *Z, f *V) {
  int n = w * h; f *W[2], *E[2]; for (int l = 0; l < 2; l++) { W[l] = malloc(n * 12); E[l] = calloc(n, 4); for (int i = 0; i < n; i++) W[l][3 * i + 2] = 1e9f; for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { int i = y * w + x, X = (int)lrintf(x + M[4 * i + 2 * l]), Y = (int)lrintf(y + M[4 * i + 2 * l + 1]); if (X < 0 || Y < 0 || X >= w || Y >= h) continue; f *o = W[l] + 3 * (Y * w + X), k = K[2 * i + l]; if (k < o[2]) { o[0] = M[4 * i + 2 * l]; o[1] = M[4 * i + 2 * l + 1]; o[2] = k; } } }
  f *r = calloc(n, 8), *t = malloc(n * 8); memset(V, 0, n * 8);
  for (int l = 0; l < 2; l++) { for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { int i = y * w + x, X = (int)lrintf(x + M[4 * i + 2 * l]), Y = (int)lrintf(y + M[4 * i + 2 * l + 1]); if (X < 0 || Y < 0 || X >= w || Y >= h) continue; const f *o = W[l] + 3 * (Y * w + X); f d = hy(o[0] - M[4 * i + 2 * l], o[1] - M[4 * i + 2 * l + 1]), b = suave(.02f, .08f, K[2 * i + l] - o[2]) * suave(1.f, 2.f, d); V[2 * i + l] = b; r[2 * i] -= b; r[2 * i + 1] += b; f *e = E[l] + Y * w + X; if (b > *e) *e = b; }
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { int i = y * w + x, X = (int)lrintf(x + M[4 * i + 2 * l]), Y = (int)lrintf(y + M[4 * i + 2 * l + 1]); if (X < 0 || Y < 0 || X >= w || Y >= h) continue; if (V[2 * i + l] < .1f && K[2 * i + l] < W[l][3 * (Y * w + X) + 2] + .01f) { f e = E[l][Y * w + X]; r[2 * i] += e; r[2 * i + 1] += e; } } }
  // juntar entre los que se mueven igual, cada vez más lejos
  for (int s = 1; s <= 32; s *= 2) {
#pragma omp parallel for
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { int i = y * w + x; const f *m = M + 4 * i; f a = 0, b = 0, q = 0, si = .6f + .06f * (hy(m[0], m[1]) + hy(m[2], m[3])) * .5f; for (int v = -1; v <= 1; v++) for (int u = -1; u <= 1; u++) { int X = x + u * s, Y = y + v * s; if (X < 0 || Y < 0 || X >= w || Y >= h) continue; int j = Y * w + X; const f *p = M + 4 * j; f d = (hy(p[0] - m[0], p[1] - m[1]) + hy(p[2] - m[2], p[3] - m[3])) * .5f, e = expf(-d * d / (2 * si * si)) * (u || v ? .7f : 1); a += e * r[2 * j]; b += e * r[2 * j + 1]; q += e; } t[2 * i] = a / q; t[2 * i + 1] = b / q; }
    f *c = r; r = t; t = c; }
  for (int i = 0; i < n; i++) Z[i] = r[2 * i] / (r[2 * i + 1] + .004f);
  for (int l = 0; l < 2; l++) { free(W[l]); free(E[l]); } free(r); free(t); }
// ── dibujar ──
static inline void via(const f *m, f s, f *d) { f s2 = s * s; d[0] = (m[0] - m[2]) * .5f * s + (m[0] + m[2]) * .5f * s2; d[1] = (m[1] - m[3]) * .5f * s + (m[1] + m[3]) * .5f * s2; }      // el camino de un punto: pasa por donde estaba, está y va a estar
// 4. quién cae en cada lugar en cada momento: J momentos del obturador, y al final los cuadros de después y de antes. Gana el de adelante. Q: J+2 hojas de w×h: movimiento (4) y qué tan adelante (1; -9 = nadie). M en puntos de esta hoja
void reparte(const f *M, const f *Z, int w, int h, f s0, f D, int J, f *Q) {
  int n = w * h;
#pragma omp parallel for
  for (int j = 0; j < J + 2; j++) { f s = j < J ? s0 + (j + .5f) / J * D : j == J ? 1 : -1, *o = Q + (size_t)j * n * 5; for (int i = 0; i < n; i++) o[5 * i + 4] = -9;
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { int i = y * w + x; f d[2]; via(M + 4 * i, s, d); int X = (int)floorf(x + d[0]), Y = (int)floorf(y + d[1]); for (int q = 0; q < 4; q++) { int xx = X + (q & 1), yy = Y + (q >> 1); if (xx < 0 || yy < 0 || xx >= w || yy >= h) continue; f *p = o + 5 * (yy * w + xx); if (Z[i] > p[4]) { memcpy(p, M + 4 * i, 16); p[4] = Z[i]; } } } } }
// 5. el movimiento de lo que hay atrás, también debajo de lo de adelante: de chico a grande y de regreso
void fondo(const f *M, const f *Z, const f *E, int w, int h, f *F) {
  int L = 0, W[12], H[12]; f *P[12]; W[0] = w; H[0] = h; P[0] = malloc(w * h * 20); for (int i = 0; i < w * h; i++) { f z = Z[i], k = (z > .05f ? expf(-28 * (z - .05f)) : 1) * (.02f + .98f * E[i]) + 1e-4f; for (int c = 0; c < 4; c++) P[0][5 * i + c] = M[4 * i + c] * k; P[0][5 * i + 4] = k; }
  while (W[L] > 4 && H[L] > 4 && L < 10) { int a = W[L], b = H[L], c = (a + 1) / 2, d = (b + 1) / 2; P[L + 1] = calloc(c * d, 20); for (int y = 0; y < b; y++) for (int x = 0; x < a; x++) { f *o = P[L + 1] + 5 * ((y / 2) * c + x / 2); const f *p = P[L] + 5 * (y * a + x); for (int k = 0; k < 5; k++) o[k] += p[k] * .25f; } L++; W[L] = c; H[L] = d; }
  f *R = malloc(W[L] * H[L] * 16); for (int i = 0; i < W[L] * H[L]; i++) for (int k = 0; k < 4; k++) R[4 * i + k] = P[L][5 * i + k] / (P[L][5 * i + 4] + 1e-9f);
  for (int l = L - 1; l >= 0; l--) { f *S = malloc(W[l] * H[l] * 16); for (int y = 0; y < H[l]; y++) for (int x = 0; x < W[l]; x++) { f g[4]; bil4(R, W[l + 1], H[l + 1], (x + .5f) * .5f - .5f, (y + .5f) * .5f - .5f, g); const f *p = P[l] + 5 * (y * W[l] + x); f t = mn(p[4], 1), *o = S + 4 * (y * W[l] + x); for (int k = 0; k < 4; k++) o[k] = p[4] > 1e-6f ? p[k] / p[4] * t + g[k] * (1 - t) : g[k]; } free(R); R = S; free(P[l + 1]); }
  memcpy(F, R, w * h * 16); free(R); free(P[0]); }
// 6. abrir el obturador: cada punto de la pantalla junta, momento a momento, lo que habría pasado por ahí. M: movimiento a tamaño completo; Q, Mf: a tamaño w1×h1 (k = cuántos puntos completos mide uno de esos)
typedef struct { const f *A, *B, *C, *M, *Q, *F, *Z; int W, H, w, h, J; f k, D; } cosas;
static inline f prueba(const cosas *t, f x, f y, const f *m0, f s, f *q) { // ¿hay en B un punto que, moviéndose como se mueve él, caiga aquí en ese momento? → 0…1 y cuál
  f d[2]; via(m0, s, d); q[0] = x - d[0]; q[1] = y - d[1]; int X = (int)lrintf(q[0]), Y = (int)lrintf(q[1]); if (X < 0 || Y < 0 || X >= t->W || Y >= t->H) return 0; const f *m = t->M + 4 * (Y * t->W + X); via(m, s, d); f a = x - d[0], b = y - d[1]; if (hy(a - q[0], b - q[1]) > 6) return 0; q[0] = a; q[1] = b; X = (int)lrintf(a); Y = (int)lrintf(b); if (X < 0 || Y < 0 || X >= t->W || Y >= t->H) return 0; m = t->M + 4 * (Y * t->W + X); via(m, s, d); return 1 - suave(.6f, 1.6f, hy(a + d[0] - x, b + d[1] - y)); }
static inline const f *hoja(const cosas *t, int j, f x, f y) { int X = ci((int)floorf(x / t->k), 0, t->w - 1), Y = ci((int)floorf(y / t->k), 0, t->h - 1); return t->Q + ((size_t)j * t->h * t->w + Y * t->w + X) * 5; }
void recoge(const f *A, const f *B, const f *C, const f *M, const f *Z, int W, int H, const f *Q, const f *F, int w, int h, int J, f s0, f D, f ce, f an, f su, f paso, int tope, f *o, f *ho) { // s0 y D: el pedazo de tiempo; ce, an, su: centro, ancho y suavidad del obturador. o: la suma con su peso (4)
  cosas t = {A, B, C, M, Q, F, Z, W, H, w, h, J, (f)W / w, D}; f k = t.k;
#pragma omp parallel for schedule(dynamic, 8)
  for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { int i = y * W + x; const f *own = M + 4 * i; f mb[4]; bil4(F, w, h, (x + .5f) / k - .5f, (y + .5f) / k - .5f, mb); for (int c = 0; c < 4; c++) mb[c] *= k;
      // cuánto se barre aquí: lo más que se mueva algo de lo que pasa
      f L = 0, G = 0, d[2], e[2]; for (int j = 0; j < J; j++) { const f *p = hoja(&t, j, x, y); if (p[4] < -8) continue; f m[4]; for (int c = 0; c < 4; c++) m[c] = p[c] * k; via(m, s0 + D, d); via(m, s0, e); L = mx(L, hy(d[0] - e[0], d[1] - e[1])); G = mx(G, mx(hy(d[0], d[1]), hy(e[0], e[1]))); } via(own, s0 + D, d); via(own, s0, e); L = mx(L, hy(d[0] - e[0], d[1] - e[1])); G = mx(L, 2 * mx(G, mx(hy(d[0], d[1]), hy(e[0], e[1])))); /* G: también cuánto se corre, no solo cuánto se barre: el pedacito de tiempo de un cuadro de junto casi no barre, pero sí va corrido */ ho[i] = 0; int N = G < .35f ? 16 : ci((int)ceilf(L / paso), 4, tope); f ds = D / N, wt = 0, at[3] = {0, 0, 0}, hu = 0;
#define FORMA(s) cf((.5f + .5f * su - fabsf(s - ce) / an) / mx(su, 1e-3f), 0, 1)
      if (G < .35f) { for (int n = 0; n < N; n++) wt += FORMA(s0 + (n + .5f) * ds); for (int c = 0; c < 3; c++) o[4 * i + c] = B[3 * i + c] * wt * ds; o[4 * i + 3] = wt * ds; continue; }
      for (int n = 0; n < N; n++) { f s = s0 + (n + .5f) * ds, q[2], c[3], r = 1, fw = FORMA(s), ac[3] = {0, 0, 0}; if (fw <= 0) continue; wt += fw; int j = ci((int)((n + .5f) / N * J), 0, J - 1); const f *p = hoja(&t, j, x, y); f m[4];
        if (p[4] > -8) { for (int z = 0; z < 4; z++) m[z] = p[z] * k; f a = prueba(&t, x, y, m, s, q); if (a > 0) { bil3(B, W, H, q[0], q[1], c); for (int z = 0; z < 3; z++) ac[z] += c[z] * a; r -= a; } }
        if (r > .02f) { f a = prueba(&t, x, y, own, s, q) * r; if (a > 0) { bil3(B, W, H, q[0], q[1], c); for (int z = 0; z < 3; z++) ac[z] += c[z] * a; r -= a; } }
        if (r > .02f) { // lo de atrás: se le cree al cuadro mientras no haya ahí algo adelante, aunque en lo liso el movimiento de cada punto no sea exacto
          f a = prueba(&t, x, y, mb, s, q); if (a < 1) { via(mb, s, d); f qx = x - d[0], qy = y - d[1]; int X = (int)lrintf(qx), Y = (int)lrintf(qy); if (X >= 0 && Y >= 0 && X < W && Y < H) { f a2 = 1 - suave(.1f, .35f, Z[Y * W + X]); if (a2 > a) { a = a2; q[0] = qx; q[1] = qy; } } } a *= r; if (a > 0) { bil3(B, W, H, q[0], q[1], c); for (int z = 0; z < 3; z++) ac[z] += c[z] * a; r -= a; } }
        if (r > .02f) { // destapado: ¿en cuál vecino se ve lo de atrás?
          f g[2][3], v[2]; for (int l = 0; l < 2; l++) { via(mb, l ? -1 : 1, d); via(mb, s, e); f X = x + d[0] - e[0], Y = y + d[1] - e[1]; int fu = X < 0 || Y < 0 || X > W - 1 || Y > H - 1; bil3(l ? A : C, W, H, X, Y, g[l]); v[l] = fu ? .001f : 1; if (!fu) { p = hoja(&t, J + l, X, Y); if (p[4] > -8) { f dd = hy(p[0] * k - mb[0], p[1] * k - mb[1]) + hy(p[2] * k - mb[2], p[3] * k - mb[3]); v[l] = mx(1 - suave(1.5f, 4.f, dd), .01f); } } }
          f a = v[0] * (.05f + suave(-.12f, .12f, s)), b = v[1] * (.05f + suave(-.12f, .12f, -s)); a /= a + b; for (int z = 0; z < 3; z++) ac[z] += r * (g[0][z] * a + g[1][z] * (1 - a)); hu += r; } for (int z = 0; z < 3; z++) at[z] += ac[z] * fw; }
      f mez = suave(.35f, 1.f, G); for (int z = 0; z < 3; z++) o[4 * i + z] = (at[z] * mez + B[3 * i + z] * wt * (1 - mez)) * ds; o[4 * i + 3] = wt * ds; ho[i] = hu / N; } }
// 7. peinar: después del barrido, del ruido de la cámara solo quedan rayitas a lo largo del movimiento (lo demás ya se promedió). Se quitan a lo ancho, con un umbral tan chico como lo que queda de ruido: lo que de veras es una línea, se queda
void peina(const f *Y, const f *M, int w, int h, f D, const f *s, f fuerza, f *o) {
#pragma omp parallel for schedule(dynamic, 16)
  for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { int i = y * w + x; const f *m = M + 4 * i; f vx = (m[0] - m[2]) * .5f * D, vy = (m[1] - m[3]) * .5f * D, L = hy(vx, vy), z = suave(2, 8, L); if (z <= 0) { memcpy(o + 3 * i, Y + 3 * i, 12); continue; } f px = -vy / L, py = vx / L, t[3], l; for (int c = 0; c < 3; c++) t[c] = log2f(mx(Y[3 * i + c], 0) + .004f); l = .26f * t[0] + .62f * t[1] + .12f * t[2];
      f q = cf((l + 8) / 12 * 15, 0, 14.999f); int k = (int)q; f sg = (s[k] + (s[k + 1] - s[k]) * (q - k)) * fuerza / sqrtf(mx(L / 2.5f, 1)), ii = 1 / (6 * sg * sg + 1e-10f), a[3] = {0, 0, 0}, W = 0;
      for (int n = -4; n <= 4; n++) { f g[3]; bil3(Y, w, h, x + px * n, y + py * n, g); f d0 = log2f(mx(g[0], 0) + .004f) - t[0], d1 = log2f(mx(g[1], 0) + .004f) - t[1], d2 = log2f(mx(g[2], 0) + .004f) - t[2], e = expf(-(d0 * d0 + d1 * d1 + d2 * d2) * ii - n * n * .12f); for (int c = 0; c < 3; c++) a[c] += e * g[c]; W += e; }
      for (int c = 0; c < 3; c++) o[3 * i + c] = Y[3 * i + c] + (a[c] / W - Y[3 * i + c]) * z; } }
// la orilla (los puntos mezclados) se va con lo de adelante: cada punto toma el movimiento del que va más adelante a menos de r puntos, si se mueve distinto. Lo de atrás ahí queda como hueco, y se toma del cuadro vecino
void orilla(const f *M, const f *Z, int w, int h, f r, f dif, f *N, f *Y) { int R = (int)ceilf(r);
#pragma omp parallel for schedule(dynamic, 16)
  for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { int i = y * w + x, b = i; const f *m = M + 4 * i; f z0 = Z[2 * i] + Z[2 * i + 1], bz = z0;
    for (int c = -R; c <= R; c++) for (int a = -R; a <= R; a++) { if (a * a + c * c > r * r + .01f) continue; int j = ci(y + c, 0, h - 1) * w + ci(x + a, 0, w - 1); f z = Z[2 * j] + Z[2 * j + 1]; if (z <= bz + .02f) continue; const f *q = M + 4 * j; if (fmaxf(hypotf(q[0] - m[0], q[1] - m[1]), hypotf(q[2] - m[2], q[3] - m[3])) < dif) continue; bz = z; b = j; }
    memcpy(N + 4 * i, M + 4 * b, 16); Y[2 * i] = Z[2 * b]; Y[2 * i + 1] = Z[2 * b + 1]; } }
