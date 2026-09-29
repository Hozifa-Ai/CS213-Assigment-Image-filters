#include <iostream>
#include <string>
#include "Image_Class.h"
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

void invertImage(Image &Img);
void darkandlight(Image &Img, bool lighten);

int main() {
    string filename;
    cout << "Enter image filename: ";
    cin >> filename;

    Image img(filename);

    cout << "\nChoose a filter:\n";
    cout << "3. Invert Image\n";
    cout << "7. Darken / Lighten Image\n";
    cout << "Enter choice: ";

    int choice;
    cin >> choice;

    switch (choice) {
        case 3:
            invertImage(img);
            break;
        case 7: {
            cout << "Do you want to (1) Lighten or (2) Darken? ";
            int subChoice;
            cin >> subChoice;
            darkandlight(img, (subChoice == 1));
            break;
        }
        default:
            cout << "Invalid choice!\n";
            return 0;
    }

    string outputName;
    cout << "Enter output image filename: ";
    cin >> outputName;
    img.saveImage(outputName);

    cout << "Saved successfully!\n";
    return 0;
}