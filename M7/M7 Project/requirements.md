# Requirements Document
## Haunted Mansion Adventure Game

### 1. Project Overview
The Haunted Mansion Adventure Game is a text-based adventure game written in C++. The player explores an abandoned mansion, moves between rooms, discovers items, and tries to escape through a locked back door. The player must find the blue key while avoiding cursed objects hidden throughout the mansion.

### 2. Project Goals
- Create a text-based adventure game using C++.
- Allow the player to explore multiple rooms in a haunted mansion.
- Provide items that the player can discover and collect.
- Include challenges that can cause the player to lose.
- Give the player a goal of escaping the mansion.

### 3. Functional Requirements
The game must:
1. Start the player in the Entrance Hall.
2. Display the current room's name and description.
3. Display available exits from the current room.
4. Allow the player to move north, east, south, or west when an exit is available.
5. Allow the player to use shortened direction commands (`N`, `E`, `S`, `W`).
6. Allow the player to look around the current room.
7. Display items located in the current room.
8. Allow the player to pick up items using the `take` or `get` command.
9. Allow the player to collect the blue key and flashlight.
10. End the game in a loss if the player picks up the cursed doll or cursed mirror.
11. Allow the player to open the back door in the Laundry Room.
12. Require the blue key before the back door can be opened.
13. Display a winning message when the player successfully escapes.
14. Allow the player to quit the game.

### 4. Game Items
| Item | Location | Purpose |
| :--- | :--- | :--- |
| Blue Key | Kitchen | Unlocks the back door |
| Flashlight | Basement | Can be collected |
| Cursed Doll | Garden | Causes the player to lose |
| Cursed Mirror | Library | Causes the player to lose |

### 5. Game Rooms
| Room | Description |
| :--- | :--- |
| Entrance Hall | A grand entrance hall with a dusty chandelier hanging above. |
| Library | Walls lined with ancient books. The air smells of old paper. |
| Kitchen | A spacious kitchen with an old stove and wooden counter. |
| Garden | An overgrown garden with stone pathways and a small fountain. |
| Basement | A dark, damp basement with cobwebs in the corners. |
| Laundry Room | A cluttered laundry room with a rusty washing machine, a dented old dryer, and a locked back door. |

### 6. Game Rules
- The player can only move through exits that are available from the current room.
- The player must collect the blue key before opening the locked back door.
- Picking up the cursed doll or cursed mirror causes an immediate loss.
- The player can enter commands to explore, collect items, or quit.
- The game ends when the player wins, loses, or quits.

### 7. Winning and Losing Conditions
- **Winning:** The player collects the blue key, reaches the Laundry Room, and opens the back door.
- **Losing:** The player picks up either the cursed doll or cursed mirror.
- **Quitting:** The player can leave the game at any time by entering `quit` or `q`.