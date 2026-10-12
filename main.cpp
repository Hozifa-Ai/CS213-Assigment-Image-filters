//====================================================================================
//======================================Part 2========================================
//Omar Ashraf Sayed Mohammed : 20250421 |||| filter: 1, 5, 9, 13
//Mahmoud Mohamed Ramadan Mahmoud : 20250613  ||| filter: 2, 6, 10, 14
//Hozifa Ali Mohamed Elfeky : 20250839 |||| filter: 3, 7, 11, 15
//Ahmed Talaat Mahmoud Salem : 20251018 |||| filter: 4, 8, 12, 16
//All Team Members Worked on The Menu
//section: S9
//Video Link: https://drive.google.com/file/d/1OGJ6a1R9SQp3Kuc9r-Qp_7a9pVyQyHwD/view?usp=sharing
//Document Link: https://drive.google.com/file/d/1VJiRw5GY3MMhJmP5_CehH8Ywl4_lbxTS/view?usp=sharing
//Repo Link: https://github.com/Hozifa-Ai/CS213-Assigment-Image-filters
//===================================================================================
//===================================================================================

#include <iostream>
#include <string>
#include <algorithm>
#include <cmath>
#include "Image_Class.h"

using namespace std;

// ==================== Filter 1: Grayscale ====================
void applyGrayscale(Image &image)
{
    for (int x = 0; x < image.width; ++x)
    {
        for (int y = 0; y < image.height; ++y)
        {
            unsigned int avg = 0;

            for (int c = 0; c < image.channels; ++c)
            {
                avg += image(x, y, c);
            }

            avg /= image.channels;

            for (int c = 0; c < image.channels; ++c)
            {
                image(x, y, c) = static_cast<unsigned char>(avg);
            }
        }
    }
}

// ==================== Filter 2: Black and White ====================
void applyBlackAndWhite(Image &image)
{
    for (int x = 0; x < image.width; ++x)
    {
        for (int y = 0; y < image.height; ++y)
        {
            unsigned int avg = 0;

            for (int c = 0; c < image.channels; ++c)
            {
                avg += image(x, y, c);
            }

            avg /= image.channels;

            unsigned char bwValue = (avg >= 128) ? 255 : 0;

            for (int c = 0; c < image.channels; ++c)
            {
                image(x, y, c) = bwValue;
            }
        }
    }
}

// ==================== Filter 3: Invert ====================
void invertImage(Image &Img)
{
    for (int i = 0; i < Img.width; ++i)
    {
        for (int j = 0; j < Img.height; ++j)
        {
            for (int c = 0; c < Img.channels; ++c)
            {
                Img(i, j, c) = 255 - Img(i, j, c);
            }
        }
    }
}

// ==================== Filter 4: Frame ====================
void applyFrameFilter(Image &img)
{
    int minDimension = min(img.width, img.height);

    int borderSize = minDimension * 0.03;

    if (borderSize < 6)
        borderSize = 6;

    int lineWidth = max(2, borderSize / 2);
    int lineGap = max(2, borderSize / 2);

    int frameType;

    cout << "select frame style: " << endl;
    cout << "1. Simple Frame" << endl;
    cout << "2. Fancy Frame" << endl;
    cout << "Enter choice (1-2): ";
    cin >> frameType;

    int frameColour;

    cout << "select frame colour: " << endl;
    cout << "1. red\n2. green\n3. blue\n4. black\n5. white\n";
    cout << "Enter choice (1-5): ";
    cin >> frameColour;

    unsigned char r = 0, g = 0, b = 255;

    if (frameColour == 1)
    {
        r = 255;
        g = 0;
        b = 0;
    }
    else if (frameColour == 2)
    {
        r = 0;
        g = 255;
        b = 0;
    }
    else if (frameColour == 3)
    {
        r = 0;
        g = 0;
        b = 255;
    }
    else if (frameColour == 4)
    {
        r = 0;
        g = 0;
        b = 0;
    }
    else if (frameColour == 5)
    {
        r = 255;
        g = 255;
        b = 255;
    }

    for (int i = 0; i < img.width; i++)
    {
        for (int j = 0; j < img.height; j++)
        {
            if (frameType == 1)
            {
                if (i < borderSize ||
                    i >= img.width - borderSize ||
                    j < borderSize ||
                    j >= img.height - borderSize)
                {
                    img(i, j, 0) = r;
                    img(i, j, 1) = g;
                    img(i, j, 2) = b;
                }
            }
            else if (frameType == 2)
            {
                int distI = min(i, img.width - 1 - i);
                int distJ = min(j, img.height - 1 - j);
                int dist = min(distI, distJ);

                if (dist < borderSize)
                {
                    img(i, j, 0) = r;
                    img(i, j, 1) = g;
                    img(i, j, 2) = b;
                }
                else if (dist >= borderSize + lineGap &&
                         dist < borderSize + lineGap + lineWidth)
                {
                    img(i, j, 0) = 255;
                    img(i, j, 1) = 255;
                    img(i, j, 2) = 255;
                }
            }
        }
    }
}

// ==================== Filter 5: Flip ====================
void flipImage(Image &image, int mode)
{
    // Horizontal Flip
    if (mode == 1)
    {
        for (int x = 0; x < image.width / 2; ++x)
        {
            for (int y = 0; y < image.height; ++y)
            {
                for (int c = 0; c < image.channels; ++c)
                {
                    swap(image(x, y, c),
                         image(image.width - 1 - x, y, c));
                }
            }
        }
    }

    // Vertical Flip
    else if (mode == 2)
    {
        for (int x = 0; x < image.width; ++x)
        {
            for (int y = 0; y < image.height / 2; ++y)
            {
                for (int c = 0; c < image.channels; ++c)
                {
                    swap(image(x, y, c),
                         image(x, image.height - 1 - y, c));
                }
            }
        }
    }
}

// ==================== Filter 6: Rotate ====================
Image rotateImage(const Image &image, int degree)
{
    if (degree == 90)
    {
        Image rotated(image.height, image.width);

        for (int x = 0; x < image.width; ++x)
        {
            for (int y = 0; y < image.height; ++y)
            {
                for (int c = 0; c < image.channels; ++c)
                {
                    rotated(image.height - 1 - y, x, c) = image(x, y, c);
                }
            }
        }

        return rotated;
    }

    else if (degree == 180)
    {
        Image rotated(image.width, image.height);

        for (int x = 0; x < image.width; ++x)
        {
            for (int y = 0; y < image.height; ++y)
            {
                for (int c = 0; c < image.channels; ++c)
                {
                    rotated(image.width - 1 - x,
                            image.height - 1 - y,
                            c) = image(x, y, c);
                }
            }
        }

        return rotated;
    }

    else if (degree == 270)
    {
        Image rotated(image.height, image.width);

        for (int x = 0; x < image.width; ++x)
        {
            for (int y = 0; y < image.height; ++y)
            {
                for (int c = 0; c < image.channels; ++c)
                {
                    rotated(y, image.width - 1 - x, c) = image(x, y, c);
                }
            }
        }

        return rotated;
    }

    return image;
}

// ==================== Filter 7: Darken / Lighten ====================
void darkandlight(Image &Img, bool lighten)
{
    for (int i = 0; i < Img.width; ++i)
    {
        for (int j = 0; j < Img.height; ++j)
        {
            for (int c = 0; c < Img.channels; ++c)
            {
                if (lighten)
                {
                    int val = Img(i, j, c) * 1.5;

                    if (val > 255)
                        val = 255;

                    Img(i, j, c) = val;
                }
                else
                {
                    Img(i, j, c) = Img(i, j, c) * 0.5;
                }
            }
        }
    }
}

// ==================== Filter 8: Resize ====================
void resizeFilter(Image &img)
{
    int newWidth, newHeight;

    while (true)
    {
        cout << "Enter new dimensions: ";
        cin >> newWidth >> newHeight;

        if (newWidth > 0 && newHeight > 0)
            break;
        else
            cout << "Error: try again." << endl;
    }

    Image resizedImg(newWidth, newHeight);

    double ratioI = img.width / (newWidth * 1.0);
    double ratioJ = img.height / (newHeight * 1.0);

    for (int i = 0; i < newWidth; i++)
    {
        for (int j = 0; j < newHeight; j++)
        {
            int oldI = i * ratioI;
            int oldJ = j * ratioJ;

            if (oldI > img.width - 1)
                oldI = img.width - 1;

            if (oldJ > img.height - 1)
                oldJ = img.height - 1;

            for (int k = 0; k < 3; k++)
            {
                resizedImg(i, j, k) = img(oldI, oldJ, k);
            }
        }
    }

    img = resizedImg;
}

// ===============Helper function for Filter 9 (Merge Images)===================
Image resizeImage(const Image &src, int newWidth, int newHeight)
{
    Image resizedImg(newWidth, newHeight);

    double ratioI = src.width / (newWidth * 1.0);
    double ratioJ = src.height / (newHeight * 1.0);

    for (int i = 0; i < newWidth; i++)
    {
        for (int j = 0; j < newHeight; j++)
        {
            int oldI = i * ratioI;
            int oldJ = j * ratioJ;

            if (oldI > src.width - 1)
                oldI = src.width - 1;

            if (oldJ > src.height - 1)
                oldJ = src.height - 1;

            for (int k = 0; k < src.channels; k++)
            {
                resizedImg(i, j, k) = src(oldI, oldJ, k);
            }
        }
    }

    return resizedImg;
}

// ==================== Filter 9: Merge Images ====================
Image mergeImages(const Image &img1, const Image &img2, int mode)
{
    if (mode == 1) // Option 1: Resize to max dimensions and merge
    {
        int maxW = max(img1.width, img2.width);
        int maxH = max(img1.height, img2.height);

        Image resized1 = resizeImage(img1, maxW, maxH);
        Image resized2 = resizeImage(img2, maxW, maxH);
        Image merged(maxW, maxH);

        for (int x = 0; x < maxW; ++x)
        {
            for (int y = 0; y < maxH; ++y)
            {
                for (int c = 0; c < merged.channels; ++c)
                {
                    merged(x, y, c) = (resized1(x, y, c) + resized2(x, y, c)) / 2;
                }
            }
        }
        return merged;
    }
    else // Option 2: Merge common overlapping area (min dimensions)
    {
        int minW = min(img1.width, img2.width);
        int minH = min(img1.height, img2.height);

        Image merged(minW, minH);

        for (int x = 0; x < minW; ++x)
        {
            for (int y = 0; y < minH; ++y)
            {
                for (int c = 0; c < merged.channels; ++c)
                {
                    merged(x, y, c) = (img1(x, y, c) + img2(x, y, c)) / 2;
                }
            }
        }
        return merged;
    }
}

// ==================== Filter 10: Detect Image Edges ====================
void detectEdges(Image &image)
{
    Image gray = image;
    for (int x = 0; x < gray.width; ++x)
    {
        for (int y = 0; y < gray.height; ++y)
        {
            unsigned int avg = 0;
            for (int c = 0; c < gray.channels; ++c)
            {
                avg += gray(x, y, c);
            }
            avg /= gray.channels;

            for (int c = 0; c < gray.channels; ++c)
            {
                gray(x, y, c) = static_cast<unsigned char>(avg);
            }
        }
    }

    int threshold = 40;
    for (int x = 0; x < image.width; ++x)
    {
        for (int y = 0; y < image.height; ++y)
        {
            int diffX = 0;
            int diffY = 0;

            if (x < image.width - 1)
            {
                diffX = abs(gray(x, y, 0) - gray(x + 1, y, 0));
            }
            if (y < image.height - 1)
            {
                diffY = abs(gray(x, y, 0) - gray(x, y + 1, 0));
            }

            int gradient = diffX + diffY;

            unsigned char pixelVal = (gradient > threshold) ? 0 : 255;

            for (int c = 0; c < image.channels; ++c)
            {
                image(x, y, c) = pixelVal;
            }
        }
    }
}

//=====================filter 11==========================
void cropImage(Image &Img)
{
    int START_X, START_Y, W, H;
    cout << "ENTER START_X, START_Y, WIDTH, HEIGHT: ";
    cin >> START_X >> START_Y >> W >> H;

    if (START_X < 0 || START_Y < 0 || W <= 0 || H <= 0 || START_X + W > Img.width || START_Y + H > Img.height)
    {
        cout << "Invalid dimension";
        return;
    }

    Image croppedImage(W, H);

    for (int i = 0; i < W; ++i)
    {
        for (int j = 0; j < H; ++j)
        {
            for (int c = 0; c < Img.channels; ++c)
            {
                croppedImage(i, j, c) = Img(START_X + i, START_Y + j, c);
            }
        }
    }
    Img = croppedImage;
}

// ==================== Filter 12: Blur Images ====================
void blurImages(Image &img)
{

    Image newImg = img;
    Image tempImg = img;
    int r;
    string blurLevel;

    while (true)
    {

        cout << "Choose the level of the blur: \n(light - medium - strong) : ";
        cin >> blurLevel;
        if (blurLevel == "light")
        {
            r = 5;
            break;
        }
        else if (blurLevel == "medium")
        {
            r = 10;
            break;
        }
        else if (blurLevel == "strong")
        {
            r = 15;
            break;
        }
        else
        {
            cout << "invalid answer, try again. " << endl;
        }
    }

    cout << "processing.." << endl;

    for (int i = 0; i < img.width; i++)
    {
        for (int j = 0; j < img.height; j++)
        {

            int sumR = 0;
            int sumG = 0;
            int sumB = 0;
            int count = 0;

            for (int x = (i - r); x <= (i + r); x++)
            {
                if (x < 0 || x >= img.width)
                    continue;
                else
                {
                    sumR += img.getPixel(x, j, 0);
                    sumG += img.getPixel(x, j, 1);
                    sumB += img.getPixel(x, j, 2);
                    count++;
                }
            }

            tempImg.setPixel(i, j, 0, sumR / count);
            tempImg.setPixel(i, j, 1, sumG / count);
            tempImg.setPixel(i, j, 2, sumB / count);
        }
    }

    for (int i = 0; i < tempImg.width; i++)
    {
        for (int j = 0; j < tempImg.height; j++)
        {

            int sumR = 0;
            int sumG = 0;
            int sumB = 0;
            int count = 0;

            for (int y = (j - r); y <= (j + r); y++)
            {
                if (y < 0 || y >= tempImg.height)
                    continue;
                else
                {
                    sumR += tempImg.getPixel(i, y, 0);
                    sumG += tempImg.getPixel(i, y, 1);
                    sumB += tempImg.getPixel(i, y, 2);
                    count++;
                }
            }
            newImg.setPixel(i, j, 0, sumR / count);
            newImg.setPixel(i, j, 1, sumG / count);
            newImg.setPixel(i, j, 2, sumB / count);
        }
    }

    img = newImg;
}

// ==================== Filter 13: Natural Sunlight Effect ====================
void applySunlight(Image &image)
{
    for (int x = 0; x < image.width; ++x)
    {
        for (int y = 0; y < image.height; ++y)
        {
            int r = static_cast<int>(image(x, y, 0) * 1.25);
            int g = static_cast<int>(image(x, y, 1) * 1.10);
            int b = static_cast<int>(image(x, y, 2) * 0.85);

            image(x, y, 0) = min(255, r);
            image(x, y, 1) = min(255, g);
            image(x, y, 2) = max(0, b);
        }
    }
}

// ==================== Filter 14: TV Screen Effect ====================
void applyTVEffect(Image &image)
{
    for (int y = 0; y < image.height; ++y)
    {
        if (y % 3 == 0)
        {
            for (int x = 0; x < image.width; ++x)
            {
                for (int c = 0; c < image.channels; ++c)
                {
                    image(x, y, c) = static_cast<unsigned char>(image(x, y, c) * 0.5);
                }
            }
        }
    }
}

// ==================== filter 15 ====================
void arg(Image &Img2)
{
    for (int i = 0; i < Img2.width; ++i)
    {
        for (int j = 0; j < Img2.height; ++j)
        {

            Img2(i, j, 0) = min(255, (int)(Img2(i, j, 0) * 1.5));
            Img2(i, j, 1) = min(255, (int)(Img2(i, j, 1) * 0.5));
            Img2(i, j, 2) = min(255, (int)(Img2(i, j, 2) * 1.5));
        }
    }
}

// ==================== Filter 16: Infrared Effect ====================
void InfraredFilter(Image &img)
{

    for (int i = 0; i < img.width; i++)
    {
        for (int j = 0; j < img.height; j++)
        {

            int redPixel = img.getPixel(i, j, 0);
            int greenPixel = img.getPixel(i, j, 1);
            int bluePixel = img.getPixel(i, j, 2);

            int avg = (redPixel + greenPixel + bluePixel) / 3;

            img.setPixel(i, j, 0, 255);
            img.setPixel(i, j, 1, avg);
            img.setPixel(i, j, 2, avg);
        }
    }
}

// ==================== Main ====================
int main()
{
    Image img;
    string filename;
    bool imageHasUnsavedChanges = false;

    while (true)
    {

        cout << "Enter image filename: ";
        cin >> filename;

        if (img.loadNewImage(filename))
        {
            cout << "Image loaded successfully!" << endl;
            break;
        }
        else
        {
            cout << "Error: Could not open image, please check the name and try again.\n";
        }
    }

    while (true)
    {

        cout << "\nMenu:\n";
        cout << "1. Load New Image\n";
        cout << "2. Grayscale Conversion\n";
        cout << "3. Black and White\n";
        cout << "4. Invert Image\n";
        cout << "5. Adding a Frame to the Picture\n";
        cout << "6. Flip Image\n";
        cout << "7. Rotate Image\n";
        cout << "8. Darken / Lighten Image\n";
        cout << "9. Resizing Images\n";
        cout << "10. Merge Images\n";
        cout << "11. Detect Image Edges\n";
        cout << "12. Crop Image\n";
        cout << "13. Blur Images\n";
        cout << "14. Sunlight Correction\n";
        cout << "15. TV Screen Effect\n";
        cout << "16. purple filter\n";
        cout << "17. Infrared Effect\n";
        cout << "18. Save the Image\n";
        cout << "19. Exit\n";
        cout << "Enter choice: ";

        int choice;
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            if (imageHasUnsavedChanges)
            {
                char answer;
                cout << "You have unsaved changes. Save now? (y/n): ";
                cin >> answer;
                if (answer == 'Y' || answer == 'y')
                {
                    string outputName;

                    cout << "Enter output image filename: ";
                    cin >> outputName;
                    img.saveImage(outputName);

                    cout << "Saved successfully!\n";

                    imageHasUnsavedChanges = false;
                }
            }
            while (true)
            {

                cout << "Enter image filename: ";
                cin >> filename;

                if (img.loadNewImage(filename))
                {
                    cout << "Image loaded successfully!" << endl;
                    break;
                }
                else
                {
                    cout << "Error: Could not open image, please check the name and try again.\n";
                }
            }

            break;
        }

        case 2:
            applyGrayscale(img);
            imageHasUnsavedChanges = true;
            break;

        case 3:
            applyBlackAndWhite(img);
            imageHasUnsavedChanges = true;
            break;

        case 4:
            invertImage(img);
            imageHasUnsavedChanges = true;
            break;

        case 5:
            applyFrameFilter(img);
            imageHasUnsavedChanges = true;
            break;

        case 6:
        {
            int type;

            cout << "1. Horizontal Flip\n";
            cout << "2. Vertical Flip\n";
            cout << "Choose flip type: ";
            cin >> type;

            if (type == 1 || type == 2)
            {
                flipImage(img, type);
            }
            else
            {
                cout << "Invalid flip type!\n";
                break;
            }
            imageHasUnsavedChanges = true;
            break;
        }

        case 7:
        {
            int degree;

            cout << "Enter rotation degree (90, 180, or 270): ";
            cin >> degree;

            if (degree == 90 || degree == 180 || degree == 270)
            {
                img = rotateImage(img, degree);
            }
            else
            {
                cout << "Invalid rotation degree!\n";
                break;
            }
            imageHasUnsavedChanges = true;
            break;
        }

        case 8:
        {
            cout << "Do you want to (1) Lighten or (2) Darken? ";

            int subChoice;
            cin >> subChoice;

            darkandlight(img, (subChoice == 1));
            imageHasUnsavedChanges = true;
            break;
        }
        case 9:
            resizeFilter(img);
            imageHasUnsavedChanges = true;
            break;
        
        case 10:
        {
            Image secondImage;
            string secondFilename;
            int mode;

            cout << "Enter second image filename: ";
            cin >> secondFilename;

            secondImage = Image(secondFilename);

            cout << "Choose merge mode (1 or 2): ";
            cin >> mode;

            if (mode == 1 || mode == 2)
            {
                img = mergeImages(img, secondImage, mode);
                imageHasUnsavedChanges = true;
            }
            else
            {
                cout << "Invalid merge mode!\n";
            }

            break;
        }

        case 11:
            detectEdges(img);
            imageHasUnsavedChanges = true;
            break;

        case 12:
        {
            cropImage(img);
            imageHasUnsavedChanges = true;
            break;
        }
        
        case 13:
            blurImages(img);
            imageHasUnsavedChanges = true;
            break;

        case 14:
        {
            applySunlight(img);
            imageHasUnsavedChanges = true;
            break;
        }

        case 15:
            applyTVEffect(img);
            imageHasUnsavedChanges = true;
            break;

        case 16:
        {

            arg(img);
            imageHasUnsavedChanges = true;
            break;
        }

        case 17:
            InfraredFilter(img);
            imageHasUnsavedChanges = true;
            break;

        case 18:
        {
            string outputName;

            cout << "Enter output image filename: ";
            cin >> outputName;
            img.saveImage(outputName);

            cout << "Saved successfully!\n";
            imageHasUnsavedChanges = false;
            break;
        }

        case 19:
        {
            if (imageHasUnsavedChanges)
            {
                char answer;
                cout << "You have unsaved changes. Save now? (y/n): ";
                cin >> answer;
                if (answer == 'Y' || answer == 'y')
                {
                    string outputName;

                    cout << "Enter output image filename: ";
                    cin >> outputName;
                    img.saveImage(outputName);

                    cout << "Saved successfully!\n";
                    imageHasUnsavedChanges = false;
                }
            }

            return 0;
        }

        default:
            cout << "Invalid choice!\n";
            break;
        }
    }

    return 0;
}
