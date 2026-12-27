"""El examen del obturador, con la respuesta exacta a la mano. Cosas recortadas de fotos se mueven sobre otra foto, en luz lineal: se sabe cómo se mueve cada punto y qué hay detrás, así que se puede «abrir el obturador» de veras y comparar.
   examen.py <carpeta de fondos .jpg> <carpeta de recortes .png con transparencia> [cuántas escenas]
   Error: diferencia media en % del tono de pantalla, en todo el cuadro y junto a las orillas que se mueven"""
import sys, glob, numpy as np, cv2; from obturador import abre, junta
N, M = 768, 128; lin = lambda x: np.where(x <= .04045, x / 12.92, ((x + .055) / 1.055) ** 2.4).astype(np.float32)
def luces(im, r):
    """a lineal, y lo que está quemado, más brillante de lo que cabe en la foto"""
    L = lin(im); k = r.uniform(1, 7) if r.random() < .6 else 1.; q = np.clip((im.min(-1) - .82) / .16, 0, 1)[..., None] ** 2; return (L * (1 + (k - 1) * q)).astype(np.float32)
class Capa:
    """una foto que se mueve: velocidad, un poco de aceleración, de giro y de acercamiento. a: su transparencia (None: el fondo)"""
    def __init__(s, L, a, r, vmax, centro):
        s.L = np.dstack([L * a[..., None], a]) if a is not None else L; s.c = np.array(centro, np.float32); an = r.uniform(0, 2 * np.pi); v = vmax * r.uniform(.15, 1) ** 1.2; s.v = np.array([np.cos(an), np.sin(an)]) * v; s.ac = r.normal(0, .06, 2) * v; s.w = r.normal(0, .012) * min(1, v / 20); s.z = r.normal(0, .008) * min(1, v / 20); s.p = r.uniform(-.5, .5, 2); s.e = 1.
    def pon(s, t):
        k = s.e * np.exp(s.z * t); a = s.w * t; c, q = k * np.cos(a), k * np.sin(a); R = np.array([[c, -q], [q, c]]); o = s.c + s.p + s.v * t + s.ac * t * t - R @ np.array([N / 2, N / 2]); return cv2.warpAffine(s.L, np.hstack([R, o[:, None]]).astype(np.float64), (N, N), flags=cv2.INTER_LINEAR, borderMode=cv2.BORDER_REFLECT_101 if s.L.shape[2] == 3 else cv2.BORDER_CONSTANT)
def expone(caps, t0, t1, n):
    S = np.zeros((N, N, 3), np.float32)
    for k in range(n):
        t = t0 + (t1 - t0) * (k + .5) / n; I = caps[0].pon(t)
        for c in caps[1:]: q = c.pon(t); I = q[..., :3] + I * (1 - q[..., 3:])
        S += I
    return S / n
def tono(L): L = np.maximum(L, 0); q = L * (1 + L / 16) / (1 + L); return np.where(q <= .0031308, 12.92 * q, 1.055 * np.maximum(q, 1e-9) ** (1 / 2.4) - .055)
def dife(X, Y): return 100 * np.abs(cv2.GaussianBlur((tono(X) - tono(Y)).astype(np.float32), (0, 0), 1.2)).mean(-1)      # suavizada: el ruido de la cámara no cuenta como error
if __name__ == '__main__':
    F, C = sorted(glob.glob(sys.argv[1] + '/*.jpg')), sorted(glob.glob(sys.argv[2] + '/*.png')); n = int(sys.argv[3]) if len(sys.argv) > 3 else 12; S = {}; ta = 24 / 500
    lee = lambda f, m=1: cv2.resize(cv2.imread(f, m), (N, N), interpolation=cv2.INTER_AREA).astype(np.float32) / 255
    for j in range(n):
        r = np.random.default_rng((12, j)); vmax = float(r.choice([25, 40, 60, 80])); fo = Capa(luces(lee(F[r.integers(len(F))])[..., ::-1], r), None, r, r.uniform(0, .45) * vmax, (N / 2, N / 2)); fo.e = 1.06; caps = [fo]
        for _ in range(int(r.integers(1, 3))):
            q = lee(C[r.integers(len(C))], cv2.IMREAD_UNCHANGED); L, a = luces(q[..., 2::-1], r), q[..., 3]; c = Capa(L, a, r, vmax, r.uniform(.35, .65, 2) * N)
            while np.hypot(*(c.v - fo.v)) < .5 * vmax: c = Capa(L, a, r, vmax, c.c)
            c.e = r.uniform(.6, 1.15); caps.append(c)
        v = max(np.hypot(*c.v) for c in caps) + 1; ns = lambda d: int(np.clip(np.ceil(v * d / .6), 3, 96)); foto = lambda t: expone(caps, t - ta / 2, t + ta / 2, ns(ta)); B = foto(0); g = float(np.clip(.18 / max(1e-3, float(np.median(B.mean(-1)))), .3, 4)); s = r.uniform(.004, .012)
        ru = lambda I: np.maximum(I * g + r.standard_normal(I.shape).astype(np.float32) * (s * np.sqrt(np.maximum(I * g, 0) * .18) + .0008), 0).astype(np.float32); A, B, D = ru(foto(-1)), ru(B), ru(foto(1)); Q = {k: ru(foto(k * .4)) for k in range(-3, 5)}      # .4: a 60 cuadros, contra los de 24
        Z = np.zeros((N, N), np.uint8)
        for k, c in enumerate(caps[1:], 1): Z[c.pon(0)[..., 3] > .5] = k
        w = int(v / 4 + 2); o = cv2.dilate((cv2.morphologyEx(Z, cv2.MORPH_GRADIENT, np.ones((3, 3), np.uint8)) > 0).astype(np.uint8), cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (2 * w + 1, 2 * w + 1))) > 0; q = np.zeros_like(o); q[M:-M, M:-M] = 1; o &= q
        if o.sum() < 400: continue
        X = expone(caps, -.25, .25, ns(.5)) * g; X2 = expone(caps, -.05, .45, ns(.5)) * g
        for nom, V, Y in (('como se grabó', X, B), ('de 24', X, abre(A, B, D, ta, .5, tam=384, limpio=False)), ('de 60, a media distancia de dos cuadros', X2, junta(Q, .5, ta / .4, .5 / .4, tam=384, limpio=False))): d = dife(V, Y); S.setdefault(nom, []).append((d[q].mean(), d[o].mean()))
        print(j, {k: round(float(x[-1][1]), 2) for k, x in S.items()}, flush=True)
    for k, x in S.items(): print(f'{k:42s} todo {np.mean(x, 0)[0]:.2f}   orillas {np.mean(x, 0)[1]:.2f}')
