"""El obturador: una toma grabada a 1/500 o a 1/2000 se convierte en la que habría salido a 1/48.
   abre(A, B, C, ta, T): tres cuadros seguidos en luz lineal (alto, ancho, 3) → el de en medio con el obturador abierto T. ta: cuánto estuvo abierto de veras. Los dos, en cuadros: 180° son .5; 1/500 a 24 cuadros, .048
   junta(Q, x, ta, T): el cuadro del momento x (en cuadros de la toma; puede caer entre dos), armado con los que lo rodean. Q: {número: cuadro}. Así se pasa de 60 a 24"""
import os, ctypes, numpy as np, cv2
_l = ctypes.CDLL(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'libobturador.so')); _p = np.ctypeslib.ndpointer(np.float32, flags='C'); _q = np.ctypeslib.ndpointer(np.int32, flags='C'); f_, i_ = ctypes.c_float, ctypes.c_int
_l.grueso.argtypes = [_p] * 3 + [i_] * 4 + [_p, _p]; _l.afina.argtypes = [_p] * 5 + [i_] * 4 + [_q, f_, f_, f_, ctypes.c_void_p, _p]; _l.cambio.argtypes = [_p, _p, i_, i_, _p]; _l.sube.argtypes = [_p, _p, i_, i_, _p, _p, i_, i_]; _l.orilla.argtypes = [_p, _p, i_, i_, f_, f_, _p, _p]
c = lambda a: np.ascontiguousarray(a, np.float32); c_ = lambda a: np.ascontiguousarray(a, np.int32)
def tono(*I): return [c(np.clip((np.log2(np.maximum(L, 0) + .004) + 8) / 9.5, -.05, 1.2)) for L in I]
def cuatro(t):
    """de un cuadro en tono: la luz y tres de color (la luz pesa como dos)"""
    y = t @ np.array([.26, .62, .12], np.float32); return c(np.dstack([y * 2, (t - y[..., None]) * .7]))
def orilla(F1, F0, Z, r=1.5):
    h, w = Z.shape; M, Y = c(np.dstack([F1, F0])), c(np.dstack([Z, Z])); N, y = np.empty_like(M), np.empty_like(Y); _l.orilla(M, Y, w, h, r, 1., N, y); return N, c(y[..., 0])
PASOS = ([5,2,1,1],[4,2,1],[2,1])
def movimiento(a, b, d, fino=480, hasta=960, sc=.16, lisa=.004, lac=.004, det=None):
    """a, b, d: los tres cuadros en tono (como los ve el ojo). → M (h, w, 4: a C y a A, en puntos de este tamaño), K (qué tan mal queda cada lado), a «hasta» puntos de lado largo"""
    H, W = b.shape[:2]; k = min(1, hasta / max(H, W)); T = [(round(W * k), round(H * k))]
    while max(T[-1]) > 80: T.append(((T[-1][0] + 1) // 2, (T[-1][1] + 1) // 2))
    P = []; pre = [a, b, d]
    for z in T: pre = [t if z == (W, H) else cv2.resize(t, z, interpolation=cv2.INTER_AREA) for t in pre]; P.append([cuatro(t) for t in pre])
    w, h = T[-1]; A, B, C = P[-1]; M = np.zeros((h, w, 4), np.float32); G = np.zeros(4, np.float32); _l.grueso(A, B, C, w, h, int(np.ceil(w * .27)), int(np.ceil(h * .2)), M, G); g0 = w
    for n in range(len(T) - 1, -1, -1):
        w, h = T[n]; A, B, C = P[n]
        if n < len(T) - 1: N = np.zeros((h, w, 4), np.float32); _l.sube(P[n + 1][1], M, T[n + 1][0], T[n + 1][1], B, N, w, h); M = N
        K = np.zeros((h, w, 2), np.float32); g = c(G * w / g0); fin = max(w, h) > fino; s = np.array(PASOS[0] if n == len(T) - 1 else PASOS[2] if fin else PASOS[1], np.int32)
        S = np.tile(c(g[:2] + g[2:]), (h, w, 1)) if n == len(T) - 1 else c(cv2.resize(S, (w, h), interpolation=cv2.INTER_LINEAR) * np.array([w / S.shape[1], h / S.shape[0]], np.float32))
        for v in ([s] if fin or len(s) < 3 else [s[:2], s[2:]]): _l.afina(A, B, C, M, K, w, h, 13 if fin else 21, len(v), c_(v), sc, lisa, lac, g.ctypes.data_as(ctypes.c_void_p), S); S = np.zeros((h, w, 2), np.float32); _l.cambio(M, K, w, h, S)
        if det is not None: det.append((M.copy(), K.copy()))
    return M, K, P[0][1]
def lleno(M, K, B, b):
    """del tamaño del movimiento al de la imagen"""
    H, W = b.shape[:2]; h, w = M.shape[:2]
    if (H, W) == (h, w): return M, K
    N = np.zeros((H, W, 4), np.float32); _l.sube(B, M, w, h, cuatro(b), N, W, H); return N, cv2.resize(K, (W, H), interpolation=cv2.INTER_LINEAR)
_l.orden.argtypes = [_p, _p, i_, i_, _p, _p]
def orden(M, K): h, w = M.shape[:2]; Z = np.zeros((h, w), np.float32); V = np.zeros((h, w, 2), np.float32); _l.orden(M, c(K), w, h, Z, V); return Z, V
_l.reparte.argtypes = [_p, _p, i_, i_, f_, f_, i_, _p]; _l.fondo.argtypes = [_p, _p, _p, i_, i_, _p]; _l.fe.argtypes = [_p, _p, i_, i_, _p]; _l.recoge.argtypes = [_p] * 5 + [i_, i_, _p, _p, i_, i_, i_] + [f_] * 6 + [i_, _p, _p]
def fe(B, K): h, w = B.shape[:2]; o = np.empty((h, w), np.float32); _l.fe(c(B), c(K), w, h, o); return o
def dibuja(A, B, C, M, Z, ta, T, E=None, r=1.5, J=8, baja=4, paso=1.3, tope=64, s=None, centro=0., desde=-9., fin=9., suave=0., suma=None, peinar=True):
    """M (movimiento) y Z (quién va adelante) a tamaño completo. centro, desde y fin: el momento que sale y el pedazo de tiempo que le toca a este cuadro. suma: lo que ya juntaron otros cuadros (H, W, 4)"""
    H, W = B.shape[:2]; N, Z1 = orilla(c(M[..., :2]), c(M[..., 2:]), c(Z), r); an = float(max(1e-6, T * T - ta * ta) ** .5); me = an * (.5 + suave / 2); s0 = max(centro - me, desde); D = max(1e-4, min(centro + me, fin) - s0); w, h = -(-W // baja), -(-H // baja)
    n = N[baja // 2::baja, baja // 2::baja][:h, :w]; z = Z1[baja // 2::baja, baja // 2::baja][:h, :w]
    if n.shape[:2] != (h, w): n = np.pad(n, ((0, h - n.shape[0]), (0, w - n.shape[1]), (0, 0)), 'edge'); z = np.pad(z, ((0, h - z.shape[0]), (0, w - z.shape[1])), 'edge')
    n, z = c(n / baja), c(z); Q = np.empty((J + 2, h, w, 5), np.float32); _l.reparte(n, z, w, h, s0, D, J, Q); F = np.empty_like(n); _l.fondo(n, z, c(cv2.resize(E, (w, h), interpolation=cv2.INTER_AREA)) if E is not None else np.ones((h, w), np.float32), w, h, F); o = np.empty((H, W, 4), np.float32); ho = np.empty((H, W), np.float32)
    _l.recoge(c(A), c(B), c(C), N, c(Z1), W, H, Q, F, w, h, J, s0, D, centro, an, suave, paso, tope, o, ho)
    if suma is not None: o += suma
    if not peinar: return o, ho
    y = c(o[..., :3] / np.maximum(o[..., 3:], 1e-6)); return (peina(y, N, ta, T, s) if s is not None else y), ho
TOPE = np.array([.06] * 5 + [.048, .038] + [.032] * 9)
def ruido(B):
    """cuánto ruido trae la toma, en stops, según qué tan claro es: lo que varían los pedacitos más lisos (8×8), ya sin su pendiente"""
    t = np.log2(np.maximum(B, 0) + .004); h, w = t.shape[:2]; h, w = h // 8 * 8, w // 8 * 8; b = t[:h, :w].reshape(h // 8, 8, w // 8, 8, 3).swapaxes(1, 2).reshape(-1, 64, 3); m = b.mean(1); r = b - m[:, None]; u = np.arange(8) - 3.5; X = np.tile(u, 8); Y = np.repeat(u, 8); n = (u * u).sum() * 8
    r = r - (np.einsum('bkc,k->bc', r, X) / n)[:, None] * X[None, :, None] - (np.einsum('bkc,k->bc', r, Y) / n)[:, None] * Y[None, :, None]; s = np.sqrt((r ** 2).mean((1, 2))); g = (m @ np.array([.26, .62, .12], np.float32) + 8) / 12 * 15; S = np.full(16, np.nan)
    for k in range(16):
        q = s[np.abs(g - k) < .75]
        if len(q) > 60: S[k] = np.percentile(q, 20)
    ok = np.isfinite(S); S = np.interp(np.arange(16), np.arange(16)[ok], S[ok]) if ok.any() else np.full(16, .03); return c(np.minimum(S, TOPE))      # más que eso ya no es ruido: es detalle
_l.peina.argtypes = [_p, _p, i_, i_, f_, _p, f_, _p]
def peina(Y, M, ta, T, s, fuerza=3.): o = np.empty_like(Y); _l.peina(c(Y), c(M), Y.shape[1], Y.shape[0], float(max(0, T * T - ta * ta) ** .5), c(s), fuerza, o); return o
def proceso(A, B, C, ta, T, fino=None, hasta=960, limpio=True, **kw):
    H, W = B.shape[:2]; t = tono(A, B, C); M, K, Bc = movimiento(*t, fino=fino or hasta / 2, hasta=hasta); Z, V = orden(M, K); F, _ = lleno(M, K, Bc, t[1]); k = W / M.shape[1]; Zf = c(lleno(np.dstack([Z] * 4) * 1., K, Bc, t[1])[0][..., 0] / k) if k != 1 else Z
    return dibuja(A, B, C, F, Zf, ta, T, E=fe(Bc, K), s=ruido(B) if limpio else None, **kw)
def abre(A, B, C, ta, T=.5, tam=960, **kw): return proceso(c(A), c(B), c(C), ta, T, hasta=tam, **kw)[0]
def junta(Q, x, ta, T, suave=0., chico=.15, tam=960, **kw):
    """cada cuadro pone el pedazo de tiempo que le toca, ± medio cuadro; un pedacito de menos de «chico» lo pone el de junto"""
    me = max(1e-3, (T * T - ta * ta) ** .5) * (.5 + suave / 2); a, b = x - me, x + me; J = [j for j in range(int(np.floor(a + .5)), int(np.floor(b + .5 - 1e-6)) + 1)]; L = {j: [max(a, j - .5), min(b, j + .5)] for j in J}
    while len(J) > 1 and L[J[0]][1] - L[J[0]][0] < chico: L[J[1]][0] = L[J[0]][0]; J.pop(0)
    while len(J) > 1 and L[J[-1]][1] - L[J[-1]][0] < chico: L[J[-2]][1] = L[J[-1]][1]; J.pop()
    s = None
    for i, j in enumerate(J): s = proceso(c(Q[j - 1]), c(Q[j]), c(Q[j + 1]), ta, T, hasta=tam, centro=x - j, desde=L[j][0] - j, fin=L[j][1] - j, suave=suave, suma=s, peinar=i == len(J) - 1, **kw)[0]
    return s
