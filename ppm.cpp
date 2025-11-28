#include <stdexcept>
/** @file
 * Lecture et écriture d'images au format PPM
 **/


#include <iostream>
#include <fstream>
#include "image.hpp"
#include "ppm.hpp"

Image lirePPM(string source) {
    ifstream ppm;
    ImageGris img;
    ppm.open(source);
     while (ppm.peek() == '#') {  // peek() regarde le prochain caractère
    string ligne;
    getline(ppm, ligne);     // lit et ignore la ligne entière
}
    if(!ppm)
        throw runtime_error("Fichier non trouve: "+source);

    string type;
    int hauteur;
    int longeur;
    int valeur_max;
    int k;
    ppm>>type>>hauteur>>longeur>>valeur_max;
     if(type!="P3")
          throw runtime_error("Fichier n' est pas de type ppm: "+source);

    img.resize(height);
    for(int i=0;i<height;i++){
        for(int j=0;j<width;j++){
            if(!(ppm>>k)){
                throw runtime_error("impossible de lire "+source);
            }
            if (k < 0 || k > valeur_max)
                throw runtime_error("Valeur de pixel invalide à " + to_string(i) + "," +to_string(j) + " dans " + source);
                    
            img[i].push_back(((int)k));
        }
    }
     ppm.close();   
    return img;
        
}

void ecrirePPM(Image img, string cible) {
     ofstream flux;
    flux.open(cible);
    flux<<"P3"<<endl;
    flux<<img[0].size()<<" "<<img.size()<<endl;
    flux<<255<<endl;
    for(int i=0;i<img.size();i++){
        for(int j=0;j<img[i].size();j++){
            flux<<((int)img[i][j])<<" ";
        }
        flux<<endl;
    }
    flux.close();
}

