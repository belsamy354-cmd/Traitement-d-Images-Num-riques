#include <stdexcept>
/** @file
 * Filtres de Sobel
 **/
#include <cmath>
#include "sobel.hpp"

ImageGris intensiteH(ImageGris img) {
      ImageGris res(img.size(), vector<double>(img[0].size(), 0));
   for(int i =1;i<img.size()-1;i++){
       for(int j=1;j<img[i].size()-1;j++){
          res[i][j]= img[i-1][j-1] + 2*img[i][j-1] + img[i+1][j-1]
- img[i-1][j+1] - 2*img[i][j+1] - img[i+1][j+1];
       }
       
   }
    return res;
}

ImageGris intensiteV(ImageGris img) {
     ImageGris res(img.size(), vector<double>(img[0].size(), 0));
    for(int i =1;i<img.size()-1;i++){
       for(int j=1;j<img[i].size()-1;j++){
          res[i][j]=img[i-1][j-1] + 2*img[i-1][j] + img[i-1][j+1]
- img[i+1][j-1] - 2*img[i+1][j] - img[i+1][j+1];
       }
       
   }
    return res;
}

ImageGris intensite(ImageGris img) {
    int height=img.size();
    int width=img[0].size();
    ImageGris H=intensiteH(img);
    ImageGris V=intensiteV(img);
    ImageGris res(height, vector<double>(width, 0));
    for(int i =1;i<img.size()-1;i++){
       for(int j=1;j<img[i].size()-1;j++){
          res[i][j]=sqrt(H[i][j]*H[i][j]+V[i][j]*V[i][j]);
       }
       
   }
    return res;}

