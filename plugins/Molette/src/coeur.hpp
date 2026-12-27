// Molette : tout le lecteur (navigation, file, lecture, égaliseur), sans dépendance au SDK.
//   scruter()  : fil « bibliothèque », lit les disques
//   tic()      : fil « lecteur », toutes les 10 ms : gestes, textes, écran
//   nourrir()  : fil « lecteur », remplit la réserve de son
//   audio()    : fil audio de la MPC, ne fait que lire la réserve
#pragma once
#include <deque>
#include <mutex>
#include "biblio.hpp"
#include "decode.hpp"
#include "langue.hpp"
#include "dj.hpp"
#include "pads.hpp"
#include "spectacles.hpp"
namespace mol {
#ifdef MOLETTE_WEB
struct Verrou { void lock() {} void unlock() {} };
#else
typedef std::mutex Verrou;
#endif
using bib::M;
enum { REEL, PAS, OUI };
struct Desc { std::string id, nom; int genre, n; float def; bool autom; };
enum P { VOL, VIT, POS, MOL, DEF, CMD, KEY, ENT, ECR, SELI, ASC, JOU, FAV, ALE, REP, SUI, PAD, VIS, EQP, EQ, FGL = EQ + 5, FPO, FCA, SG, SA, SB, SM, CHA, HAL, VEI, BAR, CR = BAR + 20, CNP = CR + 8, CNF, CNB, CF, CFB = CF + 11, CRF = CFB + 11, PHA = CRF + 2, LSG, LSA, LSB, LSM, LSR, PVC, PVF, PVB, MOD, FSEL, MX, MY, DOI, FNO, BNO, ENF, ENB, CUZ, CUL, FXX, FXY, FXB, FXI, FXT, FXM, FXV, FTA, FCO, FXA, MZP = FXA + 16, MZF, MP, MPM = MP + 256, MF = MPM + 256, MFM = MF + 256, SCN = MFM + 256, IMG, AUT, LUM, LUS, LPR, LSU, FLX, FLY, CRV, ENV, SKN, SKF, FAM, LCD, TX,
  TIT = TX, CPT, RL, RR = RL + 8, N1 = RR + 8, N2, NAR, NAL, NRG, T0, T1, FT, FA, LTG, LTA = LTG + 4, LTB = LTA + 4, TT = LTB + 4, TD = TT + 6, TR = TD + 6, TL = TR + 6, LST = TL + 6, VTX, CL, CD = CL + 8, INF = CD + 8, TVE = INF + 3, FXN, FXS = FXN + 16, FXP = FXS + 16, SCT, LNM, NB };
constexpr int NC = 4, NM = 6; // lignes visibles des colonnes et du tableau
enum { cMenu, cPrec, cSuiv, cOk, cPlay, cLig, cPlus = 13, cFav, cAle, cRep, cFlow, cFlowC = 25, cCarte, cFerme = 34, cG, cTab = 50, cAlbum = 56, cSrc = 57, cScan = 62, cRien };
constexpr int TPAS = 500; constexpr uint32_t RES = 65536;
enum { eDivise, eListe, eAlbums, eLecture, eCherche, eVide };

struct Item { std::string l, r; int cov = -1; std::function<void()> go; M m; };
struct Page { std::string titre; int type = eListe; int n = 0; std::function<Item(int)> it; int sel = 0, haut = 0; std::vector<M> chansons; std::string vide; };

struct Coeur {
  std::vector<Desc> desc; std::unique_ptr<std::atomic<float>[]> val, recu; std::unique_ptr<std::atomic<bool>[]> touche; std::string txt[NB - TX]; Verrou mt; std::function<void(int)> notif; std::function<void()> redessiner; int cyc = 1;
  // ---- état
  bib::Lieux lx; bib::Pochettes poc; bib::B b = std::make_shared<bib::Biblio>(); bib::B nouvelle; Verrou mb; std::atomic<bool> scanner{true}, stop{false}, enScan{false}, rechargePoc{false}, rechargeAp{false}; std::atomic<uint32_t> premierAl{0}; std::atomic<int> scanN{0}, pocN{0}, etape{0}; bib::Lieux lieuxN; bool lieuxNeufs = false; std::string plug, rac;
  std::vector<Page> pile; std::vector<M> file; std::vector<int> ordre; int ici = -1; uint32_t alea = 12345;
  std::unordered_map<std::string, int> favoris, ecoutes; double t = 0, tDef = -9, tMol = -9, tPos = -9, tRep = -9, tFlow = -9, tSauve = -1, tDefil = 0, tViz = 0, tCmd = -9, tSeek = -9, tAsc = -9, tFpo = -9, tMenu = 0, tFiltre[4] = {-9, -9, -9, -9}; float molP = 0, molAcc = 0; int defP = 50, flowP = 50, flowI = 0, flowAcc = 0, defil = 0; float seekV = -1; int cmdVu = cRien; bool sale = true, saleB = true, saleF = true, salePL = true; double finVeille = 0;
  // ---- vue Bibliothèque
  int selG = 0, selA = 0, selB = 0, hG = 0, hA = 0, hB = 0, hM = 0, src = 0; std::vector<int> vA, vB; std::vector<M> vM; std::vector<M> flowM;
  std::string cherche; std::vector<M> trouve; int trSel = 0;
  // ---- son
  struct Marque { uint32_t p; M m; double t0; int i; };
  std::unique_ptr<float[]> res{new float[RES * 2]()}; std::atomic<uint32_t> rd{0}, wr{0}, videA{0}; std::atomic<int> videG{0}; int videVu = 0; std::atomic<bool> joue{false}; std::atomic<float> hal{0}; std::unique_ptr<std::atomic<float>[]> ecoute{new std::atomic<float>[2048]()}; std::atomic<uint32_t> ecouteP{0};
  std::unique_ptr<dec::Flux> flux; std::deque<Marque> marques; M courant; double t0Cour = 0; uint32_t pCour = 0; bool finFlux = true, attendFin = false; std::vector<float> bloc = std::vector<float>(2 * 2048); int echecs = 0; std::atomic<int> padNote{-1}; std::atomic<int> transp{0}; int transpVu = 0;
  float g = 0, vol = 0; double frac = 0; float eqv[5] = {9, 9, 9, 9, 9}, co[5][5] = {}, ez[5][4] = {}, pre = 1, preC = 1; bool eqActif = false; bool jouaitMpc = false;

  int aj(const char* id, const char* nom, int g, int n, float def, bool a = false) { desc.push_back({id, tr(nom), g, n, def, a}); return (int)desc.size() - 1; }
  Coeur() {
    aj("vol", "Volume", REEL, 0, .8f, true); aj("vitesse", "Vitesse", REEL, 0, .5f, true); aj("position", "Position", REEL, 0, 0); aj("molette", "Molette", REEL, 0, 0); aj("defiler", "Défiler", PAS, 101, .5f); aj("cmd", "Commande", PAS, 64, 1); aj("touche", "Lettre", PAS, 32, 1); aj("entree", "Valider", OUI, 2, 0); aj("ecran", "Écran", PAS, 8, 0); aj("sel", "Sélection", PAS, 9, 0); aj("ascenseur", "Liste", REEL, 0, 1);
    aj("lecture", "Lecture", OUI, 2, 0, true); aj("favori", "Favori", OUI, 2, 0); aj("aleatoire", "Aléatoire", OUI, 2, 0); aj("repeter", "Répéter", PAS, 3, 0); aj("suivre", "Suivre Play", OUI, 2, 1); aj("pads", "Pads", OUI, 2, 1); aj("visuel", "Visuel", OUI, 2, 0); aj("eqp", "Égaliseur", PAS, 9, 0);
    static const char* E[] = {"60 Hz", "250 Hz", "1 kHz", "4 kHz", "12 kHz"}; for (int i = 0; i < 5; i++) aj(("eq" + std::to_string(i)).c_str(), E[i], REEL, 0, .5f, true);
    aj("flowglisse", "Pochettes", PAS, 101, .5f); aj("flowpos", "Album", REEL, 0, 0); aj("carte", "Titres", OUI, 2, 0); aj("defg", "Genres", REEL, 0, 1); aj("defa", "Artistes", REEL, 0, 1); aj("defb", "Albums", REEL, 0, 1); aj("defm", "Morceaux", REEL, 0, 1); aj("scan", "Lecture disque", OUI, 2, 0); aj("halo", "Halo", REEL, 0, 0); aj("veille", "Veille", PAS, 5, 0);
    auto suite = [&](const char* id, int n, int ty, int k, float d) { for (int i = 0; i < n; i++) aj((std::string(id) + std::to_string(i)).c_str(), id, ty, k, d); };
    suite("barre", 20, REEL, 0, 0); suite("pochl", 8, PAS, 91, 1); suite("pochn", 1, PAS, 91, 0); suite("pochnf", 1, PAS, 45, 0); suite("pochnb", 1, PAS, 3, 0); suite("pochf", 11, PAS, 45, 0); suite("pochfb", 11, PAS, 3, 1); suite("pochr", 2, PAS, 91, 1); suite("phase", 1, PAS, 4, 0); suite("selg", 1, PAS, 5, 1); suite("sela", 1, PAS, 5, 1); suite("selb", 1, PAS, 5, 1); suite("selm", 1, PAS, 7, 1); suite("source", 1, PAS, 6, 0); suite("pochp", 1, PAS, 91, 0); suite("pochpf", 1, PAS, 45, 0); suite("pochpb", 1, PAS, 3, 0); suite("mode", 1, OUI, 2, 0); suite("self", 1, PAS, 9, 1);
    aj("doigtx", "Doigt X", REEL, 0, 0); aj("doigty", "Doigt Y", REEL, 0, 0); aj("reflet", "Reflet", PAS, 25, 1); aj("cranf", "Pochettes", PAS, 101, .5f); aj("cranb", "Biblio", PAS, 101, .5f); aj("validef", "Valider", OUI, 2, 0); aj("valideb", "Valider", OUI, 2, 0); aj("curz", "Colonne", PAS, 6, 1); aj("curl", "Ligne", PAS, 7, 1);
    aj("padx", "Pad X", REEL, 0, 0); aj("pady", "Pad Y", REEL, 0, 0); aj("banque", "Banque", PAS, 4, 0); aj("fxforce", "Intensité", REEL, 0, .5f, true); aj("fxtemps", "Durée effet", PAS, 5, .5f, true); aj("fxdose", "Dosage", REEL, 0, 1, true); aj("fxverrou", "Verrou", OUI, 2, 0); aj("tap", "Tap", OUI, 2, 0); aj("coupe", "Couper", OUI, 2, 0);
    suite("fxa", 16, OUI, 2, 0); aj("mosp", "mosp", OUI, 2, 0); aj("mosf", "mosf", OUI, 2, 0); suite("mp", 256, PAS, 1024, 0); suite("mpm", 256, PAS, 512, 0); suite("mf", 256, PAS, 1024, 0); suite("mfm", 256, PAS, 512, 0); aj("scene", "Scène", PAS, 8, 0); aj("image", "Image", PAS, 48, 0); aj("auto", "Scène auto", OUI, 2, 1); aj("lumieres", "Lumière pads", OUI, 2, 1); aj("spectacle", "Spectacle", PAS, 24, 1.f / 23); aj("specprec", "Spectacle -", OUI, 2, 0); aj("specsuiv", "Spectacle +", OUI, 2, 0); aj("pochx", "Pochettes X", REEL, 0, 0); aj("pochy", "Pochettes Y", REEL, 0, 0); aj("cranv", "Scène", PAS, 101, .5f); aj("validev", "Valider", OUI, 2, 0); aj("apparence", "Apparence", PAS, 16, 0); aj("modele", "Modèle", PAS, 14, 0); aj("finition", "Finition", PAS, 3, 0); aj("lcd", "LCD", OUI, 2, 0);
    if ((int)desc.size() != TX) { fprintf(stderr, "decalage %d %d\n", (int)desc.size(), (int)TX); abort(); }
    suite("txt", NB - TX, PAS, TPAS, 0);
    val.reset(new std::atomic<float>[NB]); recu.reset(new std::atomic<float>[NB]); touche.reset(new std::atomic<bool>[NB]); for (int i = 0; i < NB; i++) { val[i] = desc[(size_t)i].def; recu[i] = desc[(size_t)i].def; touche[i] = false; }
    flowM.reserve(64); accueil();
  }
  static bool langue(const std::string& plugin) { std::vector<uint8_t> d; EN() = !(dq::lireTout(plugin + "/Content/langue.txt", d, 100) && d.size() >= 2 && d[0] == 'f'); return EN(); }
  void lieu(const std::string& plugin) { lx = bib::lieux(plugin); plug = plugin; rac = lx.racine; poc.dossier = plugin + "/Plugin Skins"; poc.table = plugin + "/Content/pochettes.txt"; poc.lire(); lireMemoire(); { std::vector<uint8_t> d; if (dq::lireTout(fSkin(), d, 20) && !d.empty()) { int k = atoi(std::string(d.begin(), d.end()).c_str()); if (k >= 0 && k < 16) ecrireP(SKN, k); } } }

  // ---- paramètres
  int pas(int i) const { return (int)lroundf(val[i] * (float)(desc[(size_t)i].n - 1)); }
  void ecrire(int i, float v) { if (fabsf(val[i] - v) < 1e-6f) return; val[i] = v; if (notif) notif(i); }
  void ecrireP(int i, int k) { ecrire(i, (float)k / (float)(desc[(size_t)i].n - 1)); }
  void ecrireT(int i, const std::string& s0) { std::string s = s0; { std::lock_guard<Verrou> l(mt); if (txt[i - TX] == s) return; txt[i - TX].swap(s); } cyc = cyc % (TPAS - 1) + 1; int k = cyc; if (k == pas(i)) k = k % (TPAS - 1) + 1; val[i] = (float)k / (TPAS - 1); if (notif) notif(i); }
  // un toucher peut commencer et finir entre deux tours du fil lecteur : on garde sa dernière position
  std::atomic<float> dernX[3] = {}, dernY[3] = {}; std::atomic<bool> tapXY[3] = {};
  void change(int i, float v) { if (i < 0 || i >= NB) return; if (v > 1e-4f) { if (i == MX || i == FXX || i == FLX) dernX[i == FXX ? 1 : i == FLX ? 2 : 0] = v; else if (i == MY || i == FXY || i == FLY) { int k = i == FXY ? 1 : i == FLY ? 2 : 0; dernY[k] = v; tapXY[k] = true; } } if (i >= TX || (i >= BAR && i <= FSEL) || i == DOI || i == CUZ || i == CUL || (i >= FXA && i < SCN) || i == IMG || (i >= SKF && i < TX) || i == ECR || i == SELI || i == CHA || i == HAL) return; if (i <= VIT || (i >= EQ && i < EQ + 5) || i == FXI || i == FXM) val[i] = v; recu[i] = v; touche[i].store(true, std::memory_order_release); }
  std::string disp(int i) { if (i >= TX) { std::lock_guard<Verrou> l(mt); return txt[i - TX]; } char b[40]; float v = val[i]; if (i == VOL) snprintf(b, sizeof b, "%d %%", (int)lroundf(v * 100)); else if (i == VIT) snprintf(b, sizeof b, "%d %%", (int)lroundf(50 + v * 100)); else if (i >= EQ && i < EQ + 5) { int k = (int)lroundf(v * 24 - 12); snprintf(b, sizeof b, k ? "%+d dB" : "%d dB", k); } else if (desc[(size_t)i].genre == OUI) return tr(v > .5f ? "Oui" : "Non"); else if (i == EQP) return nomEq(pas(i)); else if (i == FXT) { static const char* T[] = {"÷ 4", "÷ 2", "x 1", "x 2", "x 4"}; return T[pas(i)]; } else if (i == FXB) return std::string(1, (char)('A' + pas(i))); else if (i == DEF || i == FGL || i == MOL || (i >= MP && i < SCN) || i == IMG || i == CRV) return ""; else snprintf(b, sizeof b, "%d %%", (int)lroundf(v * 100)); return b; }
  static const char* nomEq(int i) { static const char* N[] = {"Neutre", "Basses", "Aigus", "Rock", "Électro", "Voix", "Sourire", "Nuit", "Perso"}; return tr(N[std::max(0, std::min(8, i))]); }
  static std::string court(const std::string& s, size_t max = 31) { if (s.size() <= max) return s; size_t k = max - 3; while (k && ((uint8_t)s[k] & 0xC0) == 0x80) k--; while (k && s[k - 1] == ' ') k--; return s.substr(0, k) + "…"; }
  static std::string glisse(const std::string& s, int pas, size_t max = 31) { if (s.size() <= max) return s; std::vector<size_t> c; for (size_t i = 0; i < s.size(); i++) if (((uint8_t)s[i] & 0xC0) != 0x80) c.push_back(i); int m = 0; while (m < (int)c.size() && s.size() - c[(size_t)m] > max) m++; int cy = m + 12, p = pas % (2 * cy); if (p >= cy) p = 2 * cy - 1 - p; p = std::max(0, std::min(m, p - 6)); size_t a = c[(size_t)p], e = std::min(s.size(), a + max); while (e < s.size() && e > a && ((uint8_t)s[e] & 0xC0) == 0x80) e--; return s.substr(a, e - a); }
  static std::string duree(double s) { if (s < 0) s = 0; int k = (int)s; char b[24]; if (k >= 3600) snprintf(b, sizeof b, "%d:%02d:%02d", k / 3600, k / 60 % 60, k % 60); else snprintf(b, sizeof b, "%d:%02d", k / 60, k % 60); return b; }
  static std::string nb(size_t n, const char* un) { return std::to_string(n) + " " + tr(un) + (n > 1 ? (!EN() && std::string(un) == "morceau" ? "x" : "s") : ""); }
  std::string cle(const M& m) const { const std::string& c = m->chemin; return !lx.racine.empty() && c.compare(0, lx.racine.size(), lx.racine) == 0 ? c.substr(lx.racine.size()) : c; }
  int cadre(const M& m) const { return m ? poc.pour(m->cleAlbum) : 0; }

  // ---- mémoire : favoris et écoutes, dans le dossier « Molette » du disque
  std::string dossierMem() const { return rac + "/Molette"; }
  void lireMemoire() { std::vector<uint8_t> d; if (!dq::lireTout(dossierMem() + "/memoire.txt", d, 4000000)) return; std::string s(d.begin(), d.end()); size_t p = 0; while (p < s.size()) { size_t f = s.find('\n', p); if (f == std::string::npos) f = s.size(); std::string l = s.substr(p, f - p); p = f + 1; size_t a = l.find('\t'), c = a == std::string::npos ? a : l.find('\t', a + 1); if (c == std::string::npos) continue; std::string k = l.substr(c + 1); if (l[0] == '1') favoris[k] = 1; int n = atoi(l.c_str() + a + 1); if (n > 0) ecoutes[k] = n; } }
  void sauverMemoire() { std::string o; for (auto& x : favoris) { auto e = ecoutes.find(x.first); o += "1\t" + std::to_string(e == ecoutes.end() ? 0 : e->second) + "\t" + x.first + "\n"; } for (auto& x : ecoutes) if (!favoris.count(x.first)) o += "0\t" + std::to_string(x.second) + "\t" + x.first + "\n"; dq::creer(dossierMem()); dq::ecrire(dossierMem() + "/memoire.txt", o.data(), o.size()); }

  // ---- bibliothèque (fil à part)
  void publier(std::vector<std::shared_ptr<bib::Morceau>>& v) { auto n = bib::classer(v); std::lock_guard<Verrou> l(mb); nouvelle = n; }
  static std::string racineDe(const bib::Lieux& l, const std::string& p) { for (auto& m : l.musique) if (p.compare(0, m.size() + 1, m + "/") == 0) return m; return ""; }
  void scruter() {
    if (!scanner.exchange(false)) return;
    enScan = true; etape = 1; scanN = 0; std::string fi = dossierMem() + "/bibliotheque.idx"; std::vector<uint8_t> d; std::vector<std::shared_ptr<bib::Morceau>> anc; if (dq::lireTout(fi, d, 30000000)) anc = bib::lireIndex(d, rac); d.clear(); d.shrink_to_fit();
    bool ouverte = !anc.empty(); if (ouverte) { auto c = std::vector<std::shared_ptr<bib::Morceau>>(); for (auto& m : anc) c.push_back(std::make_shared<bib::Morceau>(*m)); publier(c); }
    bib::Lieux ici = bib::lieux(plug); { std::lock_guard<Verrou> l(mb); lieuxN = ici; lieuxNeufs = true; }
    std::unordered_map<std::string, std::shared_ptr<bib::Morceau>> par; for (auto& m : anc) par[m->chemin] = m; std::vector<std::shared_ptr<bib::Morceau>> v; size_t neufs = 0, publies = 0; double dv = 0; (void)dv;
    std::vector<uint32_t> rej, rejN; { std::vector<uint8_t> q; if (dq::lireTout(dossierMem() + "/ecartes.idx", q, 4000000)) { rej.resize(q.size() / 4); memcpy(rej.data(), q.data(), rej.size() * 4); std::sort(rej.begin(), rej.end()); } }
    // d'abord les dossiers Musique et l'album livré, puis tout le reste des disques, sans les banques de sons
    for (int tour = 0; tour < 2; tour++) {
      std::vector<std::pair<std::string, int>> pi; auto& rac_ = tour ? ici.disques : ici.musique; for (auto i = rac_.rbegin(); i != rac_.rend(); ++i) pi.push_back({*i, 0});
      while (!pi.empty() && !stop && v.size() < bib::MAX_MORCEAUX && rejN.size() < 60000) { auto x = pi.back(); pi.pop_back(); auto l = dq::lister(x.first); std::sort(l.begin(), l.end(), [](const dq::Entree& a, const dq::Entree& c) { return a.nom < c.nom; });
        for (auto i = l.rbegin(); i != l.rend(); ++i) if (i->dossier && x.second < 10) { std::string p = x.first + "/" + i->nom; if (tour && (bib::ecarte(i->nom) || std::find(ici.musique.begin(), ici.musique.end(), p) != ici.musique.end())) continue; pi.push_back({p, x.second + 1}); }
        for (auto& e : l) { if (stop || v.size() >= bib::MAX_MORCEAUX) break; if (e.dossier || !dq::audio(e.nom)) continue; std::string p = x.first + "/" + e.nom; dq::Info i; if (!dq::info(p, i)) continue; auto a = par.find(p); if (a != par.end() && a->second->taille == i.taille && a->second->date == i.date) { v.push_back(a->second); scanN = (int)v.size(); continue; }
          uint32_t h = dq::empreinte(p + "|" + std::to_string((long long)i.taille)); if (tour && std::binary_search(rej.begin(), rej.end(), h)) { rejN.push_back(h); continue; }
          auto m = std::make_shared<bib::Morceau>(bib::decrire(p, i, racineDe(ici, p))); std::string ex = dq::extension(p); if (tour && m->dur < (ex == "mp3" ? 40.f : 60.f)) { rejN.push_back(h); continue; } bib::finir(*m); v.push_back(m); neufs++; scanN = (int)v.size(); }
        if (!ouverte && v.size() >= publies + 300) { publies = v.size(); auto c = std::vector<std::shared_ptr<bib::Morceau>>(); for (auto& m : v) c.push_back(std::make_shared<bib::Morceau>(*m)); publier(c); } }
      if (!tour && !ouverte && !v.empty() && !stop) { publies = v.size(); auto c = std::vector<std::shared_ptr<bib::Morceau>>(); for (auto& m : v) c.push_back(std::make_shared<bib::Morceau>(*m)); publier(c); }
    }
    if (!stop && rejN.size() != rej.size()) { dq::creer(dossierMem()); dq::ecrire(dossierMem() + "/ecartes.idx", rejN.data(), rejN.size() * 4); }
    if (stop) { enScan = false; return; }
    if (neufs || v.size() != anc.size() || !ouverte) { publier(v); std::string o = bib::ecrireIndex(v, rac); if (!v.empty()) { dq::creer(dossierMem()); dq::ecrire(fi, o.data(), o.size()); } }
    // pochettes
    etape = 2; pocN = 0; bib::B bb = bib::classer(v); std::unordered_map<uint32_t, int> nv; std::vector<uint32_t> sans; int n = poc.completer(*bb, nv, sans, stop, [this](int k, bool m) { pocN = k; if (m) rechargeAp = true; }, premierAl.load());
    etape = n > 0 ? 3 : n < 0 ? 4 : 0; pocN = n; enScan = false; if (n > 0) rechargePoc = true;
  }

  // ---- pages de la molette
  Page& haut() { return pile.back(); }
  void ouvrir(Page p) { pile.push_back(std::move(p)); borner(); defil = 0; sale = true; }
  void retour() { if (pile.size() > 1) pile.pop_back(); defil = 0; sale = true; }
  void borner() { Page& p = haut(); p.sel = std::max(0, std::min(p.n - 1, p.sel)); if (p.sel < p.haut) p.haut = p.sel; if (p.sel > p.haut + 7) p.haut = p.sel - 7; p.haut = std::max(0, std::min(p.haut, p.n - 8)); }
  void accueil() { pile.clear(); Page p; p.titre = "Molette"; p.type = eDivise; p.n = 9; p.it = [this](int i) { Item x; static const char* N[] = {"Musique", "Dossiers", "Rechercher", "Favoris", "Lecture aléatoire", "Égaliseur", "À l’écoute", "White Ritual", "Apparence"}; x.l = tr(N[i]); if (i == 8) { std::string k = nomSkin(pas(SKN)); x.r = k.substr(0, k.find(" ")); } if (i == 5) x.r = nomEq(pas(EQP)); x.go = [this, i] { switch (i) { case 0: musique(); break; case 1: dossiers(""); break; case 2: { Page q; q.type = eCherche; q.titre = tr("Rechercher"); ouvrir(q); chercher(); } break; case 3: chansons(tr("Favoris"), listeFavoris(), tr("Touche l’étoile d’un morceau pour le garder ici.")); break; case 4: if (!b->morceaux.empty()) { ecrire(ALE, 1); lancer(b->morceaux, -1); lecture(); } break; case 5: egaliseur(); break; case 6: lecture(); break; case 8: apparences(); break; default: { int k = albumWR(); if (k >= 0) album(b, k); } } }; return x; }; pile.push_back(p); }
  int albumWR() const { std::string d = lx.plugin + "/Content/Album/"; for (size_t i = 0; i < b->albums.size(); i++) if (b->albums[i].m[0]->chemin.compare(0, d.size(), d) == 0) return (int)i; return -1; }
  void musique() { Page p; p.titre = tr("Musique"); p.type = eDivise; p.n = 7; p.it = [this](int i) { Item x; static const char* N[] = {"Artistes", "Albums", "Morceaux", "Genres", "Ajouts récents", "Les plus écoutés", "File d’attente"}; x.l = tr(N[i]); if (i < 4) x.r = std::to_string(i == 0 ? b->artistes.size() : i == 1 ? b->albums.size() : i == 2 ? b->morceaux.size() : b->genres.size()); x.go = [this, i] { switch (i) { case 0: artistes(tr("Artistes")); break; case 1: { std::vector<int> v; for (size_t k = 0; k < b->albums.size(); k++) v.push_back((int)k); albums(tr("Albums"), v); } break; case 2: chansons(tr("Morceaux"), b->morceaux); break; case 3: genres(); break; case 4: chansons(tr("Ajouts récents"), recents()); break; case 5: chansons(tr("Les plus écoutés"), ecoutees(), tr("Rien pour l’instant : écoute quelques morceaux.")); break; default: attente(); } }; return x; }; ouvrir(p); }
  void artistes(const std::string& t) { auto B = b; Page p; p.titre = t; p.vide = tr("Aucun artiste"); p.n = (int)B->artistes.size(); p.it = [this, B](int i) { Item x; auto& a = B->artistes[(size_t)i]; x.l = a.nom; x.r = nb(a.al.size(), "album"); x.go = [this, B, i] { auto& g = B->artistes[(size_t)i]; if (g.al.size() == 1) album(B, g.al[0]); else albums(g.nom, g.al); }; return x; }; ouvrir(p); }
  void genres() { auto B = b; Page p; p.titre = tr("Genres"); p.vide = tr("Aucun genre"); p.n = (int)B->genres.size(); p.it = [this, B](int i) { Item x; auto& a = B->genres[(size_t)i]; x.l = a.nom; x.r = nb(a.m.size(), "morceau"); x.go = [this, B, i] { albums(B->genres[(size_t)i].nom, B->genres[(size_t)i].al); }; return x; }; ouvrir(p); }
  void albums(const std::string& t, const std::vector<int>& v) { auto B = b; Page p; p.titre = t; p.type = eAlbums; p.vide = tr("Aucun album"); p.n = (int)v.size(); p.it = [this, B, v](int i) { Item x; auto& a = B->albums[(size_t)v[(size_t)i]]; x.l = a.titre; x.r = a.artiste; x.cov = poc.pour(a.cle); int k = v[(size_t)i]; x.go = [this, B, k] { album(B, k); }; return x; }; ouvrir(p); }
  void album(bib::B B, int k) { chansons(B->albums[(size_t)k].titre, B->albums[(size_t)k].m); }
  void chansons(const std::string& t, const std::vector<M>& v, const std::string& vide = tr("Aucun morceau")) { Page p; p.titre = t; p.vide = vide; p.chansons = v; p.n = (int)v.size(); auto L = std::make_shared<std::vector<M>>(v); p.it = [this, L](int i) { Item x; x.m = (*L)[(size_t)i]; x.l = x.m->titre; x.r = duree(x.m->dur); x.go = [this, L, i] { lancer(*L, i); lecture(); }; return x; }; ouvrir(p); }
  void attente() { Page p; p.titre = tr("File d’attente"); p.vide = tr("La file est vide"); p.n = (int)ordre.size(); p.sel = std::max(0, ici); p.it = [this](int i) { Item x; if (i >= (int)ordre.size()) return x; x.m = file[(size_t)ordre[(size_t)i]]; x.l = x.m->titre; x.r = x.m->artiste; x.go = [this, i] { ici = i; demarrer(0); lecture(); }; return x; }; ouvrir(p); }
  static const char* nomSkin(int i) { static const char* N[] = {"Nocturne · 2026", "Craie · 2001 blanc", "Craie · 2001 glacier", "Craie · 2001 ivoire", "Braise · 2003 blanc", "Braise · 2003 noir", "Nacre · 2005 blanc", "Nacre · 2005 noir", "Nacre · 2005 rouge", "Nacre · 2005 ciel", "Graphite · 2007", "Graphite · 2007 argent", "Graphite · 2007 bleu", "Graphite · 2007 bordeaux", "Graphite · 2007 vert", "Métal brossé"}; return tr(N[i & 15]); }
  std::string fSkin() const { return dossierMem() + "/apparence.txt"; }
  int skVu = -1;
  void habiller() { int k = pas(SKN); if (k == skVu) return; bool neuf = skVu >= 0; skVu = k; ecrireP(FAM, !k ? 0 : k >= 1 && k <= 5 ? 2 : 1); ecrire(LCD, k >= 1 && k <= 5 ? 1 : 0); if (k >= 1 && k <= 14) ecrireP(SKF, k - 1); if (neuf) { std::string s = std::to_string(k); dq::creer(dossierMem()); dq::ecrire(fSkin(), s.data(), s.size()); } sale = true; }
  void apparences() { Page p; p.titre = tr("Apparence"); p.n = 16; p.sel = pas(SKN); p.it = [this](int i) { Item x; x.l = nomSkin(i); x.r = pas(SKN) == i ? tr("actif") : ""; x.go = [this, i] { ecrireP(SKN, i); }; return x; }; ouvrir(p); }
  void egaliseur() { Page p; p.titre = tr("Égaliseur"); p.n = 9; p.sel = pas(EQP); p.it = [this](int i) { Item x; x.l = nomEq(i); x.r = pas(EQP) == i ? tr("actif") : ""; x.go = [this, i] { eqPreset(i); sale = true; }; return x; }; ouvrir(p); }
  void dossiers(const std::string& d) {
    Page p; p.titre = d.empty() ? tr("Dossiers") : dq::composer(dq::base(d)); p.vide = tr("Rien à écouter ici"); auto v = std::make_shared<std::vector<dq::Entree>>();
    if (d.empty()) for (auto& x : lx.disques) v->push_back({x, true}); else { for (auto& e : dq::lister(d)) if (e.dossier || dq::audio(e.nom)) v->push_back(e); std::vector<std::pair<std::string, size_t>> k; for (size_t i = 0; i < v->size(); i++) k.push_back({((*v)[i].dossier ? "0" : "1") + dq::plier(dq::composer((*v)[i].nom)), i}); std::sort(k.begin(), k.end()); auto w = std::make_shared<std::vector<dq::Entree>>(); for (auto& x : k) w->push_back((*v)[x.second]); v = w; }
    p.n = (int)v->size(); p.it = [this, v, d](int i) { Item x; auto& e = (*v)[(size_t)i]; std::string c = d.empty() ? e.nom : d + "/" + e.nom; x.l = dq::composer(tags::latin((const uint8_t*)dq::base(e.nom).data(), dq::base(e.nom).size())); if (d.empty()) x.l = i == 0 ? tr("Disque de Molette") : x.l; x.r = e.dossier ? std::string(tr("dossier")) : dq::extension(e.nom); if (e.dossier) x.go = [this, c] { dossiers(c); }; else x.go = [this, v, d, i] { std::vector<M> l; int k = 0; for (size_t j = 0; j < v->size(); j++) if (!(*v)[j].dossier && l.size() < 400) { if ((int)j == i) k = (int)l.size(); auto m = std::make_shared<bib::Morceau>(); m->chemin = d + "/" + (*v)[j].nom; m->titre = dq::composer((*v)[j].nom); m->artiste = m->album = dq::composer(dq::base(d)); m->dur = -1; if (auto q = connu(m->chemin)) l.push_back(q); else l.push_back(m); } if (k < (int)l.size() && l[(size_t)k]->dur < 0) l[(size_t)k] = complet(l[(size_t)k]); lancer(l, k); lecture(); }; return x; };
    ouvrir(p);
  }
  M connu(const std::string& c) { for (auto& m : b->morceaux) if (m->chemin == c) return m; return nullptr; }
  M complet(const M& m) { dq::Info i; dq::info(m->chemin, i); auto x = std::make_shared<bib::Morceau>(bib::decrire(m->chemin, i)); bib::finir(*x); return x; }
  void lecture() { if (!courant) return; if (haut().type != eLecture) { Page p; p.type = eLecture; p.titre = tr("À l’écoute"); ouvrir(p); } sale = salePL = true; ecrire(MOD, 0); }
  std::vector<M> listeFavoris() { std::vector<M> v; for (auto& m : b->morceaux) if (favoris.count(cle(m))) v.push_back(m); return v; }
  std::vector<M> recents() { std::vector<M> v = b->morceaux; std::stable_sort(v.begin(), v.end(), [](const M& x, const M& y) { return x->date > y->date; }); if (v.size() > 200) v.resize(200); return v; }
  std::vector<M> ecoutees() { std::vector<std::pair<int, M>> v; for (auto& m : b->morceaux) { auto i = ecoutes.find(cle(m)); if (i != ecoutes.end()) v.push_back({i->second, m}); } std::stable_sort(v.begin(), v.end(), [](const std::pair<int, M>& x, const std::pair<int, M>& y) { return x.first > y.first; }); std::vector<M> o; for (auto& x : v) if (o.size() < 100) o.push_back(x.second); return o; }
  void chercher() { trouve.clear(); trSel = 0; std::string q = dq::plier(dq::nu(cherche)); if (!q.empty()) for (int pass = 0; pass < 2; pass++) for (auto& m : b->morceaux) { bool deb = m->tri.compare(0, q.size(), q) == 0; if ((pass == 0) != deb || trouve.size() >= 60) continue; if (deb || dq::plier(m->titre).find(q) != std::string::npos || dq::plier(m->artiste).find(q) != std::string::npos || dq::plier(m->album).find(q) != std::string::npos) trouve.push_back(m); } sale = true; }

  // ---- file et lecture
  uint32_t hasard() { alea ^= alea << 13; alea ^= alea >> 17; alea ^= alea << 5; return alea; }
  void melanger(int d) { ordre.resize(file.size()); for (size_t i = 0; i < ordre.size(); i++) ordre[i] = (int)i; if (val[ALE] > .5f) { alea ^= (uint32_t)(t * 1000) * 2654435761u | 1; for (size_t i = ordre.size(); i > 1; i--) std::swap(ordre[i - 1], ordre[hasard() % i]); if (d >= 0) { for (size_t i = 0; i < ordre.size(); i++) if (ordre[i] == d) std::swap(ordre[0], ordre[i]); ici = 0; } else ici = 0; } else ici = std::max(0, d); }
  void lancer(const std::vector<M>& v, int i) { if (v.empty()) return; file = v; if (file.size() > bib::MAX_MORCEAUX) file.resize(bib::MAX_MORCEAUX); melanger(i); demarrer(0); marche(true); }
  void marche(bool j) { if (j && !courant) { if (!ordre.empty()) demarrer(0); else if (!b->morceaux.empty()) { lancer(b->morceaux, val[ALE] > .5f ? -1 : 0); return; } else j = false; } if (j && attendFin && finFlux) { ici = std::max(0, ici); demarrer(0); } joue = j; ecrire(JOU, j); sale = true; }
  bool ouvrirFlux(int i, double s) { M& m = file[(size_t)ordre[(size_t)i]]; if (m->dur < 0) m = complet(m); flux.reset(new dec::Flux); if (!flux->ouvrir(m->chemin, m->dur)) { flux.reset(); return false; } if (s > 0) flux->aller(s); return true; }
  void demarrer(double s) { if (ici < 0 || ici >= (int)ordre.size()) return; finFlux = true; attendFin = false; int essais = 0; while (!ouvrirFlux(ici, s)) { s = 0; if (++essais > 20 || ici + 1 >= (int)ordre.size()) { arreter(); alerte(tr("Fichier illisible")); return; } ici++; } finFlux = false; marques.clear(); uint32_t w = wr.load(); videA = w; videG.fetch_add(1); marques.push_back({w, file[(size_t)ordre[(size_t)ici]], s, ici}); nouveau(marques.front()); }
  void arreter() { flux.reset(); finFlux = true; attendFin = false; marques.clear(); videA = wr.load(); videG.fetch_add(1); joue = false; ecrire(JOU, 0); }
  void alerte(const std::string& s) { ecrireT(LST, s); }
  void nouveau(const Marque& m) { bool autre = courant != m.m; courant = m.m; premierAl = courant->cleAlbum; t0Cour = m.t0; pCour = m.p; ici = m.i; if (autre) { ecoutes[cle(courant)]++; tSauve = t + 4; tempoVide = true; } defil = 0; sale = salePL = saleB = true; if (courant->al >= 0 && t - tFlow > 8 && t - tFpo > 8 && val[FCA] < .5f && courant->al < (int)b->albums.size() && b->albums[(size_t)courant->al].cle == courant->cleAlbum) { flowI = courant->al; saleF = true; } }
  double position() const { if (!courant) return 0; double p = t0Cour + (double)(int32_t)(rd.load() - pCour) / 44100.; if (videVuTic()) p = t0Cour; return std::max(0., p); }
  std::atomic<int> videFait{0}; bool videVuTic() const { return videFait.load() != videG.load(); }
  double dureeC() const { return courant ? (flux && marques.empty() && flux->dur() > 0 ? flux->dur() : courant->dur) : 0; }
  int voisin(int d, bool force) { if (ordre.empty()) return -1; int r = pas(REP); if (r == 2 && !force) return ici; int i = (marques.empty() ? ici : marques.back().i) + d; if (i >= (int)ordre.size()) return r == 1 || (force && r) ? 0 : -1; if (i < 0) return r ? (int)ordre.size() - 1 : 0; return i; }
  void suivant() { marques.clear(); int i = voisin(1, true); if (i < 0) { arreter(); if (!ordre.empty()) { ici = 0; courant = file[(size_t)ordre[0]]; t0Cour = 0; attendFin = true; } sale = salePL = true; return; } ici = i; demarrer(0); }
  void precedent() { if (position() > 3) { chercherT(0); return; } marques.clear(); int i = voisin(-1, true); if (i >= 0) { ici = i; demarrer(0); } }
  void chercherT(double s) { if (!courant) return; if (ordre.empty()) return; s = std::max(0., std::min(s, std::max(0., (double)courant->dur - .5))); bool memeFlux = flux && marques.empty(); if (memeFlux && flux->aller(s)) { finFlux = false; uint32_t w = wr.load(); videA = w; videG.fetch_add(1); t0Cour = s; pCour = w; marques.clear(); } else { int k = ici; marques.clear(); ici = k; demarrer(s); } salePL = true; }
  // remplit la réserve ; renvoie faux quand il n'y a rien à faire
  bool nourrir() {
    if (finFlux || !flux) return false; uint32_t w = wr.load(std::memory_order_relaxed), plein = w - rd.load(std::memory_order_acquire); if (plein > RES - 2048 - 64) return false;
    size_t n = flux->lire(bloc.data(), 2048); tempo.pousse(bloc.data(), n);
    for (size_t i = 0; i < n; i++) { uint32_t k = (w + (uint32_t)i) & (RES - 1); float l = bloc[2 * i], r = bloc[2 * i + 1]; res[2 * k] = std::isfinite(l) ? l : 0; res[2 * k + 1] = std::isfinite(r) ? r : 0; }
    wr.store(w + (uint32_t)n, std::memory_order_release);
    if (!n) { bool fin = pas(VEI) == 4; int i = fin ? -1 : voisin(1, false); int k = 0; while (i >= 0 && k++ < 20 && !ouvrirFlux(i, 0)) { i = i + 1 < (int)ordre.size() ? i + 1 : -1; } if (i < 0 || k > 20) { finFlux = true; attendFin = true; } else marques.push_back({wr.load(), file[(size_t)ordre[(size_t)i]], 0, i}); }
    return true;
  }

  // ---- fil audio
  void eqCoef() { float mx = 0; bool ch = false; for (int i = 0; i < 5; i++) { float v = val[EQ + i]; if (v != eqv[i]) { eqv[i] = v; ch = true; } mx = std::max(mx, (v - .5f) * 24); } if (!ch) return; eqActif = false; pre = powf(10, -mx * .7f / 20); static const float F[] = {60, 250, 1000, 4000, 12000}; for (int i = 0; i < 5; i++) { float d = (eqv[i] - .5f) * 24; if (fabsf(d) > .1f) eqActif = true; float A = powf(10, d / 40), w = 2 * (float)M_PI * F[i] / 44100, c = cosf(w), s = sinf(w); float a0; float* q = co[i]; if (i == 1 || i == 2 || i == 3) { float al = s / 1.8f; a0 = 1 + al / A; q[0] = (1 + al * A) / a0; q[1] = -2 * c / a0; q[2] = (1 - al * A) / a0; q[3] = q[1]; q[4] = (1 - al / A) / a0; } else { float al = s / 1.414f, k = 2 * sqrtf(A) * al, z = i ? -1.f : 1.f; a0 = (A + 1) + z * (A - 1) * c + k; q[0] = A * ((A + 1) - z * (A - 1) * c + k) / a0; q[1] = z * 2 * A * ((A - 1) - z * (A + 1) * c) / a0; q[2] = A * ((A + 1) - z * (A - 1) * c - k) / a0; q[3] = -z * 2 * ((A - 1) + z * (A + 1) * c) / a0; q[4] = ((A + 1) + z * (A - 1) * c - k) / a0; } } }
  void audio(float* L, float* R, int n, bool mpcJoue) {
    if (mpcJoue != jouaitMpc) { jouaitMpc = mpcJoue; transp = ((transp.load() >> 1) + 1) << 1 | (mpcJoue ? 1 : 0); }
    eqCoef(); int vg = videG.load(std::memory_order_acquire); uint32_t r = rd.load(std::memory_order_relaxed); bool j = joue.load(); float cible = val[VOL]; cible *= cible; double vit = .5 + val[VIT]; if (fabs(vit - 1) < .005) vit = 1; float cr = 0; uint32_t ep = ecouteP.load(std::memory_order_relaxed);
    for (int i = 0; i < n; i++) {
      bool vide = videVu != vg; uint32_t w = wr.load(std::memory_order_acquire); int32_t dispo = (int32_t)(w - r);
      if (vide && (g <= 0 || dispo < 4)) { videVu = vg; r = videA.load(); frac = 0; g = 0; vide = false; dispo = (int32_t)(w - r); videFait = vg; }
      bool on = j && !vide && dispo >= 4; g += on ? .004f : -.004f; g = g > 1 ? 1 : g < 0 ? 0 : g; preC += (pre - preC) * .002f; float l = 0, d = 0;
      if (g > 0 && dispo >= 4) {
        uint32_t k = r & (RES - 1);
        if (vit == 1 && frac == 0) { l = res[2 * k]; d = res[2 * k + 1]; r++; }
        else { uint32_t a = (r - 1) & (RES - 1), b1 = (r + 1) & (RES - 1), c1 = (r + 2) & (RES - 1); float x = (float)frac; auto H = [x](float p0, float p1, float p2, float p3) { float c0 = p1, c1 = .5f * (p2 - p0), c2 = p0 - 2.5f * p1 + 2 * p2 - .5f * p3, c3 = .5f * (p3 - p0) + 1.5f * (p1 - p2); return ((c3 * x + c2) * x + c1) * x + c0; }; l = H(res[2 * a], res[2 * k], res[2 * b1], res[2 * c1]); d = H(res[2 * a + 1], res[2 * k + 1], res[2 * b1 + 1], res[2 * c1 + 1]); frac += vit; if (vit == 1) frac = 1; int e = (int)frac; frac -= e; r += (uint32_t)e; }
        if (eqActif) { l *= preC; d *= preC; for (int q = 0; q < 5; q++) { float* z = ez[q]; const float* c = co[q]; float y = c[0] * l + z[0]; z[0] = c[1] * l - c[3] * y + z[1]; z[1] = c[2] * l - c[4] * y; l = y; y = c[0] * d + z[2]; z[2] = c[1] * d - c[3] * y + z[3]; z[3] = c[2] * d - c[4] * y; d = y; } }
        l *= g; d *= g;
      }
      L[i] = l; R[i] = d;
    }
    // l'étage DJ passe avant le volume ; un genou doux évite toute saturation
    etage.rend(L, R, n); auto genou = [](float x) { float a = fabsf(x); if (a <= .9f) return x; a = .9f + .1f * (1 - 1 / (1 + (a - .9f) * 10)); return x < 0 ? -a : a; };
    for (int i = 0; i < n; i++) { float l = genou(L[i]), d = genou(R[i]), m = (l + d) * .5f; if (i & 1) { ecoute[ep & 2047].store(m, std::memory_order_relaxed); ep++; } float am = fabsf(m); if (am > cr) cr = am; vol += (cible - vol) * .002f; L[i] = l * vol; R[i] = d * vol; }
    rd.store(r, std::memory_order_release); ecouteP.store(ep, std::memory_order_relaxed); hal = cr;
  }
  // pads : banques A et B = effets tenus, C = 16 départs dans le morceau, D = commandes du lecteur
  void note(int n) { noteOn(n); }
  void noteOn(int n) { if (val[PAD] < .5f) return; int k = ((n - 36) % 64 + 64) % 64; padVu = k >> 4; if (k < 32) etage.appui(k); else padNote = k; }
  void noteOff(int n) { int k = ((n - 36) % 64 + 64) % 64; if (k < 32) etage.lache(k); }
  void pression(int n, float v) { etage.pression(n < 0 ? -1 : ((n - 36) % 64 + 64) % 64, v); }
  dj::Etage etage; dj::Tempo tempo; float bpmA = 0, bpmT = 0; double tTap = -9; int nTap = 0; double tap0 = 0; std::atomic<int> padVu{-1}; int banqueVue = -1, celE = -1; bool fxNeuf = false; double tFco = -9; std::atomic<bool> tempoVide{true};
  void padCommande(int k) {
    if (k < 16) { if (courant && courant->dur > 1) { chercherT(courant->dur * k / 16.); if (!joue) marche(true); } return; }
    switch (k - 16) {
      case 0: marche(!joue); break; case 1: marche(false); if (courant) chercherT(0); break; case 2: precedent(); break; case 3: suivant(); break;
      case 4: chercherT(std::max(0., position() - 10)); break; case 5: chercherT(position() + 10); break; case 6: commande(cAle); break; case 7: commande(cRep); break;
      case 8: commande(cMenu); break; case 9: defiler(-1); break; case 10: defiler(1); break; case 11: valider(); break;
      case 12: ecrire(VOL, std::max(0.f, val[VOL] - .05f)); break; case 13: ecrire(VOL, std::min(1.f, val[VOL] + .05f)); break; case 14: commande(cFav); break; case 15: taper(); break;
    }
  }
  void taper() { if (t - tTap > 2) { nTap = 0; tap0 = t; } else nTap++; tTap = t; if (nTap >= 2) { bpmT = (float)std::max(50., std::min(220., 60. * nTap / (t - tap0))); } montrerBpm(); }
  void montrerBpm() { float v = bpmT > 0 ? bpmT : bpmA > 0 ? bpmA : 120; etage.bpm = v; char x[24]; snprintf(x, sizeof x, "%d BPM", (int)lroundf(v)); ecrireT(FXP, bpmT > 0 || bpmA > 0 ? x : "120 BPM ?"); }
  void doigtPads() { // l'écran : la rangée du bas est celle des pads 1 à 4
    float x = val[FXX], y = val[FXY]; int c = x < 1e-4f && y < 1e-4f ? -1 : std::min(3, (int)(y * 4)) * 4 + std::min(3, (int)(x * 4)); if (c == celE) return; int bq = pas(FXB); celE = c;
    if (bq < 2) { bool vr = val[FXV] > .5f; if (c < 0 || !vr) etage.touchesE = c < 0 ? 0u : 1u << (bq * 16 + c); else etage.touchesE = 1u << (bq * 16 + c); } else if (c >= 0) { padCommande((bq - 2) * 16 + c); flash = c; tFlash = t; }
  }
  int flash = -1; double tFlash = -9, tBref = -1;
  void ticPads() {
    etage.intensite = val[FXI].load(); etage.dosage = val[FXM].load(); etage.temps = pas(FXT); etage.verrou = val[FXV] > .5f; int v = padVu.exchange(-1); if (v >= 0 && v != pas(FXB)) ecrireP(FXB, v);
    if (fxNeuf) { fxNeuf = false; if (tapXY[1].exchange(false) && celE < 0 && val[FXX] < 1e-4f && val[FXY] < 1e-4f) { val[FXX] = dernX[1].load(); val[FXY] = dernY[1].load(); doigtPads(); val[FXX] = 0; val[FXY] = 0; if (pas(FXB) < 2) tBref = t + .12; else doigtPads(); } else doigtPads(); }
    if (tBref > 0 && t > tBref) { tBref = -1; doigtPads(); }
    int pn = padNote.exchange(-1); if (pn >= 32) { padCommande(pn - 32); flash = pn & 15; tFlash = t; }
    int bq = pas(FXB); if (bq != banqueVue) { banqueVue = bq; static const char* D[] = {"Lecture / pause", "Stop", "Précédent", "Suivant", "Recule 10 s", "Avance 10 s", "Aléatoire", "Répéter", "Menu", "Haut", "Bas", "Choisir", "Volume moins", "Volume plus", "Favori", "Tap tempo"}; for (int i = 0; i < 16; i++) { ecrireT(FXN + i, bq < 2 ? tr(dj::FX[bq * 16 + i].nom) : bq == 2 ? std::string(tr("Départ ")) + std::to_string(i + 1) : tr(D[i])); ecrireT(FXS + i, bq < 2 ? dj::FX[bq * 16 + i].src : bq == 2 && courant && courant->dur > 0 ? duree(courant->dur * i / 16.) : ""); } }
    uint32_t a = etage.allumes; for (int i = 0; i < 16; i++) ecrire(FXA + i, bq < 2 ? (float)(a >> (bq * 16 + i) & 1) : i == flash && t - tFlash < .18 ? 1.f : 0.f);
    if (tempoVide.exchange(false)) { tempo.vider(); bpmA = bpmT = 0; montrerBpm(); banqueVue = -1; } if (tempo.pret()) { float q = tempo.calcule(); if (q > 0) bpmA = q; montrerBpm(); }
    if (tFco > 0 && t - tFco > .15) { tFco = -9; ecrire(FCO, 0); ecrire(FTA, 0); }
  }
  // une grande pochette : rang complet, rang dans sa planche, numéro de planche (2 = rien)
  void grande(int p, int f) { ecrireP(p, f); ecrireP(p + 1, f % bib::PAR); ecrireP(p + 2, f < bib::CADRES ? f / bib::PAR : 2); }
  void apercu(int p0, int act, uint32_t cle, int f) { const bib::Apercu* q = poc.apercu(cle, f); if (q) for (int i = 0; i < 256; i++) { ecrireP(p0 + i, q->c[i]); ecrireP(p0 + 256 + i, q->m[i]); } ecrire(act, q ? 1 : 0); }

  // ---- gestes
  void defiler(int d) {
    if (!d) return; Page& p = haut(); defil = 0;
    if (p.type == eLecture) { if (val[MOD] > .5f) { double c = seekV >= 0 ? seekV : position(); seekV = (float)std::max(0., std::min(c + d * 5., std::max(0., (double)courant->dur - 1))); tSeek = t; ecrire(POS, courant->dur > 0 ? seekV / courant->dur : 0); ecrireT(T0, duree(seekV)); ecrireT(T1, "-" + duree(courant->dur - seekV)); } else { ecrire(VOL, std::max(0.f, std::min(1.f, val[VOL] + (float)d * .02f))); } return; }
    if (p.type == eCherche) { trSel = std::max(0, std::min((int)trouve.size() - 1, trSel + d)); sale = true; return; }
    p.sel += d; borner(); sale = true;
  }
  // ---- l'anneau tactile : 24 crans par tour, comme la molette de la MPC ; un toucher bref est un clic
  struct Cran { int p; int prec = 50; double t = -9; }; Cran crans[4] = {{DEF}, {FNO}, {BNO}, {CRV}};
  bool xyNeuf = false, doigt = false, xyBouge = false, xyClic = false, relVu = false; double xyT0 = 0, xyT = 0, tCranR = 0; float ang = 0, ang0 = 0, xyAcc = 0, xP = .5f;
  static float ecart(float a, float b) { float d = a - b; while (d > (float)M_PI) d -= 2 * (float)M_PI; while (d < -(float)M_PI) d += 2 * (float)M_PI; return d; }
  void anneau() {
    float x = val[MX], y = val[MY];
    // la grosse molette, quand l'anneau a la main : petits pas en X, Y au repos
    if (!doigt && y < 1e-4f && fabsf(x - xP) > 1e-5f && fabsf(x - xP) < .06f) { int d = x > xP ? 1 : -1; xP = .5f; ecrire(MX, .5f); defiler(d); return; }
    if ((x < 1e-4f && y < 1e-4f) || (fabsf(x - .5f) < 1e-5f && fabsf(y - .5f) < 1e-5f)) { if (doigt) { relVu = true; doigt = false; ecrireP(DOI, 24); if (!xyBouge && !xyClic) clicAnneau(); } xP = .5f; ecrire(MX, .5f); ecrire(MY, 0); return; }
    if (!doigt && y < 1e-4f) return;
    float dx = x - .5f, dy = y - .5f, r = sqrtf(dx * dx + dy * dy), a = atan2f(dx, dy); xyT = t;
    if (!doigt) { doigt = true; xyBouge = xyClic = false; xyT0 = t; ang = ang0 = a; xyAcc = 0; reflet(); return; }
    if (r < .1f) { ang = a; return; }
    float d = ecart(a, ang); ang = a; if (fabsf(d) > 2.2f) return; if (!xyBouge) { if (fabsf(ecart(a, ang0)) < .12f) return; xyBouge = true; }
    xyAcc += d * 24 / (2 * (float)M_PI); reflet(); int k = (int)(xyAcc + (xyAcc > 0 ? .25f : -.25f)); if (!k) return; xyAcc -= (float)k;
    double v = fabs((double)k) / std::max(.01, t - tCranR); tCranR = t; Page& p = haut(); if (p.type <= eAlbums && p.n > 60 && v > 30) k *= p.n > 400 ? 8 : 4; defiler(k);
  }
  void reflet() { ecrireP(DOI, ((int)lroundf(ang * 24 / (2 * (float)M_PI)) % 24 + 24) % 24); }
  void clicAnneau() { float a = ang0 * 180 / (float)M_PI; if (fabsf(a) < 36) commande(cMenu); else if (fabsf(a) > 144) commande(cPlay); else if (fabsf(a - 90) < 36) commande(cSuiv); else if (fabsf(a + 90) < 36) commande(cPrec); }
  // ---- grosse molette dans les pochettes et la bibliothèque : tourner déplace, appuyer choisit
  int fc = 0;
  void ouvreCarte() { fc = 0; for (size_t i = 0; i < flowM.size(); i++) if (flowM[i] == courant) fc = (int)i; saleF = true; }
  void cranFlow(int d) { if (val[VIS] > .5f) eteindreVis(); if (val[FCA] > .5f) { fc += d; if (fc < 0) { fc = 0; ecrire(FCA, 0); } fc = std::min(fc, std::max(0, (int)flowM.size() - 1)); saleF = true; } else flowA(flowI + d); }
  int zone = -1, cur[5] = {};
  int nZone(int z) const { return z == 0 ? 5 : z == 1 ? (int)b->genres.size() + 1 : z == 2 ? (int)vA.size() + 1 : z == 3 ? (int)vB.size() + 1 : (int)vM.size(); }
  void cranBib(int d) { if (val[VIS] > .5f) eteindreVis(); if (zone < 0) { zone = 0; cur[0] = src; d = 0; } int c = cur[zone] + d; if (c < 0) { if (zone > 0) { zone--; if (zone && src) { zone = 0; cur[0] = src; } c = cur[zone]; } else c = 0; } cur[zone] = std::max(0, std::min(nZone(zone) - 1, c)); voir(); }
  void voir() { int z = zone, c = z < 0 ? 0 : cur[z]; int* h = z == 1 ? &hG : z == 2 ? &hA : z == 3 ? &hB : z == 4 ? &hM : nullptr; int n = z == 4 ? NM : NC; if (h) { if (c < *h) *h = c; if (c >= *h + n) *h = c - n + 1; } for (double& x : tFiltre) x = -9; saleB = true; }
  void choisir(int z, int i) {
    if (i < 0 || i >= nZone(z)) return; zone = z; cur[z] = i;
    if (z == 0) { src = i; hM = cur[4] = 0; if (!i) { selG = selA = selB = hG = hA = hB = 0; cur[1] = cur[2] = cur[3] = 0; } zone = i ? 4 : 1; }
    else if (z == 1) { src = 0; selG = i; selA = selB = hA = hB = hM = 0; cur[0] = cur[2] = cur[3] = cur[4] = 0; zone = 2; }
    else if (z == 2) { src = 0; selA = i; selB = hB = hM = 0; cur[0] = cur[3] = cur[4] = 0; zone = 3; }
    else if (z == 3) { src = 0; selB = i; hM = 0; cur[0] = cur[4] = 0; zone = 4; }
    else lancer(vM, i);
    saleB = true;
  }
  void valider() { Page& p = haut(); if (p.type == eLecture) { ecrire(MOD, val[MOD] > .5f ? 0 : 1); return; } if (p.type == eCherche) { if (trSel < (int)trouve.size()) { auto v = trouve; lancer(v, trSel); lecture(); } return; } if (p.sel < p.n) { auto x = p.it(p.sel); if (x.go) x.go(); } }
  void favori() { if (!courant) return; std::string k = cle(courant); if (favoris.count(k)) favoris.erase(k); else favoris[k] = 1; tSauve = t + 2; ecrire(FAV, favoris.count(k) ? 1 : 0); saleB = true; }
  void eqPreset(int i) { static const float E[8][5] = {{0, 0, 0, 0, 0}, {7, 4, 0, 0, 0}, {0, 0, 0, 4, 6}, {5, 1, -2, 2, 4}, {6, 2, -1, 2, 5}, {-4, -1, 4, 3, 0}, {6, 0, -4, 1, 6}, {-3, 0, 1, 0, -4}}; ecrireP(EQP, i); if (i < 8) for (int k = 0; k < 5; k++) ecrire(EQ + k, E[i][k] / 24 + .5f); sale = true; }
  void commande(int c) {
    if (c == cAlbum) { int k = albumWR(); if (k >= 0) { ecrire(ALE, 0); lancer(b->albums[(size_t)k].m, 0); while (pile.size() > 1) pile.pop_back(); album(b, k); lecture(); } return; }
    if (c == cMenu) retour(); else if (c == cPrec) precedent(); else if (c == cSuiv) suivant(); else if (c == cOk) valider(); else if (c == cPlay) marche(!joue);
    else if (c >= cLig && c < cLig + 8) { Page& p = haut(); int i = c - cLig; if (p.type == eCherche) { if (i < 4 && trHaut() + i < (int)trouve.size()) { trSel = trHaut() + i; valider(); } } else if (p.haut + i < p.n) { p.sel = p.haut + i; valider(); } }
    else if (c == cPlus) { Page& p = haut(); M m = p.type == eCherche && trSel < (int)trouve.size() ? trouve[(size_t)trSel] : p.sel < p.n && p.it ? p.it(p.sel).m : nullptr; if (m) { file.push_back(m); int k = (int)file.size() - 1; int d = std::min((int)ordre.size(), ici + 1); if (ordre.empty()) { ordre.push_back(k); ici = 0; } else ordre.insert(ordre.begin() + d, k); if (!marques.empty()) { marques.clear(); double s = position(); demarrer(s); } ecrireT(CPT, tr("Lu juste après")); tDefil = t + 1.2; } }
    else if (c == cFav) favori(); else if (c == cAle) { ecrire(ALE, val[ALE] > .5f ? 0 : 1); remelanger(); } else if (c == cRep) { ecrireP(REP, (pas(REP) + 1) % 3); }
    else if (c >= cFlow && c < cFlow + 8) { int k = c - cFlow; flowA(flowI + (k < 4 ? k - 4 : k - 3)); } else if (c == cFlowC) { ecrire(FCA, 1); ouvreCarte(); } else if (c == cFerme) ecrire(FCA, 0);
    else if (c >= cCarte && c < cCarte + 8) { int k = c - cCarte + carteH(); if (k < (int)flowM.size()) { lancer(flowM, k); saleF = true; } }
    else if (c >= cG && c < cG + 15 && (c - cG) % 5 < NC) { int z = (c - cG) / 5 + 1; choisir(z, (z == 1 ? hG : z == 2 ? hA : hB) + (c - cG) % 5); }
    else if (c >= cTab && c < cTab + NM) choisir(4, hM + c - cTab); else if (c >= cSrc && c < cSrc + 5) choisir(0, c - cSrc); else if (c == cScan) { if (!enScan) { scanner = true; } }
    if (c < cFlow || c > cSrc) return;
  }
  int trHaut() const { return std::max(0, std::min(trSel - 1, (int)trouve.size() - 4)); }
  int carteH() const { return std::max(0, std::min(fc - 3, (int)flowM.size() - 8)); }
  void remelanger() { if (file.empty()) return; int c = ordre[(size_t)std::max(0, ici)]; bool prep = !marques.empty(); if (prep) marques.clear(); melanger(c); if (val[ALE] <= .5f) ici = c; if (prep && courant) { double s = position(); demarrer(s); } }
  void flowA(int i) { int n = (int)b->albums.size(); i = std::max(0, std::min(n - 1, i)); if (i == flowI) return; flowI = i; ecrire(FCA, 0); saleF = true; }
  // la pochette glisse d'un album à l'autre : la position est continue et suit l'heure, une MPC chargée saute des images mais garde l'allure
  double posX = 0, tPos0 = 0, glX = 0, glV = 0, tGl = 0; bool glisseF = false; int baseVue = -99999; double tRepos = 0;
  void animerFlow(double dt) {
    int n = (int)b->albums.size(); if (!n) { if (baseVue != -1) { baseVue = -1; for (int i = 0; i < 11; i++) ecrireP(CFB + i, 2); ecrireP(CRF, 90); ecrireP(CRF + 1, 90); ecrireP(PHA, 0); } return; }
    if (glisseF && !flDoigt && t - tFlow > .13) { tGl = t; lacher(); }
    double but = glisseF ? glX : (double)flowI; if (fabs(but - posX) > 7) posX = but + (posX > but ? 7 : -7); double e = but - posX, pas_ = e * (1 - exp(-dt * (glisseF ? 22 : 9))), mini = dt * 2.2; if (!glisseF && fabs(pas_) < mini) pas_ = fabs(e) < mini ? e : e > 0 ? mini : -mini; posX += pas_;
    bool arrive = !glisseF && fabs(posX - flowI) < 1e-6; if (!arrive && t - tPos0 < .036) return; if (arrive && tRepos > 0 && baseVue == flowI) return; tPos0 = t;
    if (!arrive && tRepos > 0) { tRepos = 0; ecrire(MZF, 0); }
    int x = arrive ? flowI * 4 : (int)floor(posX * 4 + .5), base = x >> 2; poserFlow(base); ecrireP(PHA, x & 3); if (arrive) { tRepos = t; auto& a = b->albums[(size_t)flowI]; apercu(MF, MZF, a.cle, poc.pour(a.cle)); }
  }
  // le doigt sur les pochettes : on les fait glisser, ou on en touche une
  bool flDoigt = false, flBouge = false, flNeuf = false; float flX0 = 0, flX = 0; double flP0 = 0;
  void doigtFlow() {
    float x = val[FLX], y = val[FLY]; if (x < 1e-4f && y < 1e-4f) { if (flDoigt) { flDoigt = false; if (!flBouge) toucherFlow(flX0); else if (glisseF) lacher(); } else if (tapXY[2]) toucherFlow(dernX[2]); tapXY[2] = false; return; }
    if (x < 1e-4f) return; tapXY[2] = false; if (!flDoigt) { flDoigt = true; flBouge = false; flX0 = flX = x; flP0 = posX; return; } if (!flBouge && fabsf(x - flX0) * 1240 > 14) { flBouge = true; flX0 = x; flP0 = posX; glV = 0; tGl = t; glX = posX; glisseF = true; if (val[VIS] > .5f) eteindreVis(); }
    if (flBouge) { double g = std::max(-.4, std::min((double)b->albums.size() - .6, flP0 + (flX0 - x) * 1240 / 104.)); double h = std::max(.008, t - tGl); if (h < .009 && fabs(g - glX) < 1e-6) return; glV = glV * .5 + (g - glX) / h * .5; tGl = t; bougerFlow(g); }
  }
  void bougerFlow(double g) { glX = g; tFlow = t; int m = std::max(0, std::min((int)b->albums.size() - 1, (int)lround(glX))); if (m != flowI) { flowI = m; ecrire(FCA, 0); saleF = true; } }
  void lacher() { glisseF = false; int n = (int)b->albums.size(); if (!n) return; double v = t - tGl > .12 || fabs(glV) < .8 ? 0 : std::max(-30., std::min(30., glV)); flowA((int)lround(std::max(0., std::min((double)(n - 1), glX + v * .32)))); }
  void toucherFlow(float x) { double r = x * 1240 - 620, a = fabs(r); if (a <= 128) { commande(cFlowC); return; } int k = 1 + std::max(0, std::min(4, (int)((a - 142) / 72))); if (a < 246) k = 1; else k = 1 + std::min(4, (int)ceil((a - 246) / 72)); flowA(flowI + (r > 0 ? k : -k)); }
  void poserFlow(int base) { if (base == baseVue) return; baseVue = base; int n = (int)b->albums.size(); auto f = [&](int k) { return k >= 0 && k < n ? poc.pour(b->albums[(size_t)k].cle) : 90; }; for (int i = 0; i < 11; i++) { int q = f(base + i - 5); if (q < 90) ecrireP(CF + i, q % bib::PAR); ecrireP(CFB + i, q / bib::PAR); } ecrireP(CRF, f(base)); ecrireP(CRF + 1, f(base + 1)); }
  void lettre(int k) { if (haut().type != eCherche) return; if (k < 26) cherche += (char)('A' + k); else if (k == 26) { if (!cherche.empty() && cherche.back() != ' ') cherche += ' '; } else if (k == 27) { if (!cherche.empty()) cherche.pop_back(); } else if (k == 28) cherche.clear(); if (cherche.size() > 24) cherche.pop_back(); chercher(); }

  // ---- la boucle du lecteur
  void tic(double dt) {
    t += dt;
    { bib::B n; { std::lock_guard<Verrou> l(mb); n.swap(nouvelle); if (lieuxNeufs) { lx = lieuxN; lieuxNeufs = false; sale = true; } } if (n) { b = n; if (!courant) { flowI = (int)n->albums.size() / 2; if (albumWR() >= 0) flowI = albumWR(); } flowI = std::min(flowI, std::max(0, (int)n->albums.size() - 1)); if (pile.size() > 1 && haut().type != eLecture && haut().type != eCherche) { if (!haut().n) accueil(); } selG = selA = selB = hG = hA = hB = hM = 0; zone = -1; for (int& x : cur) x = 0; sale = saleB = saleF = true; } }
    if (avaler.exchange(false)) for (int i = 0; i < TX; i++) if (touche[i].exchange(false) && (i == SKN || i == ALE || i == REP || i == SUI || i == PAD || i == EQP)) val[i] = recu[i].load();
    // gestes reçus de l'écran, des Q-Links et de la molette de données
    for (int i = 0; i < TX; i++) if (touche[i].load(std::memory_order_relaxed) && touche[i].exchange(false, std::memory_order_acq_rel)) { float v = recu[i], a = val[i]; if (i != VOL && i != VIT && !(i >= EQ && i < EQ + 5)) val[i] = v; geste(i, v, a); }
    if (cmdVu != cRien && t - tCmd > .11) { cmdVu = cRien; ecrireP(CMD, cRien); }
    if (pas(KEY) != 31 && t - tMenu > .09) ecrireP(KEY, 31);
    for (auto& c : crans) if (pas(c.p) != 50 && t - c.t > .5) { c.prec = 50; ecrireP(c.p, 50); }
    if (xyNeuf) { xyNeuf = false; if (tapXY[0].exchange(false) && !doigt && val[MX] < 1e-4f && val[MY] < 1e-4f) { val[MX] = dernX[0].load(); val[MY] = dernY[0].load(); anneau(); val[MX] = 0; val[MY] = 0; } anneau(); }
    if (flNeuf) { flNeuf = false; doigtFlow(); }
    if (doigt && !xyBouge && !xyClic && !relVu && t - xyT0 > .35) { xyClic = true; clicAnneau(); }
    if (doigt && !relVu && t - xyT > 1.2) { doigt = false; ecrireP(DOI, 24); }
    if (enScan && b->albums.empty() && t > tDefil - .01) saleF = true;
    if (pas(FGL) != 50 && t - tFlow > .5) { flowP = 50; ecrireP(FGL, 50); }
    if (seekV >= 0 && t - tSeek > .18) { double s = seekV; seekV = -1; tPos = t; chercherT(s); }
    habiller(); ticPads();
    int tr = transp.load(); if (tr != transpVu) { bool on = tr & 1; transpVu = tr; if (val[SUI] > .5f) { if (on && !joue) marche(true); else if (!on && joue) marche(false); } }
    // passage au morceau suivant, fin de file
    if (!videVuTic()) { while (!marques.empty() && (int32_t)(rd.load() - marques.front().p) >= 0) { Marque m = marques.front(); marques.pop_front(); bool premier = m.p == pCour && m.m == courant; if (!premier) nouveau(m); } if (attendFin && finFlux && joue && (int32_t)(wr.load() - rd.load()) < 8) { joue = false; ecrire(JOU, 0); if (pas(VEI) == 4) ecrireP(VEI, 0); t0Cour = 0; pCour = rd.load(); flux.reset(); if (!ordre.empty()) { ici = 0; courant = file[(size_t)ordre[0]]; if (courant->dur < 0) courant = file[(size_t)ordre[0]] = complet(courant); } sale = salePL = true; } }
    if (finVeille > 0 && t > finVeille) { finVeille = 0; ecrireP(VEI, 0); marche(false); }
    if (rechargeAp.exchange(false)) { poc.lire(); salePL = saleF = true; }
    if (rechargePoc.exchange(false)) { poc.lire(); sale = salePL = saleB = saleF = true; if (redessiner) redessiner(); }
    if (tSauve > 0 && t > tSauve) { tSauve = -1; sauverMemoire(); }
    // textes trop longs : ils défilent
    if (t > tDefil) { tDefil = t + .3; defil++; Page& p = haut(); if (p.type <= eAlbums && p.n && p.sel - p.haut >= 0) { auto x = p.it(p.sel); ecrireT(RL + p.sel - p.haut, glisse(x.l, defil)); } if (courant) titreDeux(); etatScan(); if (p.type <= eAlbums) ecrireT(CPT, p.n && p.type != eDivise ? std::to_string(p.sel + 1) + " / " + std::to_string(p.n) : ""); if (val[ECR] >= 0 && pas(ECR) == eVide) sale = true; }
    if (sale) { sale = false; dessinerPage(); }
    if (salePL) { salePL = false; dessinerLecture(); }
    if (saleF) { saleF = false; dessinerFlow(); }
    if (saleB) { saleB = false; dessinerBib(); }
    if (t > tRep) { tRep = t + .25; if (courant && seekV < 0 && t - tPos > .4) { double s = position(), d = std::max(1., (double)courant->dur); ecrire(POS, (float)std::min(1., s / d)); ecrireT(T0, duree(s)); ecrireT(T1, "-" + duree(d - s)); } }
    if (t > tViz) { tViz = t + .06; if (joue) spectre(); else if (val[HAL] > 0) ecrire(HAL, val[HAL] < .07f ? 0.f : roundf(val[HAL] * 12) / 15); } animer(dt); animerFlow(dt);
  }
  void geste(int i, float v, float av) {
    if (i >= FGL && i <= FCA) { if (val[VIS] > .5f) eteindreVis(); }
    switch (i) {
      case CMD: { int k = pas(CMD); if (k == cRien) { cmdVu = cRien; break; } cmdVu = k; tCmd = t; if (val[VIS] > .5f && k != cPrec && k != cSuiv && k != cPlay) eteindreVis(); commande(k); break; }
      case KEY: { int k = pas(KEY); if (k < 31) { tMenu = t; lettre(k); } break; }
      case ENT: if (v > .5f) { valider(); ecrire(ENT, 0); } break;
      case CRV: case DEF: case FNO: case BNO: { Cran& c = crans[i == DEF ? 0 : i == FNO ? 1 : i == BNO ? 2 : 3]; int k = pas(i), d = k - c.prec; c.prec = k; c.t = t; if (abs(d) >= 45) break; if (i == DEF) defiler(d); else if (i == FNO) cranFlow(d); else if (i == CRV) { if (d) scene((pas(SCN) + d % 8 + 8) % 8, true); } else cranBib(d); break; }
      case ENF: if (v > .5f) { ecrire(ENF, 0); if (val[FCA] < .5f) { ecrire(FCA, 1); ouvreCarte(); } else if (fc < (int)flowM.size()) { lancer(flowM, fc); saleF = true; } } break;
      case ENB: if (v > .5f) { ecrire(ENB, 0); if (zone < 0) cranBib(0); else choisir(zone, cur[zone]); } break;
      case SCN: scene(pas(SCN), true); break; case ENV: if (v > .5f) { ecrire(ENV, 0); ecrire(AUT, val[AUT] > .5f ? 0 : 1); } break; case AUT: tours = 0; break; case LUS: spectacle(pas(LUS)); tours = 0; break; case LPR: case LSU: if (v > .5f) { ecrire(i, 0); spectacle(pas(LUS) + (i == LSU ? 1 : -1)); tours = 0; } break; case LUM: if (v < .5f) lumiere.fermer(); else if (!lumiere.ouvrir()) lumTxt = true; break;
      case MX: case MY: xyNeuf = true; break; case FXX: case FXY: fxNeuf = true; break;
      case FTA: if (v > .5f) { taper(); tFco = t; } break; case FCO: if (v > .5f) { etage.coupe.fetch_add(1); tFco = t; } break; case FXV: if (v < .5f) etage.coupe.fetch_add(1); break;
      case ASC: { Page& p = haut(); tAsc = t; if (p.type <= eAlbums && p.n > 1) { p.sel = (int)lroundf((1 - v) * (float)(p.n - 1)); borner(); sale = true; } break; }
      case POS: if (courant && courant->dur > 1) { seekV = v * courant->dur; tSeek = tPos = t; ecrireT(T0, duree(seekV)); ecrireT(T1, "-" + duree(courant->dur - seekV)); } break;
      case JOU: marche(v > .5f); break;
      case FAV: if (!courant) ecrire(FAV, 0); else { std::string k = cle(courant); if (v > .5f) favoris[k] = 1; else favoris.erase(k); tSauve = t + 2; saleB = true; } break;
      case ALE: if ((v > .5f) != (av > .5f)) remelanger(); break;
      case EQP: eqPreset(pas(EQP)); break;
      case VEI: { static const int D[] = {0, 15, 30, 60, 0}; int k = pas(VEI); finVeille = D[k] ? t + D[k] * 60 : 0; break; }
      case FGL: { int k = pas(FGL), d = k - flowP; flowP = k; if (abs(d) > 45) break; if (!glisseF) { glisseF = true; glX = posX; glV = 0; tGl = t - .03; } double q = d * .22, h = std::max(.01, t - tGl); tGl = t; tFlow = t; glV = glV * .55 + q / h * .45; bougerFlow(std::max(-.4, std::min((double)b->albums.size() - .6, glX + q))); break; }
      case FLX: case FLY: flNeuf = true; break;
      case FPO: tFpo = t; flowA((int)lroundf(v * (float)std::max(0, (int)b->albums.size() - 1))); break;
      case FCA: ouvreCarte(); break; case VIS: if (v < .5f) eteindreVis(); break;
      case SG: hG = asc(v, (int)b->genres.size() + 1, NC); saleB = true; tFiltre[0] = t; break; case SA: hA = asc(v, (int)vA.size() + 1, NC); saleB = true; tFiltre[1] = t; break; case SB: hB = asc(v, (int)vB.size() + 1, NC); saleB = true; tFiltre[2] = t; break; case SM: hM = asc(v, (int)vM.size(), NM); saleB = true; tFiltre[3] = t; break;
      case MOD: break; default: if (i >= EQ && i < EQ + 5 && pas(EQP) != 8) { ecrireP(EQP, 8); sale = true; } }
  }
  void eteindreVis() { ecrire(VIS, 0); for (int i = 0; i < 20; i++) ecrire(BAR + i, 0); ecrire(HAL, 0); }
  // ---- visuels : des boucles de 8 temps, jouées au tempo du morceau ; les pads en reprennent les couleurs
  lum::Pads lumiere; lum::Spectacle show; double tFin = -1; void spectacle(int k) { k = (k + lum::NSPEC) % lum::NSPEC; ecrireP(LUS, k); ecrireT(LNM, std::to_string(k + 1) + ". " + tr(lum::SPECTACLES[k])); } double phV = 0, tLum = 0; int tours = 0, mesures = 0; bool lumTxt = false, scVue = false;
  void scene(int k, bool main) { ecrireP(SCN, k); if (main) { tours = 0; } static const char* N[] = {"Magnétosphère", "Vortex", "Relief de nuit", "Ferrofluide", "Orgue solaire", "Nef nocturne", "Chaudron", "Feu liquide"}; ecrireT(SCT, tr(N[k & 7])); }
  void animer(double dt) {
    if (!scVue) { scVue = true; scene(pas(SCN), true); spectacle(pas(LUS)); }
    phV += dt * (joue ? etage.bpm.load() / 60. / 8 * (.5 + val[VIT]) : .02); if (phV >= 1) { phV -= floor(phV); mesures++; if (joue && ++tours >= 4) { tours = 0; if (val[AUT] > .5f) { scene((pas(SCN) + 1) % 8, false); spectacle(pas(LUS) + 1); } } } int f = std::min(47, (int)(phV * 48)); ecrireP(IMG, f);
    if (val[LUM] > .5f && t > tLum && (joue || tFin > t || etage.allumes)) { tLum = t + .055; if (joue) tFin = t + 1.2; if (!lumiere.ouvert() && !lumTxt) { lumTxt = !lumiere.ouvrir(); } uint32_t a = etage.allumes; a = (a | a >> 16) & 65535; float bv[20]; for (int i = 0; i < 20; i++) bv[i] = joue ? barV[i] : 0; uint8_t o[16][3]; lum::Contexte c{t, (phV + mesures) * 8, joue ? (float)val[HAL] : 0.f, bv, a, lum::PADS[pas(SCN) & 7][f]}; show.calcule(pas(LUS), c, o); float k = joue ? 1 : (float)std::max(0., (tFin - t) / 1.2); for (int i = 0; i < 16; i++) { float q = a >> i & 1 ? 1 : k; lumiere.poser(i, (int)(o[i][0] * q), (int)(o[i][1] * q), (int)(o[i][2] * q)); } }
  }
  static int asc(float v, int n, int vis) { return std::max(0, (int)lroundf((1 - v) * (float)std::max(0, n - vis))); }

  // ---- écrans
  void titreDeux() { const std::string& s = courant->titre; if (s.size() <= 31) { ecrireT(N1, s); ecrireT(N2, ""); return; } size_t k = 0; for (size_t i = 0; i <= 31 && i < s.size(); i++) if (s[i] == ' ') k = i; if (k < 8) { k = 31; while (k && ((uint8_t)s[k] & 0xC0) == 0x80) k--; } ecrireT(N1, s.substr(0, k)); ecrireT(N2, glisse(dq::nu(s.substr(k)), defil)); }
  void dessinerPage() {
    Page& p = haut(); int e = p.type; if (e <= eAlbums && !p.n) e = eVide; ecrireP(ECR, e); ecrireT(TIT, court(p.titre));
    if (e == eVide) { bool sansDossier = b->morceaux.empty() && (p.vide == tr("Aucun morceau") || p.vide == tr("Aucun album") || p.vide == tr("Aucun artiste") || p.vide == tr("Aucun genre")); ecrireT(RL, enScan ? tr("Lecture du disque…") : sansDossier ? tr("Pas encore de musique") : court(p.vide)); ecrireT(RL + 1, enScan ? nb((size_t)scanN.load(), "morceau") : sansDossier ? tr("Crée un dossier « Musique »") : p.vide.size() > 31 ? suite(p.vide) : ""); ecrireT(RL + 2, !enScan && sansDossier ? tr("à la racine de la carte SD.") : ""); ecrireT(CPT, ""); ecrireP(SELI, 8); return; }
    if (e == eCherche) { ecrireT(TIT, cherche.empty() ? tr("Tape un titre, un artiste…") : cherche); ecrireT(CPT, cherche.empty() ? "" : nb(trouve.size(), "résultat")); int h = trHaut(); for (int i = 0; i < 4; i++) { bool o = h + i < (int)trouve.size(); ecrireT(RL + i, o ? court(trouve[(size_t)(h + i)]->titre) : ""); ecrireT(RR + i, o ? court(trouve[(size_t)(h + i)]->artiste) : ""); } ecrireP(SELI, trouve.empty() ? 8 : trSel - h); return; }
    if (e == eLecture) { ecrireT(CPT, ordre.empty() ? "" : std::to_string(ici + 1) + " / " + std::to_string(ordre.size())); ecrireP(SELI, 8); return; }
    for (int i = 0; i < 8; i++) { int k = p.haut + i; if (k >= p.n) { ecrireT(RL + i, ""); ecrireT(RR + i, ""); ecrireP(CR + i, 90); continue; } Item x = p.it(k); ecrireT(RL + i, k == p.sel ? glisse(x.l, defil) : court(x.l)); ecrireT(RR + i, x.m && x.m == courant ? (joue ? tr("à l’écoute") : tr("en pause")) : court(x.r)); ecrireP(CR + i, x.cov < 0 ? 90 : x.cov); if (k == p.sel && x.cov >= 0) grande(PVC, x.cov); }
    ecrireP(SELI, p.sel - p.haut); if (t - tAsc > .5) { float v = p.n > 1 ? 1 - (float)p.sel / (float)(p.n - 1) : 1; ecrire(ASC, v); } if (tDefil < t + .5) ecrireT(CPT, e != eDivise ? std::to_string(p.sel + 1) + " / " + std::to_string(p.n) : "");
    if (e == eDivise) { M m = pile.size() == 1 && p.sel == 7 && albumWR() >= 0 ? b->albums[(size_t)albumWR()].m[0] : courant; if (!b->albums.empty() && (!m || p.sel < 3) && !(pile.size() == 1 && p.sel == 0 && albumWR() >= 0 && !courant && (m = b->albums[(size_t)albumWR()].m[0]))) m = b->albums[(size_t)(p.sel * 7 + (int)pile.size() * 3) % b->albums.size()].m[0]; grande(PVC, m ? cadre(m) : p.sel % 8); }
  }
  static std::string suite(const std::string& s) { std::string c = court(s); size_t k = c.size() - 3; return court(dq::nu(s.substr(std::min(k, s.size())))); }
  void dessinerLecture() { if (!courant) { ecrireT(N1, "Molette"); ecrireT(N2, ""); ecrireT(NAR, tr("Choisis un morceau")); ecrireT(NAL, ""); ecrireT(NRG, ""); grande(CNP, 0); ecrire(MZP, 0); ecrire(FAV, 0); return; } titreDeux(); ecrireT(NAR, court(courant->artiste)); ecrireT(NAL, court(courant->album)); std::string x = courant->genre == tr("Sans genre") ? "" : courant->genre; if (courant->annee > 0) x += (x.empty() ? "" : " · ") + std::to_string(courant->annee); ecrireT(NRG, court(x)); { int f = cadre(courant); grande(CNP, f); apercu(MP, MZP, courant->cleAlbum, f); } ecrire(FAV, favoris.count(cle(courant)) ? 1 : 0); saleF = true; sale = true; }
  void dessinerFlow() { int n = (int)b->albums.size(); if (!glisseF && fabs(posX - flowI) < 1e-6) { baseVue = -99999; tRepos = 0; }
    if (!n) { ecrireT(FT, enScan ? tr("Lecture du disque…") : tr("Aucun album")); ecrireT(FA, enScan ? nb((size_t)scanN.load(), "morceau") : ""); ecrire(FPO, 0); return; } auto& a = b->albums[(size_t)flowI]; flowM = a.m; ecrireT(FT, court(a.titre)); ecrireT(FA, court(a.artiste + (a.annee > 0 ? " · " + std::to_string(a.annee) : ""))); if (n > 1 && t - tFpo > .5) ecrire(FPO, (float)flowI / (float)(n - 1)); if (val[FCA] > .5f) { int h = carteH(), s = 8; for (int i = 0; i < 8; i++) { bool o = h + i < (int)a.m.size(); ecrireT(CL + i, o ? court(a.m[(size_t)(h + i)]->titre) : ""); ecrireT(CD + i, o ? a.m[(size_t)(h + i)] == courant ? tr(joue ? "à l’écoute" : "en pause") : duree(a.m[(size_t)(h + i)]->dur) : ""); if (h + i == fc) s = i; } ecrireP(FSEL, s); } }
  void dessinerBib() {
    auto& G = b->genres; auto& A = b->artistes; auto& L = b->albums; selG = std::min(selG, (int)G.size()); vA.clear(); std::vector<char> okA(L.size(), selG ? 0 : 1); if (selG) for (int k : G[(size_t)selG - 1].al) okA[(size_t)k] = 1;
    for (size_t i = 0; i < A.size(); i++) for (int k : A[i].al) if (okA[(size_t)k]) { vA.push_back((int)i); break; }
    selA = std::min(selA, (int)vA.size()); vB.clear(); if (selA) { for (int k : A[(size_t)vA[(size_t)selA - 1]].al) if (okA[(size_t)k]) vB.push_back(k); } else for (size_t k = 0; k < L.size(); k++) if (okA[k]) vB.push_back((int)k);
    selB = std::min(selB, (int)vB.size());
    if (src == 1) vM = listeFavoris(); else if (src == 2) vM = recents(); else if (src == 3) vM = ecoutees(); else if (src == 4) { vM.clear(); for (int i : ordre) vM.push_back(file[(size_t)i]); } else if (selB) vM = L[(size_t)vB[(size_t)selB - 1]].m; else if (!selG && !selA) vM = b->morceaux; else { vM.clear(); for (int k : vB) vM.insert(vM.end(), L[(size_t)k].m.begin(), L[(size_t)k].m.end()); }
    auto col = [&](int tx, int sp, int si, int& h, int sel, int n, int q, std::function<std::string(int)> f, const std::string& tous) { h = std::max(0, std::min(h, n + 1 - NC)); for (int i = 0; i < NC; i++) { int k = h + i; ecrireT(tx + i, k > n ? "" : k ? court(f(k - 1)) : tous); } ecrireP(si, sel >= h && sel < h + NC ? sel - h : NC); if (t - tFiltre[q] > .5) ecrire(sp, n + 1 > NC ? 1 - (float)h / (float)(n + 1 - NC) : 1); };
    col(LTG, SG, LSG, hG, selG, (int)G.size(), 0, [&](int i) { return G[(size_t)i].nom; }, tr("Tous les genres")); col(LTA, SA, LSA, hA, selA, (int)vA.size(), 1, [&](int i) { return A[(size_t)vA[(size_t)i]].nom; }, tr("Tous les artistes")); col(LTB, SB, LSB, hB, selB, (int)vB.size(), 2, [&](int i) { return L[(size_t)vB[(size_t)i]].titre; }, tr("Tous les albums"));
    int n = (int)vM.size(); hM = std::max(0, std::min(hM, n - NM)); int s = NM; for (int i = 0; i < NM; i++) { bool o = hM + i < n; M m = o ? vM[(size_t)(hM + i)] : nullptr; ecrireT(TT + i, o ? court(m->titre) : ""); ecrireT(TD + i, o && m->dur >= 0 ? duree(m->dur) : ""); ecrireT(TR + i, o ? court(m->artiste) : ""); ecrireT(TL + i, o ? court(m->album) : ""); if (o && m == courant) s = i; } ecrireP(LSM, s); if (t - tFiltre[3] > .5) ecrire(SM, n > NM ? 1 - (float)hM / (float)(n - NM) : 1); ecrireP(LSR, src); { int h = zone == 1 ? hG : zone == 2 ? hA : zone == 3 ? hB : zone == 4 ? hM : 0, l = zone < 0 ? 0 : cur[zone] - h; bool o = zone >= 0 && l >= 0 && l < (zone == 4 ? NM : zone ? NC : 5) && cur[zone] < nZone(zone); ecrireP(CUZ, o ? zone : 5); ecrireP(CUL, o ? l : 6); } double d = 0; for (auto& m : vM) d += std::max(0.f, m->dur); char x[48]; if (d >= 5400) snprintf(x, sizeof x, ", %d h", (int)lround(d / 3600)); else snprintf(x, sizeof x, ", %d min", (int)lround(d / 60)); ecrireT(TVE, nb((size_t)n, "morceau") + x);
  }
  void etatScan() { ecrire(CHA, enScan ? 1 : 0); int e = etape; ecrireT(INF, nb(b->morceaux.size(), "morceau") + ", " + nb(b->albums.size(), "album")); ecrireT(INF + 1, e == 1 ? tr("Lecture du disque : ") + std::to_string(scanN.load()) : e == 2 ? tr("Pochettes : ") + std::to_string(pocN.load()) : e == 3 ? tr("Pochettes : ") + std::to_string(pocN.load()) : e == 4 ? tr("Pochettes : disque protégé") : tr("Bibliothèque à jour")); ecrireT(INF + 2, e == 3 ? tr("Relance la MPC : images nettes") : ""); }
  float barV[20] = {};
  void spectre() {
    float x[1024], y[1024] = {}; uint32_t p = ecouteP.load(); for (int i = 0; i < 1024; i++) x[i] = ecoute[(p - 1024 + (uint32_t)i) & 2047].load(std::memory_order_relaxed) * (.5f - .5f * cosf(2 * (float)M_PI * (float)i / 1024));
    for (int i = 1, j = 0; i < 1024; i++) { int k = 512; for (; j & k; k >>= 1) j ^= k; j ^= k; if (i < j) std::swap(x[i], x[j]); }
    for (int l = 2; l <= 1024; l <<= 1) { float a = -2 * (float)M_PI / (float)l, wr1 = cosf(a), wi1 = sinf(a); for (int i = 0; i < 1024; i += l) { float wR = 1, wI = 0; for (int k = 0; k < l / 2; k++) { int u = i + k, v = u + l / 2; float c = x[v] * wR - y[v] * wI, d = x[v] * wI + y[v] * wR; x[v] = x[u] - c; y[v] = y[u] - d; x[u] += c; y[u] += d; float q = wR * wr1 - wI * wi1; wI = wR * wi1 + wI * wr1; wR = q; } } }
    float bas = 0; for (int i = 0; i < 20; i++) { int a = (int)(1.6f * powf(2, (float)i * .4f)), z = std::max(a + 1, (int)(1.6f * powf(2, (float)(i + 1) * .4f))); a = std::max(1, a); float m = 0; for (int k = a; k < std::min(511, z + 0); k++) m = std::max(m, x[k] * x[k] + y[k] * y[k]); float db = 10 * log10f(m + 1e-9f) - 20 + (float)i * .9f; float v = std::max(0.f, std::min(1.f, (db + 26) / 48)); if (i < 5) bas += v / 5; float o = barV[i]; v = v > o ? o + (v - o) * .8f : std::max(v, o - .09f); barV[i] = v; }
    float o = val[HAL]; bas = powf(bas, 1.6f); float v = bas > o ? bas : o * .82f + bas * .18f; ecrire(HAL, roundf(v * 15) / 15);
  }

  // ---- projet : ce qu'on écoutait, où on en était
  void sauver(std::vector<uint8_t>& o) { std::lock_guard<Verrou> l(mp); o.assign(projet.begin(), projet.end()); }
  Verrou mp; std::string projet, aRestaurer; std::atomic<bool> restaure{false}, avaler{false}; double tProj = 0;
  void photo() { if (t < tProj) return; tProj = t + 1; std::string s = "MP1\n"; if (courant) { s += std::to_string(position()) + "\n"; int n = (int)ordre.size(), a = std::max(0, ici), f = std::min(n, a + 200); for (int i = a; i < f; i++) s += cle(file[(size_t)ordre[(size_t)i]]) + "\n"; } std::lock_guard<Verrou> l(mp); projet.swap(s); }
  void charger(const uint8_t* d, size_t n) { { std::lock_guard<Verrou> l(mp); aRestaurer.assign((const char*)d, n); } avaler = true; restaure = true; }
  // après le chargement d'un projet : on retrouve le morceau, en pause
  void restaurer() { if (!restaure || (b->morceaux.empty() && enScan)) return; restaure = false; std::string s; { std::lock_guard<Verrou> l(mp); s = aRestaurer; } if (s.compare(0, 4, "MP1\n")) return; if (courant && joue) return; for (int i : {JOU, VIS, FCA, CHA, VEI}) { val[i] = 1; ecrire(i, 0); } std::vector<std::string> v; size_t p = 4; while (p < s.size()) { size_t f = s.find('\n', p); if (f == std::string::npos) break; v.push_back(s.substr(p, f - p)); p = f + 1; } joue = false; if (v.size() < 2) return; double ps = atof(v[0].c_str()); std::unordered_map<std::string, M> q; for (auto& m : b->morceaux) q[cle(m)] = m; std::vector<M> l; for (size_t i = 1; i < v.size(); i++) { auto k = q.find(v[i]); if (k != q.end()) { l.push_back(k->second); continue; } std::string c = v[i].compare(0, 6, "/media") == 0 ? v[i] : lx.racine + v[i]; dq::Info x; if (!dq::info(c, x) || x.dossier) continue; auto m = std::make_shared<bib::Morceau>(); m->chemin = c; m->titre = dq::base(c); m->dur = -1; l.push_back(m); } if (l.empty()) return; file = l; ordre.resize(l.size()); for (size_t i = 0; i < l.size(); i++) ordre[i] = (int)i; ici = 0; bool e = ecoutes.count(cle(l[0])); demarrer(ps); if (courant) { auto& k = ecoutes[cle(courant)]; if (!e) ecoutes.erase(cle(courant)); else k--; } joue = false; }
};
}
