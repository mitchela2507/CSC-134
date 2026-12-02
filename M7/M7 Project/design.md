# Design Document
## Haunted Mansion Adventure Game

### 1. Design Overview
The Haunted Mansion Adventure Game is designed as a text-based adventure where the player explores different rooms inside a haunted mansion. The game uses text descriptions, directional commands, and collectible items to guide the player through the mansion.

The player must find the blue key and reach the Laundry Room to escape. However, picking up either of the two cursed objects will cause the player to lose.

### 2. Game Structure
The program is organized into several main sections:
- **Enums:** Used to represent directions, rooms, and items.
- **Parallel Arrays:** Store room names, room descriptions, item names, item locations, and whether items are cursed.
- **2D Array:** Stores the connections between rooms and their available exits.
- **Game State:** Tracks the player's current room and whether the game is running, won, or lost.
- **Game Loop:** Repeats the game until the player wins, loses, or quits.

### 3. Room Layout and Connections
The mansion contains six rooms. Each room has connections that allow the player to move between locations.

| Room | Direction | Connected Room |
| :--- | :--- | :--- |
| Entrance Hall | North | Library |
| Entrance Hall | East | Kitchen |
| Entrance Hall | West | Garden |
| Library | South | Entrance Hall |
| Kitchen | South | Basement |
| Kitchen | West | Entrance Hall |
| Garden | East | Entrance Hall |
| Basement | North | Kitchen |
| Basement | South | Laundry Room |
| Laundry Room | North | Basement |

The room connections are stored in a 2D array. A value of `-1` means there is no exit in that direction.

### 4. Room Map
```text
                 [Library]
                     |
                     |
[Garden] --- [Entrance Hall] --- [Kitchen]
                                      |
                                      |
                                 [Basement]
                                      |
                                      |
                                [Laundry Room]
```

### 5. Item Design
The game uses an enum and parallel arrays to organize its four items.

| Item | Starting Room | Cursed? | Result |
| :--- | :--- | :--- | :--- |
| Blue Key | Kitchen | No | Can unlock the back door |
| Flashlight | Basement | No | Can be collected |
| Cursed Doll | Garden | Yes | Causes the player to lose |
| Cursed Mirror | Library | Yes | Causes the player to lose |

- The `itemRoom` array tracks where each item is located. When an item is collected, its location changes to `-1`, meaning the player is carrying it.
- The `itemIsCursed` array identifies which items cause the player to lose when collected.

### 6. Player Commands
The player interacts with the game by typing commands.

| Command | Purpose |
| :--- | :--- |
| `north` or `n` | Move north |
| `east` or `e` | Move east |
| `south` or `s` | Move south |
| `west` or `w` | Move west |
| `look` or `l` | View the current room again |
| `take [item]` | Pick up an item |
| `get [item]` | Pick up an item |
| `open door` | Attempt to open the back door |
| `quit` or `q` | Quit the game |

Commands are entered as text. The program separates the command into a verb and a target when needed.

### 7. Game Flow
1. The game starts in the Entrance Hall.
2. The current room name and description are displayed.
3. The game displays any items in the room.
4. Available exits are displayed.
5. The player enters a command.
6. The game processes the command and updates the player's location or game state.
7. The game repeats until the player wins, loses, or quits.
8. A final message is displayed based on the game result.

### 8. Winning and Losing Design
**Winning Condition:**
- The player finds and collects the blue key in the Kitchen.
- The player travels to the Laundry Room.
- The player enters `open door`.
- The game checks whether the blue key has been collected.
- If the key is collected, the player escapes and wins.

**Losing Condition:**
- The player picks up the cursed doll or cursed mirror.
- The game sets `gameLost` to `true`.
- The game loop ends and displays the losing message.

**Quitting:**
- The player enters `quit` or `q`.
- The game sets `gameRunning` to `false` and displays the goodbye message.

### 9. Program Data and Variables
| Variable or Array | Purpose |
| :--- | :--- |
| `Direction` | Stores the four movement directions |
| `Room` | Stores the names of the six rooms |
| `Item` | Stores the four item identifiers |
| `roomNames` | Stores the names of the rooms |
| `roomDescriptions` | Stores the room descriptions |
| `itemNames` | Stores the item names |
| `itemRoom` | Tracks the location of each item |
| `itemIsCursed` | Identifies cursed items |
| `connections` | Stores room exits and connections |
| `currentRoom` | Tracks the player's current location |
| `gameRunning` | Controls whether the game continues |
| `gameWon` | Tracks whether the player has won |
| `gameLost` | Tracks whether the player has lost |

### 10. Design Summary
The game uses enums, arrays, a 2D array, and a loop to organize the rooms, items, player movement, and game progress. This design allows the player to explore the mansion, collect items, and work toward escaping while avoiding the cursed objects.