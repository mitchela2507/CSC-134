# Haunted Mansion Adventure Game

## Game Overview
**Haunted Mansion Adventure** is a text-based C++ adventure game where the player explores an abandoned mansion, searches for important items, discovers clues, and tries to escape.

The player's main goal is to find the **blue key** and use it to unlock the back door in the **Laundry Room** before encountering the mansion's dangers.

---

## 1. Opening Title Screen
When the game starts, the player sees a decorated title screen featuring:

```text
WELCOME, STRANGER...
HAUNTED MANSION — ADVENTURE GAME
EST. 1897

[A short introduction explaining the objective.]

YOUR NIGHTMARE BEGINS...
Press ENTER to continue...
```

After the player presses **Enter**, the game displays:
> *"The mansion doors creak open..."*  
> *"Your adventure begins..."*

A larger **THE HAUNTED MANSION** banner appears before the player enters the first room.

---

## 2. Mansion Rooms
The mansion contains six rooms. Each room has its own description, connections, and atmosphere. The player can move between connected rooms using directional commands.

* **Entrance Hall** — The starting room of the adventure.
* **Library** — Contains a journal clue and an antique mirror.
* **Kitchen** — Contains the blue key and a mysterious clue.
* **Garden** — Contains a porcelain doll.
* **Basement** — Contains the flashlight and has special darkness-related messages.
* **Laundry Room** — Contains the locked back door that the player must unlock to escape.

---

## 3. Items and Their Purposes
There are four items hidden throughout the mansion:

| Item | Location | Purpose |
| :--- | :--- | :--- |
| **Blue Key** | Kitchen | Unlocks the Laundry Room back door |
| **Flashlight** | Basement | Helps reveal things in the darkness |
| **Porcelain Doll** | Garden | Cursed item |
| **Antique Mirror** | Library | Cursed item |

The cursed items are not identified as cursed when the player first sees them. Instead, the game displays descriptions that give the player hints without revealing their danger:
* *The porcelain doll has cracked features and an unsettling stare.*
* *The antique mirror is covered in dust and has an unusual frame.*

> **Warning:** If the player tries to take either cursed item, the game ends in a loss.

---

## 4. Game Commands
The player uses typed commands to interact with the mansion:

| Command | What It Does |
| :--- | :--- |
| `north` or `n` | Moves north |
| `east` or `e` | Moves east |
| `south` or `s` | Moves south |
| `west` or `w` | Moves west |
| `look` or `l` | Looks around the current room |
| `take [item]` | Picks up an item |
| `get [item]` | Another way to pick up an item |
| `inventory` or `i` | Shows collected items |
| `journal` or `j` | Reviews discovered clues |
| `help` or `h` | Displays the command list |
| `open door` | Attempts to open the back door |
| `quit` or `q` | Exits the game |

*Note: The player types the full words `take` or `get` when picking up items. They do not need to use single-letter shortcuts for these commands.*

---

## 5. Journal and Clues
The game includes a journal feature that allows the player to review clues discovered throughout the mansion. 
* The journal starts with clues that can help the player figure out where to look for important items.
* The player can type `journal` or `j` to review the clues they have discovered.

---

## 6. Special Room Messages
Each room has a special atmosphere message that appears the first time the player enters it. These messages help make the mansion feel mysterious and create a spooky atmosphere:

* **Entrance Hall:** *"A cold breeze passes through the hallway."*
* **Library:** *"A book suddenly falls from a shelf."*
* **Kitchen:** *"A strange clock has no hands."*
* **Garden:** *"The wind moves through the garden."*
* **Basement:** *"An unusual sound comes from the darkness."*
* **Laundry Room:** *"A washer makes a strange clicking sound."*

*Note: The room-entry messages do not repeatedly appear every time the player looks around.*

---

## 7. Flashlight Feature
The flashlight is located in the **Basement**. Once the player finds it, special messages help emphasize the darkness and make the Basement exploration more interesting.

---

## 8. Help and Inventory Features
These features help the player keep track of their progress:
* **Help:** The player can type `help` or `h` to see the available commands.
* **Inventory:** The player can type `inventory` or `i` to see which items they have collected.

---

## 9. Winning and Losing

### Winning the Game
To win, the player must:
1. Explore the mansion.
2. Find the **blue key** in the Kitchen.
3. Make their way to the **Laundry Room**.
4. Use the key to unlock the back door.
5. Escape the mansion.

### Losing the Game
The player loses if they attempt to take either the **porcelain doll** or the **antique mirror**. These items are cursed, and their danger is revealed only when the player tries to pick one up.

---

## 10. Concepts Used
The game uses several beginner-level C++ programming concepts:
* **Variables:** Store information such as the player's current room and game status.
* **Enums:** Give names to directions, rooms, and items.
* **Arrays:** Store room names, descriptions, item information, and journal clues.
* **If/Else Statements:** Check commands, item interactions, and game conditions.
* **Loops:** Keep the game running until the player wins, loses, or quits.
* **Functions:** Organize parts of the program into reusable sections.
* **Strings:** Store room descriptions, item names, and player commands.
* **Input and Output:** Use `cin` and `cout` to communicate with the player.