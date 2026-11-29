// AI help: Claude (Anthropic) - prompt: "Keep my Step 1 structure and draw a
// haunted mansion at night with a gate, windows, door, tower, moon, fog,
// ground and sky gradient, using my numbers and draw order (first yes wins)."

#include <fstream>
#include <iostream>
using namespace std;

const int SIZE = 320;               // the image is 320 x 320 pixels

// Ground and fog
const int GROUND_Y = 260;           // ground starts here
const int FOG_TOP = 245, FOG_BOTTOM = 290;

// Mansion body and tower (x1 to x2, y1 to y2)
const int BODY_X1 = 70,  BODY_X2 = 250, BODY_Y1 = 180, BODY_Y2 = 260;
const int TOWER_X1 = 190, TOWER_X2 = 230, TOWER_Y1 = 130, TOWER_Y2 = 260;

// Windows (20 x 20, top-left corners)
const int WINDOW_SIZE = 20;
const int WIN1_X = 95,  WIN1_Y = 205;
const int WIN2_X = 135, WIN2_Y = 205;
const int WIN3_X = 200, WIN3_Y = 150;

// Door
const int DOOR_X1 = 150, DOOR_X2 = 170, DOOR_Y1 = 225, DOOR_Y2 = 260;

// Moon
const int MOON_X = 250, MOON_Y = 70, MOON_RADIUS = 35;

// Gate
const int GATE_X1 = 40, GATE_X2 = 280;
const int GATE_TOP = 235, GATE_BOTTOM = 260;
const int RAIL_BOTTOM = 239;        // the rail covers y 235 to 239
const int BAR_SPACING = 20, BAR_WIDTH = 4;

void pixelColor(int x, int y, int &r, int &g, int &b);
bool inRect(int x, int y, int x1, int y1, int x2, int y2);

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

// True if (x, y) is inside the rectangle. x1 and y1 are included,
// x2 and y2 are not (so a 20-wide box is x1 to x1 + 20).
bool inRect(int x, int y, int x1, int y1, int x2, int y2) {
    return x >= x1 && x < x2 && y >= y1 && y < y2;
}

// First "yes" wins, so the order of these questions is the draw order.
void pixelColor(int x, int y, int &r, int &g, int &b) {
    int dx = x - MOON_X;
    int dy = y - MOON_Y;
    bool inMoon = dx * dx + dy * dy <= MOON_RADIUS * MOON_RADIUS;

    bool onRail = inRect(x, y, GATE_X1, GATE_TOP, GATE_X2, RAIL_BOTTOM + 1);
    bool onBar = inRect(x, y, GATE_X1, GATE_TOP, GATE_X2, GATE_BOTTOM)
                 && (x - GATE_X1) % BAR_SPACING < BAR_WIDTH;

    if (onRail || onBar) {
        // 1. gate
        r = 90; g = 90; b = 100;
    } else if (inRect(x, y, WIN1_X, WIN1_Y, WIN1_X + WINDOW_SIZE, WIN1_Y + WINDOW_SIZE) ||
               inRect(x, y, WIN2_X, WIN2_Y, WIN2_X + WINDOW_SIZE, WIN2_Y + WINDOW_SIZE) ||
               inRect(x, y, WIN3_X, WIN3_Y, WIN3_X + WINDOW_SIZE, WIN3_Y + WINDOW_SIZE)) {
        // 2. lit windows
        r = 255; g = 200; b = 80;
    } else if (inRect(x, y, DOOR_X1, DOOR_Y1, DOOR_X2, DOOR_Y2)) {
        // 3. door
        r = 60; g = 30; b = 20;
    } else if (inRect(x, y, BODY_X1, BODY_Y1, BODY_X2, BODY_Y2) ||
               inRect(x, y, TOWER_X1, TOWER_Y1, TOWER_X2, TOWER_Y2)) {
        // 4. mansion body and tower
        r = 25; g = 20; b = 30;
    } else if (inMoon) {
        // 5. moon
        r = 240; g = 240; b = 200;
    } else if (y >= FOG_TOP && y <= FOG_BOTTOM) {
        // 6. fog band
        r = 120; g = 100; b = 140;
    } else if (y >= GROUND_Y) {
        // 7. ground
        r = 15; g = 25; b = 15;
    } else {
        // 8. sky: multiply before dividing so integer division does not give 0
        r = 10 + y * 60 / GROUND_Y;
        g = 10 + y * 20 / GROUND_Y;
        b = 40 + y * 50 / GROUND_Y;
    }
}