// AI help: Claude (Anthropic) - prompt: "Polish my Step 2 mansion: fade the fog,
// add a tower roof, moon glow, pointed gate tops, and bare trees, matching my
// design card. Keep the same structure and all color decisions in pixelColor."

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
using namespace std;

const int SIZE = 320;               // the image is 320 x 320 pixels

// Ground and fog
const int GROUND_Y = 260;           // ground starts here
const int FOG_TOP = 220, FOG_BOTTOM = 290;
const int FOG_MAX = 70;             // fog is at most 70 percent at the bottom

// Mansion body and tower (x1 to x2, y1 to y2)
const int BODY_X1 = 70,  BODY_X2 = 250, BODY_Y1 = 180, BODY_Y2 = 260;
const int TOWER_X1 = 190, TOWER_X2 = 230, TOWER_Y1 = 130, TOWER_Y2 = 260;

// Tower roof: a triangle on top of the tower
const int ROOF_APEX_X = 210, ROOF_APEX_Y = 100;
const int ROOF_BASE_Y = 130, ROOF_HALF_WIDTH = 25;   // base is x 185 to 235

// Windows (20 x 20, top-left corners)
const int WINDOW_SIZE = 20;
const int WIN1_X = 95,  WIN1_Y = 205;
const int WIN2_X = 135, WIN2_Y = 205;
const int WIN3_X = 200, WIN3_Y = 150;

// Door
const int DOOR_X1 = 150, DOOR_X2 = 170, DOOR_Y1 = 225, DOOR_Y2 = 260;

// Moon and its glow
const int MOON_X = 250, MOON_Y = 70, MOON_RADIUS = 35;
const int GLOW_RADIUS = 55;         // glow fades out between radius 35 and 55
const int GLOW_MAX = 50;            // glow is at most 50 percent moon color

// Gate
const int GATE_X1 = 40, GATE_X2 = 280;
const int GATE_TOP = 235, GATE_BOTTOM = 260;
const int RAIL_BOTTOM = 239;        // the rail covers y 235 to 239
const int BAR_SPACING = 20, BAR_WIDTH = 4;
const int SPIKE_HEIGHT = 6;         // pointed tip above each bar

// Bare trees (trunks)
const int TREE_TOP = 150;
const int TREE_L_X1 = 10,  TREE_L_X2 = 25;
const int TREE_R_X1 = 295, TREE_R_X2 = 310;

void pixelColor(int x, int y, int &r, int &g, int &b);
bool inRect(int x, int y, int x1, int y1, int x2, int y2);
bool onBranch(int x, int y, int x1, int y1, int x2, int y2);
bool inTree(int x, int y);
int mix(int a, int b, int percent);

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

// True if (x, y) is within about 1.4 pixels of the line from (x1,y1) to (x2,y2).
// "cross" divided by the line length is the distance from the line.
bool onBranch(int x, int y, int x1, int y1, int x2, int y2) {
    if (x < min(x1, x2) - 1 || x > max(x1, x2) + 1 ||
        y < min(y1, y2) - 1 || y > max(y1, y2) + 1) {
        return false;
    }
    int dx = x2 - x1;
    int dy = y2 - y1;
    int cross = (x - x1) * dy - (y - y1) * dx;
    return cross * cross <= 2 * (dx * dx + dy * dy);
}

// Two trunks, each with a few angled branches.
bool inTree(int x, int y) {
    return inRect(x, y, TREE_L_X1, TREE_TOP, TREE_L_X2, GROUND_Y) ||
           inRect(x, y, TREE_R_X1, TREE_TOP, TREE_R_X2, GROUND_Y) ||
           onBranch(x, y, 17, 200, 48, 160) ||     // left tree
           onBranch(x, y, 48, 160, 60, 135) ||
           onBranch(x, y, 17, 170, 2, 145) ||
           onBranch(x, y, 303, 195, 272, 158) ||   // right tree
           onBranch(x, y, 272, 158, 262, 138) ||
           onBranch(x, y, 303, 170, 318, 148);
}

// Blend a toward b. percent 0 gives a, percent 100 gives b.
// Multiply before dividing so integer division does not round to 0.
int mix(int a, int b, int percent) {
    return (a * (100 - percent) + b * percent) / 100;
}

// First "yes" wins, so the order of these questions is the draw order.
// Fog is blended over whatever color was chosen, at the very end.
void pixelColor(int x, int y, int &r, int &g, int &b) {
    // The sky color for this row, used by the sky and by the moon glow.
    int skyR = 10 + y * 60 / GROUND_Y;
    int skyG = 10 + y * 20 / GROUND_Y;
    int skyB = 40 + y * 50 / GROUND_Y;

    // Squared distance from the moon center (no square root needed).
    int dx = x - MOON_X;
    int dy = y - MOON_Y;
    int moonDist2 = dx * dx + dy * dy;
    int moon2 = MOON_RADIUS * MOON_RADIUS;
    int glow2 = GLOW_RADIUS * GLOW_RADIUS;

    // Gate: rail, bars, and a pointed tip above each bar.
    bool onRail = inRect(x, y, GATE_X1, GATE_TOP, GATE_X2, RAIL_BOTTOM + 1);
    bool onBar = inRect(x, y, GATE_X1, GATE_TOP, GATE_X2, GATE_BOTTOM)
                 && (x - GATE_X1) % BAR_SPACING < BAR_WIDTH;
    int k = y - (GATE_TOP - SPIKE_HEIGHT);   // 0 at the tip, grows downward
    bool onSpike = inRect(x, y, GATE_X1, GATE_TOP - SPIKE_HEIGHT, GATE_X2, GATE_TOP)
                   && abs(2 * ((x - GATE_X1) % BAR_SPACING) - (BAR_WIDTH - 1))
                      <= (k * 3 + 2) / 5;

    // Tower roof: wider the farther down from the apex.
    bool onRoof = y >= ROOF_APEX_Y && y < ROOF_BASE_Y
                  && abs(x - ROOF_APEX_X)
                     <= (y - ROOF_APEX_Y) * ROOF_HALF_WIDTH / (ROOF_BASE_Y - ROOF_APEX_Y);

    if (onRail || onBar || onSpike) {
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
    } else if (onRoof ||
               inRect(x, y, BODY_X1, BODY_Y1, BODY_X2, BODY_Y2) ||
               inRect(x, y, TOWER_X1, TOWER_Y1, TOWER_X2, TOWER_Y2)) {
        // 4. tower roof, mansion body and tower
        r = 25; g = 20; b = 30;
    } else if (inTree(x, y)) {
        // 5. bare trees
        r = 15; g = 12; b = 25;
    } else if (moonDist2 <= moon2) {
        // 6. moon
        r = 240; g = 240; b = 200;
    } else if (moonDist2 <= glow2) {
        // 7. moon glow: strongest next to the moon, fading out to the sky
        int amount = (glow2 - moonDist2) * GLOW_MAX / (glow2 - moon2);
        r = mix(skyR, 240, amount);
        g = mix(skyG, 240, amount);
        b = mix(skyB, 200, amount);
    } else if (y >= GROUND_Y) {
        // 8. ground
        r = 15; g = 25; b = 15;
    } else {
        // 9. sky gradient
        r = skyR; g = skyG; b = skyB;
    }

    // Fog: blend lavender over whatever is underneath.
    // Zero at FOG_TOP, strongest (FOG_MAX percent) at FOG_BOTTOM.
    if (y >= FOG_TOP && y <= FOG_BOTTOM) {
        int amount = (y - FOG_TOP) * FOG_MAX / (FOG_BOTTOM - FOG_TOP);
        r = mix(r, 120, amount);
        g = mix(g, 100, amount);
        b = mix(b, 140, amount);
    }
}