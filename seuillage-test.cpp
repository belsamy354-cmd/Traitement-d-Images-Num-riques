#include <iostream>
#include <stdexcept>
#include "pgm.hpp"
#include "seuillage.hpp"
#include "image-test.hpp"

using namespace std;

int main() {
    cerr << "Test de la fonction Seuillage" << endl;

    // Créer le dossier pour les résultats
    system("mkdir -p seuillage");

    // Lire une image PGM
    ImageGris img = lirePGM("images/Baboon.512.pgm");

    // Appliquer le seuillage
    ImageGris imgSeuillée = seuillage(img, 128);

    // Écrire l'image seuillée pour vérification
    ecrirePGM(imgSeuillée, "seuillage/Baboon.512.pgm");

    cerr << "Image seuillée créée dans 'seuillage/'" << endl;

    return 0;
}


