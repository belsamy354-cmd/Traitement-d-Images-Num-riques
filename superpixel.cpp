#include <stdexcept>
/** @file
 * Filtre Super Pixel
 **/
#include <cmath>
#include "superpixel.hpp"

double distancePoints(Point p, Point c) {
    double somme=0.0;
    //comme les points sont des vecteurs alors chaque point a des cordonne n et on suppose que tous les points ont la meme taille c est a dire le meme nombre de cordonne
    for(int i=0;i<p.size();i++){
        somme+=pow(p[i] - c[i], 2);
    }
    return sqrt(somme);
}

double distanceAEnsemble(Point p, EnsemblePoints C) {
    if(C.empty())
        throw runtime_error("L' ensemble des points est vide");
    double distance_min=distancePoints(p, C[0]);;
    double dist=0;
    for(int i=1;i<C.size();i++){
       dist= distancePoints(p, C[i]);

        if(dist<distance_min){
            distance_min=dist;
        }
    }
    return distance_min;
}

int plusProcheVoisin(Point p, EnsemblePoints C) {
    if(C.empty()) throw runtime_error("Ensemble de points vide");

    int indiceMin = 0;
    double distanceMin = distancePoints(p, C[0]);

    for(int i = 1; i < C.size(); i++) {
        double d = distancePoints(p, C[i]);
        if(d < distanceMin) {
            distanceMin = d;
            indiceMin = i;
        }
    }
    return indiceMin;
}


EnsemblePoints sousEnsemble(EnsemblePoints P,EnsemblePoints C,int k) {
    EnsemblePoints resultat;
    for(auto p :P){
        if(plusProcheVoisin(p,C)==k){
            resultat.push_back(p);//sous ensemble des points de p
        }
    }
    return resultat;
}

Point barycentre(EnsemblePoints Q) {
   if(Q.empty()) throw runtime_error("Ensemble des points est vide");
     int D = Q[0].size();
    Point c(D,0);
     for(auto p:Q){
         for (int i = 0; i < D; i++) {
            c[i] += p[i];
        }
         
     }
     for (int i = 0; i < D; i++) {
            c[i] /= Q.size();
        }

    return c;
}

EnsemblePoints KMoyenne(EnsemblePoints P,EnsemblePoints C, int nbAmeliorations) {
      if(P.empty() || C.empty())
        throw runtime_error("Ensemble des points est vide");
    
    int size=C.size();
    for(int iter = 0; iter < nbAmeliorations; iter++) {
    vector<vector<Point>> groupes(size);//reinstaliser les grps chaque iteration pour qu il stabilise
    for(int i=0;i<P.size();i++){
       groupes[plusProcheVoisin( P[i], C)].push_back(P[i]);
    }
    for(int k = 0; k < size; k++) {
            if(!groupes[k].empty())
                C[k] = barycentre(groupes[k]);
        }}
    return C;
    }
    


EnsemblePoints FAST_KMoyenne(EnsemblePoints P,EnsemblePoints C, int nbAmeliorations) {
    vector<int> label;
    label.resize(P.size());
    for(int n=0; n<nbAmeliorations; n++) {
        vector<int> clusterSize;
        clusterSize.resize(C.size(),0);
        for (int p=((int)P.size())-1; p>=0; p--) {
            double di = 0;
            int nn=0;
            for(int d=((int)P[0].size())-1; d>=0; d--)
                di+=(P[p][d]-C[0][d])*(P[p][d]-C[0][d]);
            for(int c=((int)C.size())-1; c>=1; c--) {
                double dt=0;
                for(int d=((int)P[0].size())-1; d>=0; d--)
                    dt+=(P[p][d]-C[c][d])*(P[p][d]-C[c][d]);
                if(dt<di) {
                    di=dt;
                    nn=c;
                }
            }
            label[p]=nn;
            clusterSize[nn]++;
        }
        for (int p=((int)P.size())-1; p>=0; p--)
            for(int d=((int)P[0].size())-1; d>=0; d--)
                C[label[p]][d]+=P[p][d];
        for(int c=((int)C.size())-1; c>=0; c--)
            if(clusterSize[c]!=0)
                for(int d=((int)P[0].size())-1; d>=0; d--)
                    C[c][d] = C[c][d]/(clusterSize[c]+1);
    }
    return C;
}

EnsemblePoints pivotSuperPixel(Image img, double lambda, int mu) {
    EnsemblePoints C;
    for (int a = 0; a < img.size(); a ++){
       for (int b = 0; b < img[0].size(); b ++){
           Point p;
           int x = min(a * mu, (int)img.size() - 1);       // sécurise x
            int y = min(b * mu, (int)img[0].size() - 1); // pour rester dans la zone de l image
           p.push_back(x);
           p.push_back(y);
           p.push_back(lambda*img[x][y].r);
           p.push_back(lambda*img[x][y].g);
           p.push_back(lambda*img[x][y].b);// on travailleavec des points de D=5 p(x,y,r,g,b)
           C.push_back(p);
       }
        
           }

    return C;
}

EnsemblePoints superPixels(Image img,double lambda, int mu, int nbAmeliorations) {
    EnsemblePoints C=pivotSuperPixel(img, lambda, mu);
    EnsemblePoints P=pivotSuperPixel(img, 1, 1);
    //ici on initialise lambda et mu a 1 pour obtenir les points de chaque pixels de limage 
    EnsemblePoints K;
    
       return KMoyenne( P,C,nbAmeliorations);
        
    
}

Image superPixel(Image img, double lambda, int mu, int nbAmeliorations) {
  EnsemblePoints C= superPixels(img,lambda,mu,nbAmeliorations);
    int hauteur = img.size();
    int largeur = img[0].size();
    Image imgResult = img;
    vector<vector<int>> labels(hauteur, vector<int>(largeur));// qui contien les indice des pivots

    for(int i=0;i<hauteur;i++){
        for(int j=0;j<largeur;j++){
            Point p={(double)i,(double)j,(double)img[i][j].r,(double)img[i][j].g,(double)img[i][j].b};//on construit le point qui correspond a chaque pixel de l image
           int k= plusProcheVoisin(p,C);//renvoie l indice du pivot qui correspond au point associe au pixel de l image
            imgResult[i][j].r=C[k][2]/lambda;// le k c est l indice du pivot et 2 c est l indice de la couleur rouge[ c[k]=(x,y,r,g,b)
            imgResult[i][j].g=C[k][3]/lambda;//meme chose
            imgResult[i][j].b=C[k][4]/lambda;
            
        }
    }

    //ici on ajoute la zone blue  a la frontiere de chaque super pixel
    
    for(int i=0;i<hauteur;i++){
        for(int j=0;j<largeur;j++){
            Point L = {(double)i,(double)j,
                   (double)img[i][j].r,
                   (double)img[i][j].g,
                   (double)img[i][j].b};
        labels[i][j] = plusProcheVoisin(L, C); // chaque indice du point du pixel est  associe a lindice du pivot
        }}

    for(int i=0;i<hauteur;i++)
    for(int j=0;j<largeur;j++) {
        bool estFrontiere = false;
        int k = labels[i][j];
        if(i>0 && labels[i-1][j]!=k) estFrontiere = true;
        if(i<hauteur-1 && labels[i+1][j]!=k) estFrontiere = true;
        if(j>0 && labels[i][j-1]!=k) estFrontiere = true;
        if(j<largeur-1 && labels[i][j+1]!=k) estFrontiere = true;

        if(estFrontiere) {
            imgResult[i][j].r = 0;
            imgResult[i][j].g = 0;
            imgResult[i][j].b = 255;
        }
    }

    return imgResult;
}


// Ecrire votre code ici


