## Stage 0 prediction
- I predict the top-left square will change from red to white . The other five will remain the same.
- Result: I was right. The top-left square turned white and the other five stayed the same. I also made the image 3 x 3 by adding a third row (orange, purple, black).

## Design card
- Path: C (Scene)
- One sentence. What will a person see?: A dark and foggy purple night sky with a glowing moon above a tall mansion that has a gate around it with lit windows.
- Colors (name + RGB):
  - Sky top: 10, 10, 40
  - Sky near ground: 70, 30, 90
  - Moon: 240, 240, 200
  - Mansion (also the tower roof): 25, 20, 30
  - Window glow: 255, 200, 80
  - Door: 60, 30, 20
  - Gate: 90, 90, 100
  - Fog: 120, 100, 140
  - Ground: 15, 25, 15
  - Trees: 15, 12, 25
- Numbers that matter (grid, sizes, positions):
  - Image: 320 x 320, y counts down from the top
  - Ground starts at y = 260
  - Mansion body: x 70 to 250, y 180 to 260
  - Tower: x 190 to 230, y 130 to 260
  - Windows: 20 x 20, top-left corners at (95, 205), (135, 205), (200, 150)
  - Door: x 150 to 170, y 225 to 260
  - Moon: center (250, 70), radius 35
  - Gate: rail at x 40 to 280, y 235 to 239; bars every 20 pixels, 4 wide, y 235 to 260
  - Gate tips: a 6-pixel-tall point above each bar
  - Fog: blends in from y 220 to y 290, up to 70 percent at the bottom, thin over the mansion
  - Tower roof: triangle, apex (210, 100), base at y 130 from x 185 to 235
  - Moon glow: halo from radius 35 to 55 around the moon center, fading into the sky
  - Bare trees: trunk at x 10 to 25 on the left and x 295 to 310 on the right, y 150 to 260, with angled branches
- Draw order (first yes wins): gate with tips, windows, door, tower roof, tower and body, trees, moon, moon glow, ground, sky, with fog blended over whatever is underneath
- Sketch or grid: (add a photo or describe your drawing): I didn't hand-draw a sketch. I used an AI-generated reference image(Haunted_Mansion_Sketch.png) labeled with my numbers as a mood board. A spooky, dark haunted mansion with a tall tower rising above the main building. A tall metal gate with pointed tops stretches across the front along with bare trees. The moon glows in the upper-right corner, and fog surrounds the bottom of the mansion and gate. Several windows glow yellow against the dark purple night sky.

## Prompt 1
**Prompt:** Write a C++ program in one file. Put prototypes at the top, main in the middle, and definitions at the bottom. It writes a 320 x 320 image to output.ppm in P3 format (header: P3, then 320 320, then 255). main has two nested for loops (y outer, x inner) that call void pixelColor(int x, int y, int &r, int &g, int &b) for each pixel and write the result. All color decisions are in pixelColor. For now, make every pixel dark purple (10, 10, 40). It must compile with g++ -std=c++17 -Wall -Wextra with zero warnings.
**Result:** It compiled with zero warnings and printed "Wrote output.ppm (320 x 320)". output.png showed one solid dark purple square.
**Next change:** Add the mansion scene from my design card, using my numbers and draw order.

## Prompt 2
**Prompt:** Keep my Step 1 structure and draw the haunted mansion from my design card, using my numbers and draw order (gate, windows, door, tower and body, moon, fog, ground, sky).
**Result:** It compiled with zero warnings. The image showed the moon upper right, a tower above the mansion, three lit windows, the gate, a flat fog band, and ground. It looked blocky and flat compared to my reference image.
**Next change:** Make the fog fade, add a pointed tower roof and a moon glow so it feels closer to the reference.

## Prompt 3
**Prompt:** Polish my Step 2 mansion: fade the fog, add a tower roof, moon glow, pointed gate tops, and bare trees, matching my design card. Keep the same structure and all color decisions in pixelColor.
**Result:** It compiled with zero warnings and ran. The image showed a moon with a soft halo, a pointed tower roof, gate bars with small points, a bare tree on each side, and fog that fades in toward the bottom. The trees look more like thick poles than the reference.
**Next change:** Stage 3: break it on purpose.

## Glitch prediction
- Break: Integer division, changing y * 60 / GROUND_Y to y / GROUND_Y * 60
- Prediction: I predict the sky gradient will disappear and the whole sky will become one flat dark navy (10, 10, 40), because y / GROUND_Y is 0 for every y below 260 in integer division. The moon, mansion, and trees should look normal, but the glow around the moon will look different since it blends toward the sky color.

## Glitch result
**What happened:** The sky changed from a purple gradient to a blue gradient. The moon, mansion, trees, and gate looked normal.

**Compared with my prediction:** I was right that integer division would break the sky color, but I expected a flat sky and a sudden change near the ground. Neither happened.

**Why (from the AI):** y / GROUND_Y is 0 for every y below 260, so the red channel stayed at 10. Green and blue still faded normally, so the sky looked blue instead of purple.

**What surprised me:** Breaking just one channel changed the whole mood of the picture. I actually like the dark blue sky more, probably because blue is my favorite color.

## Reflection
I made a haunted mansion at night with a glowing moon, a gate, bare trees, and fading fog, all drawn by one function that picks a color for each pixel. The AI didn't actually do anything wrong since it helped me step by step. However, it sometimes moved ahead before I could finish a step, so I had to ask it to slow down. The two things that took me the longest were creating the design card because I had to figure out what kind of scene I wanted for the assignment, and studying the `skyR` line because changing the order of division changed the sky from purple to blue.
