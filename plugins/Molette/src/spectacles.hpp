// Spectacles de lumière pour les 16 pads (0 = en bas à gauche, rangées de bas en haut). Chaque lumière part à pleine puissance et retombe avec la musique.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace lum {
constexpr int NSPEC = 24;
static const char* const SPECTACLES[NSPEC] = {"Miroir du visuel", "Ondes de choc", "Pluie de néons", "Analyseur", "Cœur battant", "Serpent", "Plasma", "Brasier", "Comète", "Damier", "Spirale", "Orage", "Feux d’artifice", "Marée", "Aurore", "Tunnel", "Boussole", "Constellation", "Briques", "Kaléidoscope", "Balayage laser", "Chute libre", "Boule disco", "Rituel"};
struct Contexte { double t, temps; float niveau; const float* barres; uint32_t appuis; const uint8_t (*visuel)[3]; }; // temps : en noires
class Spectacle {
  struct C3 { float r = 0, v = 0, b = 0; };
  static float fr(double x) { return (float)(x - floor(x)); }
  static float lim(float x) { return x < 0 ? 0 : x > 1 ? 1 : x; }
  static uint32_t h(uint32_t x) { x ^= x >> 16; x *= 0x7feb352dU; x ^= x >> 15; x *= 0x846ca68bU; return x ^ x >> 16; }
  static float hf(uint32_t a, uint32_t b = 0) { return (float)(h(a * 7919 + b * 104729 + 17) & 65535) / 65536.f; }
  static C3 tsl(float t, float l, float s = 1) { t = fr(t) * 6; l = lim(l); float x = 1 - fabsf(fmodf(t, 2) - 1); C3 c; int k = (int)t; if (k == 0) c = {1, x, 0}; else if (k == 1) c = {x, 1, 0}; else if (k == 2) c = {0, 1, x}; else if (k == 3) c = {0, x, 1}; else if (k == 4) c = {x, 0, 1}; else c = {1, 0, x}; auto m = [&](float q) { return (1 - s + s * q) * l; }; return {m(c.r), m(c.v), m(c.b)}; }
  static C3 max3(C3 a, C3 b) { return {std::max(a.r, b.r), std::max(a.v, b.v), std::max(a.b, b.b)}; }
  static C3 feu(float x) { x = lim(x); return {lim(x * 2.6f), lim(x * 2.1f - .55f), lim(x * 3.2f - 2.3f)}; }
  double tApp[16]; uint32_t avant = 0; float bat = 0, lent = 0;
 public:
  Spectacle() { for (double& x : tApp) x = -9; }
  void calcule(int k, const Contexte& c, uint8_t (*o)[3]) {
    const double B = c.temps; const uint32_t n = (uint32_t)(int64_t)floor(B); const float f = fr(B), n4 = (float)(n & 3); (void)n4;
    if (c.niveau > lent + .12f) bat = 1; else bat *= .80f; lent += (c.niveau - lent) * .25f; float puls = std::max(bat, (1 - f) * (1 - f)), niv = .55f + .45f * std::max(c.niveau, puls);
    for (int i = 0; i < 16; i++) if ((c.appuis & ~avant) >> i & 1) tApp[i] = c.t; avant = c.appuis;
    float bas = 0, med = 0, aig = 0; for (int i = 0; i < 20; i++) (i < 6 ? bas : i < 13 ? med : aig) += c.barres[i] / (i < 6 ? 6.f : 7.f);
    float mx = 1; if (k == 0) for (int i = 0; i < 16; i++) for (int j = 0; j < 3; j++) mx = std::max(mx, (float)c.visuel[i][j]);
    for (int i = 0; i < 16; i++) {
      const int x = i & 3, y = i >> 2; const float cx = (float)x - 1.5f, cy = (float)y - 1.5f, d = sqrtf(cx * cx + cy * cy), an = atan2f(cy, cx) / (2 * (float)M_PI) + .5f; const int an12 = std::max(abs(2 * x - 3), abs(2 * y - 3)) > 1; C3 p;
      switch (k) {
        case 0: { float q[3], lo = 1e9f, hi = 1; for (int j = 0; j < 3; j++) { q[j] = c.visuel[i][j]; lo = std::min(lo, q[j]); hi = std::max(hi, q[j]); } float g = niv * hi / mx * powf(hi / mx, -.35f); lo *= .75f; for (float& w : q) w = (w - lo) / (hi - lo + 1e-3f) * g; p = {q[0], q[1], q[2]}; } break;
        case 1: for (uint32_t q = 0; q < 3; q++) { uint32_t m = n - q; float ox = hf(m, 1) * 3, oy = hf(m, 2) * 3, r = ((float)q + f) * 2.3f, e = fabsf(hypotf((float)x - ox, (float)y - oy) - r); p = max3(p, tsl(.72f + hf(m, 3) * .45f, (1 - e / .95f) * (1.05f - ((float)q + f) * .33f))); } break;
        case 2: { double v = c.t * (1.6 + hf((uint32_t)x, 7)) + x * 1.7; float z = fr(v / 5) * 5; uint32_t g = (uint32_t)floor(v / 5); float e = z - (float)(3 - y); p = tsl(.45f + hf(g, (uint32_t)x) * .5f, e >= 0 ? 1 - e / 2.1f : 1 + e * 3); if (e >= 0 && e < .45f) p = max3(p, {.7f, .8f, 1}); } break;
        case 3: { float a = 0; for (int q = 0; q < 5; q++) a = std::max(a, c.barres[x * 5 + q]); a = a * 4.4f - (float)y; static const float T[4] = {.36f, .20f, .10f, .98f}; p = tsl(T[y], a); } break;
        case 4: { float q = fr(B / 2), s = std::max(expf(-q * 9), q > .16f ? .85f * expf(-(q - .16f) * 8) : 0); float r = .7f + 1.9f * s; p = d < r ? C3{1, .06f + .5f * s * (d < 1), .16f + .3f * s} : C3{.25f * s, 0, .05f}; float g = d < 1 ? .3f + .7f * s : s; p = {p.r * g, p.v * g, p.b * g}; } break;
        case 5: { static const uint8_t R[16] = {0, 1, 2, 3, 7, 6, 5, 4, 8, 9, 10, 11, 15, 14, 13, 12}; int rg = 0; for (int q = 0; q < 16; q++) if (R[q] == i) rg = q; float pos = fr(B / 8) * 30; pos = pos > 15 ? 30 - pos : pos; bool al = fr(B / 8) < .5f; float e = al ? pos - (float)rg : (float)rg - pos; p = tsl(.33f + (float)rg / 16 * .55f, e < -.5f ? 0 : 1 - e / 6); uint32_t po = h(n / 4) & 15; if ((int)po == i) p = max3(p, {1, .1f * f, .1f}); } break;
        case 6: { float s = sinf(cx * 1.3f + (float)c.t * 1.1f) + sinf(cy * 1.1f - (float)c.t * .8f) + sinf(d * 1.9f - (float)c.t * 1.7f); p = tsl(.62f + s * .16f + (float)c.t * .02f, .45f + .55f * lim(.5f + s * .35f) * niv); } break;
        case 7: { float r = hf((uint32_t)(c.t * 9), (uint32_t)i) * .5f + .5f * sinf((float)c.t * 5 + (float)x * 2.1f) * .4f; p = feu((1.05f - (float)y * .30f) * (.62f + .75f * std::max(bas, puls * .8f)) + r * .32f - .12f); } break;
        case 8: { static const int8_t T[16] = {0, 1, 2, 3, 11, -1, -1, 4, 10, -1, -1, 5, 9, 8, 7, 6}; int q = T[i]; if (q >= 0) { float e = fr(B / 4 - q / 12.) * 12, e2 = fr(B / 4 + .5 - q / 12.) * 12; p = max3(tsl(.53f, 1 - e / 6, e < 1 ? .1f : 1), tsl(.88f, 1 - e2 / 6, e2 < 1 ? .1f : 1)); } else p = tsl(.75f, puls * puls); } break;
        case 9: { bool a = ((x + y + (int)n) & 1) != 0; float q = (float)(n / 8) * .19f; p = a ? tsl(q + .78f, 1 - f * .75f) : tsl(q + .48f, .12f + .5f * f * f); } break;
        case 10: { float q = fr(an * 2 + d * .28f - B / 4); p = tsl(.55f + d * .13f + (float)B * .02f, q < .5f ? 1 - q * 1.7f : (q - .5f) * .3f); } break;
        case 11: { uint32_t m = n; float ec = 0; if (hf(m, 5) > .35f || bat > .9f) { float col = hf(m, 6) * 4; for (int q = 0; q <= 3 - y; q++) col += hf(m, 20 + (uint32_t)q) * 2.2f - 1.1f; ec = fabsf(lim(col / 4) * 3.99f - .5f - (float)x) < .62f ? 1 : 0; ec *= f < .10f ? 1 : f < .18f ? .15f : f < .30f ? 1 : expf(-(f - .3f) * 6); } float ci = f < .06f && hf(m, 9) > .5f ? .8f : 0; p = max3(tsl(.70f, .10f + .16f * (.5f + .5f * sinf((float)c.t * 1.3f + (float)i))), {ec * .85f + ci * .6f, ec * .9f + ci * .5f, std::max(ec, ci)}); } break;
        case 12: for (uint32_t q = 0; q < 2; q++) { uint32_t m = n / 2 * 2 + q * 1; double z = B - (double)(n / 2 * 2) - q; if (z < 0) { m -= 2; z += 2; } float a = (float)z, ox = .5f + hf(m, 1) * 2, oy = 1.4f + hf(m, 2) * 1.4f, tn = hf(m, 3); if (a < .45f) { float yy = a / .45f * oy; p = max3(p, tsl(.12f, fabsf((float)x - roundf(ox)) < .5f ? 1 - fabsf((float)y - yy) : 0, .3f)); } else { float r = (a - .45f) * 2.6f, e = hypotf((float)x - ox, (float)y - oy); p = max3(p, tsl(tn + e * .05f, e < r + .4f ? (1.25f - (a - .45f) * .8f) * (hf(m * 16 + (uint32_t)i, (uint32_t)(c.t * 12)) > .25f ? 1 : .35f) : 0)); } } break;
        case 13: { float hh = 2 + 1.6f * sinf((float)B * (float)M_PI / 4) + .55f * sinf((float)c.t * 2.4f + (float)x * 1.4f) + med; float e = hh - (float)y; p = e > 0 ? tsl(.50f + std::min(e, 3.f) * .055f, .35f + .65f / (1 + e * .55f)) : C3{}; if (e > 0 && e < .8f) p = max3(p, {.65f, 1, 1}); } break;
        case 14: { float a = sinf((float)c.t * .7f + (float)x * .9f) + sinf((float)c.t * .43f - (float)x * .6f + (float)y * .5f); p = tsl(.36f + .10f * a + (float)y * .10f, .40f + .60f * lim(.55f + .35f * a + .25f * sinf((float)y * 1.3f - (float)c.t)) * niv, .92f); } break;
        case 15: { int an_ = an12 ? 1 : 0; float q = fr(B - an_ * .5); p = tsl((float)(n + (uint32_t)(q > f ? 1 : 0)) * .13f + (an_ ? 0 : .5f), (1 - q) * (1 - q) + .05f); } break;
        case 16: { float a = fr(an - B / 8), e = std::min(a, 1 - a), a2 = fr(an + .5f - B / 8), e2 = std::min(a2, 1 - a2); p = max3({1.f * lim(1 - e * 7), .05f, .1f * lim(1 - e * 7)}, {lim(1 - e2 * 7) * .9f, lim(1 - e2 * 7) * .9f, lim(1 - e2 * 7)}); p.v = std::max(0.f, p.v - .05f); if (d < 1) p = max3(p, tsl(.76f, puls * .7f)); } break;
        case 17: { float per = 1.4f + hf((uint32_t)i, 3) * 2.2f, q = fr(c.t / per + hf((uint32_t)i, 4)); uint32_t m = (uint32_t)(c.t / per + hf((uint32_t)i, 4)); float s = sinf(q * (float)M_PI); s = s * s * s; bool or_ = hf(m, (uint32_t)i) > .8f; p = tsl(or_ ? .11f : .60f + hf(m, 40 + (uint32_t)i) * .2f, s * (hf(m, 80 + (uint32_t)i) > .3f ? 1 : .2f) + aig * .3f, or_ ? .8f : .55f); } break;
        case 18: { uint32_t m = n % 16, s0 = n / 16; int rg = y * 4 + ((y & 1) ? 3 - x : x); float l = (uint32_t)rg < m ? .55f + .45f * puls : (uint32_t)rg == m ? lim(f * 4) : 0; if (m == 15 && f > .5f) l = fr(f * 6) < .5f ? 1 : 0; p = tsl(hf(s0) + (float)y * .11f, l); } break;
        case 19: { float ax = fabsf(cx), ay = fabsf(cy); float a = sinf(ax * 2.1f + (float)B * .8f) * sinf(ay * 2.1f - (float)B * .55f), s = ax + ay; p = tsl(fr(a * .35f + (float)B * .045f + s * .08f), .3f + .7f * lim(.5f + a + .5f * puls - .2f)); } break;
        case 20: { float ph = fr(B / 4), z = (ph < .5f ? ph * 2 : 2 - ph * 2) * 3; float a = lim(1.15f - fabsf((float)x - z) * 1.1f), b = lim(1.15f - fabsf((float)y - (3 - z)) * 1.1f); p = max3({a, 0, a * .12f}, {0, b * .35f, b}); if (a * b > .4f) p = {1, 1, 1}; } break;
        case 21: { uint32_t m = n + (uint32_t)0; for (uint32_t q = 0; q < 2; q++) { uint32_t g = m - q; int col = (int)(h(g * 31 + 5) & 3); if (col != x) continue; float yy = 3.6f - ((float)q + f) * 3.4f; float e = (float)y - yy; p = max3(p, tsl((float)(g % 12) / 12, e > -.6f ? 1 - std::max(0.f, e) / 2.6f : 0)); } if (y == 0) p = max3(p, tsl(.75f, bas * .5f * puls)); } break;
        case 22: { uint32_t m = (uint32_t)floor(B * 2); float q = fr(B * 2); float r = hf(m, (uint32_t)i + 100); p = r > .55f ? tsl(hf(m, (uint32_t)i + 300), 1 - q * .55f, r > .9f ? .1f : .95f) : C3{}; } break;
        default: { int cr = (x == y) || (x + y == 3); uint32_t m = n & 7; float l = m < 4 ? (cr ? 1 : .0f) : (cr ? 0.f : 1); l *= .25f + .75f * puls; p = cr ? C3{l, 0, l * .06f} : C3{l * .62f, 0, l}; if (m == 7 && f > .5f) { float w = fr(f * 8) < .5f ? 1.f : 0; p = {w, w, w}; } } break;
      }
      // chaque pad touché lance une onde blanche, quel que soit le spectacle
      for (int q = 0; q < 16; q++) { float a = (float)(c.t - tApp[q]); if (a < 0 || a > .75f) continue; float e = fabsf(hypotf((float)(x - (q & 3)), (float)(y - (q >> 2))) - a * 6.5f), l = (1 - e / .8f) * (1 - a / .75f); if (l > 0) p = max3(p, {l, l * .92f, l}); }
      if (c.appuis >> i & 1) p = {1, 1, 1};
      o[i][0] = (uint8_t)(lim(p.r) * 127); o[i][1] = (uint8_t)(lim(p.v) * 127); o[i][2] = (uint8_t)(lim(p.b) * 127);
    }
  }
};
}
