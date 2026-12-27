// fabrique les vues de côté, les vignettes et les reflets des pochettes d'origine, avec le code du plugin
#include "biblio.hpp"
using namespace bib;
int main(int, char** a) { Pochettes p; p.dossier = a[1]; std::vector<uint8_t> d((size_t)C * C * PAR * 3); for (int b = 0; b < 2; b++) if (!lirePng(p.fPl("pochettes", b), d.data(), C, C * PAR, 3) || !p.deriver(d.data(), b, nullptr) || !p.petites(d.data(), b, b == 0)) return 1; return 0; }
