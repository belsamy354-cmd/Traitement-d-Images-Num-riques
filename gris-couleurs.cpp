#include <stdexcept>
/** @file
 * Filtres de conversion couleur <-> teintes de gris
 **/
#include "gris-couleurs.hpp"

ImageGris CouleurAuGris( Image img ) {
      int hauteur = img.size();
    int largeur = img[0].size();

    ImageGris gris(hauteur, vector<double>(largeur,0));

    for (int y = 0; y < hauteur; y++) {
        for (int x = 0; x < largeur; x++) {
            Couleur c = img[y][x];
            gris[y][x] = 0.2126 * c.r + 0.7152 * c.g + 0.0722 * c.b;
        }
    }

    return gris;
}

Image GrisACouleur( ImageGris img ) {
    int hauteur = img.size();
    int largeur = img[0].size();

    Image imgResult(hauteur, vector<Couleur>(largeur));

    for(int y = 0; y < hauteur; y++) {
        for(int x = 0; x < largeur; x++) {
            double c = img[y][x];
            imgResult[y][x].r = c;
            imgResult[y][x].g = c;
            imgResult[y][x].b = c;
        }
    }
    return imgResult;   
}

