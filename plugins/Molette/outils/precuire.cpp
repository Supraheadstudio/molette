// range d'avance la pochette de l'album livré dans les planches : elle s'affiche dès la première ouverture
#include "coeur.hpp"
int main(int, char** a) { std::string p = a[1]; mol::Coeur::langue(p); auto* c = new mol::Coeur; c->lieu(p); c->scruter(); c->tic(.01); printf("%d morceaux, album %d, pochettes %d\n", (int)c->b->morceaux.size(), c->albumWR(), (int)c->pocN); return c->albumWR() < 0; }
