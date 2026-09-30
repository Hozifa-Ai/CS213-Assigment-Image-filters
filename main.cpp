#include <iostream>
#include <string>
#include <algorithm>
#include <cmath>
#include "Image_Class.h"

using namespace std;

// ==================== Filter 1: Grayscale ====================
void applyGrayscale(Image& image)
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
void applyBlackAndWhite(Image& image)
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
void invertImage(Image& Img)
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
void applyFrameFilter(Image& img)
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
void flipImage(Image& image, int mode)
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
Image rotateImage(const Image& image, int degree)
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
                    rotated(image.height - 1 - y, x, c)
                        = image(x, y, c);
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
                            c)
                        = image(x, y, c);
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
                    rotated(y, image.width - 1 - x, c)
                        = image(x, y, c);
                }
            }
        }

        return rotated;
    }

    return image;
}


// ==================== Filter 7: Darken / Lighten ====================
void darkandlight(Image& Img, bool lighten)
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
void resizeFilter(Image& img)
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


// ==================== Main ====================
int main()
{
    string filename;

    cout << "Enter image filename: ";
    cin >> filename;

    Image img(filename);

    cout << "\nChoose a filter:\n";
    cout << "1. Grayscale Conversion\n";
    cout << "2. Black and White\n";
    cout << "3. Invert Image\n";
    cout << "4. Adding a Frame to the Picture\n";
    cout << "5. Flip Image\n";
    cout << "6. Rotate Image\n";
    cout << "7. Darken / Lighten Image\n";
    cout << "8. Resizing Images\n";
    cout << "Enter choice: ";

    int choice;
    cin >> choice;

    switch (choice)
    {
        case 1:
            applyGrayscale(img);
            break;

        case 2:
            applyBlackAndWhite(img);
            break;

        case 3:
            invertImage(img);
            break;

        case 4:
            applyFrameFilter(img);
            break;

        case 5:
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
                return 0;
            }

            break;
        }

        case 6:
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
                return 0;
            }

            break;
        }

        case 7:
        {
            cout << "Do you want to (1) Lighten or (2) Darken? ";

            int subChoice;
            cin >> subChoice;

            darkandlight(img, (subChoice == 1));

            break;
        }

        case 8:
            resizeFilter(img);
            break;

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
