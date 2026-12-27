#include "../src/coeur.hpp"
static mol::Coeur* c; static float sL[4096], sR[4096]; static char tx[256]; static char nom[1024]; static char change_[mol::NB];
extern "C" {
__attribute__((export_name("nom"))) char* nom_() { return nom; }
__attribute__((export_name("init"))) void init(int n) { mol::Coeur::langue(std::string(nom, (size_t)n)); c = new mol::Coeur; c->etage.prepare(44100); c->notif = [](int i) { change_[i] = 1; }; c->lieu(std::string(nom, (size_t)n)); }
__attribute__((export_name("scan"))) void scan() { c->scanner = true; c->scruter(); }
__attribute__((export_name("tic"))) void tic(double d) { c->tic(d); for (int k = 0; k < 6 && c->nourrir(); k++) {} }
__attribute__((export_name("audio"))) void audio(int n, int j) { for (int i = 0; i < n; i += 128) c->audio(sL + i, sR + i, std::min(128, n - i), j != 0); }
__attribute__((export_name("gauche"))) float* gauche() { return sL; }
__attribute__((export_name("droite"))) float* droite() { return sR; }
__attribute__((export_name("get"))) float get(int i) { return c->val[i]; }
__attribute__((export_name("set"))) void set(int i, float v) { c->change(i, v); }
__attribute__((export_name("disp"))) const char* disp(int i) { snprintf(tx, sizeof tx, "%s", c->disp(i).substr(0, 31).c_str()); return tx; }
__attribute__((export_name("nb"))) int nb() { return mol::NB; }
__attribute__((export_name("note"))) void note(int n) { c->noteOn(n); }
__attribute__((export_name("noteoff"))) void noteoff(int n) { c->noteOff(n); }
__attribute__((export_name("allumer"))) void allumer() { c->val[mol::LUM] = 1; }
__attribute__((export_name("pad"))) int pad(int i) { auto* u = c->lumiere.vu[i & 15]; return u[0] << 16 | u[1] << 8 | u[2]; }
__attribute__((export_name("relire"))) void relire() { c->poc.lire(); c->rechargePoc = true; }
__attribute__((export_name("res_"))) char* res_(int n) { return (char*)malloc((size_t)n); }
}
