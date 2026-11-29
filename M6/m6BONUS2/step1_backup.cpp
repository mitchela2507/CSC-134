// AI help: Claude (Anthropic) - prompt: "Write a C++ program in one file that
// writes a 320 x 320 P3 image to output.ppm using nested loops that call
// pixelColor(x, y, r, g, b). Make every pixel dark purple (10, 10, 40)."

#include <fstream>
#include <iostream>
using namespace std;

const int SIZE = 320;   // the image is 320 x 320 pixels

void pixelColor(int x, int y, int &r, int &g, int &b);

int main() {
    ofstream out("output.ppm");
    out << "P3\n" << SIZE << " " << SIZE << "\n255\n";

    for (int y = 0; y < SIZE; y++) {          // rows, top to bottom
        for (int x = 0; x < SIZE; x++) {      // columns, left to right
            int r, g, b;
            pixelColor(x, y, r, g, b);
            out << r << " " << g << " " << b << "\n";
        }
    }

    out.close();
    cout << "Wrote output.ppm (" << SIZE << " x " << SIZE << ")" << endl;
    return 0;
}

// Step 1: every pixel is the same dark purple.
void pixelColor(int x, int y, int &r, int &g, int &b) {
    (void)x;   // x and y are unused for now; this avoids a compiler warning
    (void)y;
    r = 10;
    g = 10;
    b = 40;
}