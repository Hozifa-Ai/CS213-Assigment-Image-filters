#include "Image_Class.h"
# include <iostream>
using namespace std;
void invertImage(Image &Img) {
    for (int i = 0; i < Img.width; ++i) {
        for (int j = 0; j < Img.height; ++j) {
            for (int c = 0; c < Img.channels; ++c) {
            Img(i, j, c) = 255 - Img(i, j, c);
            }
        }
    }
}
  void darkandlight(Image &Img , bool lighten) {
    for (int i = 0; i < Img.width; ++i) {
        for (int j = 0; j < Img.height; ++j) {
            for (int c = 0; c < Img.channels; ++c) {
                if (lighten){
                    int val=Img(i,j,c)*1.5;
                    if(val>255){val=255;}
                        Img(i,j,c)=val;
                    }
                    else{
                        Img(i,j,c)=Img(i,j,c)*0.5;
                    }
                }
            }
    }
}
