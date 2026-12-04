
#include <iostream>
#include <string>
using namespace std;

// ============================================================
// PART 1: ENUMS
// ============================================================

// Direction enum gives each direction a name and number.
enum Direction {
    NORTH,
    EAST,
    SOUTH,
    WEST,
    NUM_DIRECTIONS
};

// Stores the names of the directions in the same order
// as the Direction enum.
const string DIRECTION_NAMES[NUM_DIRECTIONS] = {
    "north", "east", "south", "west"
};

// Room enum gives each room a name and number.
enum Room {
    ENTRANCE_HALL,
    LIBRARY,
    KITCHEN,
    GARDEN,
    BASEMENT,
    LAUNDRY_ROOM,
    NUM_ROOMS
};

// Item enum gives each item a name and number.
// These names are used internally by the program.
enum Item {
    BLUE_KEY,
    FLASHLIGHT,
    CURSED_DOLL,
    CURSED_MIRROR,
    NUM_ITEMS
};


int main() {

    // ============================================================
    // PART 2: OPENING TITLE SCREEN
    // ============================================================

    // Stores the player's input when they press ENTER.
    string startInput;

    cout << "\n";
    cout << "##################################################\n";
    cout << "#                                                #\n";
    cout << "#             WELCOME, STRANGER...               #\n";
    cout << "#                                                #\n";
    cout << "##################################################\n";

    cout << "\n";
    cout << "==================================================\n";
    cout << "                  HAUNTED MANSION                 \n";
    cout << "                   ADVENTURE GAME                 \n";
    cout << "==================================================\n";

    cout << "\n";
    cout << "                    - EST. 1897 -                 \n";
    cout << "\n";

    // Introduces the story and gives the player their main goal.
    cout << "An abandoned mansion holds many secrets...\n";
    cout << "Find the blue key and escape before it's too late.\n";

    cout << "\nYOUR NIGHTMARE BEGINS...\n";
    cout << "\nPress ENTER to continue...";

    // Waits for the player to press ENTER before starting.
    getline(cin, startInput);

    cout << "\nThe mansion doors creak open...\n";
    cout << "Your adventure begins...\n";

    // Displays the large mansion banner one time.
    // It is outside the game loop so it does not repeat.
    cout << "\n";
    cout << "==================================================\n";
    cout << "||                                              ||\n";
    cout << "||              THE HAUNTED MANSION             ||\n";
    cout << "||                                              ||\n";
    cout << "==================================================\n";


    // ============================================================
    // PART 3: ROOM DATA
    // ============================================================

    // Stores the name of each room.
    string roomNames[NUM_ROOMS] = {
        "Entrance Hall",
        "Library",
        "Kitchen",
        "Garden",
        "Basement",
        "Laundry Room"
    };

    // Stores a description of each room.
    // These descriptions appear when the player enters a room.
    string roomDescriptions[NUM_ROOMS] = {
        "A grand entrance hall with a dusty chandelier hanging above.",
        "Walls lined with ancient books. The air smells of old paper.",
        "A spacious kitchen with an old stove and wooden counter.",
        "An overgrown garden with stone pathways and a small fountain.",
        "A dark, damp basement with cobwebs in the corners.",
        "A cluttered laundry room with a rusty washing machine, a dented old dryer, and a locked back door."
    };


    // ============================================================
    // PART 4: ITEM DATA
    // ============================================================

    // Stores the names of all the items.
    // The doll and mirror have ordinary names so the player
    // does not know they are cursed.
    string itemNames[NUM_ITEMS] = {
        "blue key",
        "flashlight",
        "doll",
        "mirror"
    };

    // NEW FEATURE: ITEM DESCRIPTIONS
    // Gives the player clues about each item without revealing
    // which items are cursed.
    string itemDescriptions[NUM_ITEMS] = {
        "A small blue key with strange markings.",
        "An old flashlight that might still work.",
        "A porcelain doll with cracked features and an unsettling stare.",
        "An antique mirror covered in dust with an unusual frame."
    };

    // Stores which room each item starts in.
    // The item moves out of its room when the player collects it.
    int itemRoom[NUM_ITEMS] = {
        KITCHEN, BASEMENT, GARDEN, LIBRARY
    };

    // Identifies which items are cursed.
    // True means the item is cursed; false means it is safe.
    // The player does not see these values.
    bool itemIsCursed[NUM_ITEMS] = {
        false, false, true, true
    };


    // ============================================================
    // PART 5: MANSION JOURNAL DATA
    // ============================================================

    // Stores the clues that the player can discover while exploring.
    string journalClues[2] = {
        "The blue key is hidden where meals were once prepared.",
        "A light may reveal what darkness hides."
    };

    // Keeps track of which clues the player has discovered.
    // False means the clue has not been found yet.
    // True means the clue has been added to the journal.
    bool clueFound[2] = {false, false};


    // ============================================================
    // PART 6: THE MAP
    // ============================================================

    // Creates a two-dimensional array to connect rooms.
    // Each row represents a room, and each column represents a direction.
    int connections[NUM_ROOMS][NUM_DIRECTIONS];

    // Sets every connection to -1.
    // A value of -1 means there is no exit in that direction.
    for (int i = 0; i < NUM_ROOMS; i++) {
        for (int j = 0; j < NUM_DIRECTIONS; j++) {
            connections[i][j] = -1;
        }
    }

    // Connects the rooms to create the mansion map.
    connections[ENTRANCE_HALL][NORTH] = LIBRARY;
    connections[ENTRANCE_HALL][EAST]  = KITCHEN;
    connections[ENTRANCE_HALL][WEST]  = GARDEN;
    connections[LIBRARY][SOUTH]       = ENTRANCE_HALL;
    connections[KITCHEN][SOUTH]       = BASEMENT;
    connections[KITCHEN][WEST]        = ENTRANCE_HALL;
    connections[GARDEN][EAST]         = ENTRANCE_HALL;
    connections[BASEMENT][NORTH]      = KITCHEN;
    connections[BASEMENT][SOUTH]      = LAUNDRY_ROOM;
    connections[LAUNDRY_ROOM][NORTH]  = BASEMENT;


    // ============================================================
    // PART 7: GAME STATE
    // ============================================================

    // Sets the player's starting room.
    int currentRoom = ENTRANCE_HALL;

    // Controls whether the game is running, won, or lost.
    bool gameRunning = true;
    bool gameWon = false;
    bool gameLost = false;

    // Keeps track of the last room displayed.
    // This prevents special room messages and clues
    // from appearing every time the player looks around.
    int lastDisplayedRoom = -1;


    // ============================================================
    // PART 8: THE GAME LOOP
    // ============================================================

    // Repeats the game while it is running and the player
    // has not won or lost.
    while (gameRunning && !gameWon && !gameLost) {

        // Step 1: Show the current room.

        // Displays a smaller heading for the current room.
        // This appears every time the player views a room.
        cout << "\n";
        cout << "--------------------------------------------------\n";
        cout << "                 [ " << roomNames[currentRoom] << " ]\n";
        cout << "--------------------------------------------------\n";

        cout << roomDescriptions[currentRoom] << endl;


        // ========================================================
        // NEW FEATURE: ATMOSPHERIC ROOM MESSAGES
        // ========================================================

        // Displays a special message when the player enters
        // a new room.
        if (currentRoom != lastDisplayedRoom) {

            if (currentRoom == ENTRANCE_HALL) {
                cout << "\nA cold breeze passes through the grand entrance...\n";

            } else if (currentRoom == LIBRARY) {
                cout << "\nA book suddenly falls from one of the dusty shelves...\n";

                // LIBRARY JOURNAL CLUE
                // Gives the player their first clue when they enter
                // the library. This clue is only added once.
                if (!clueFound[0]) {
                    cout << "\nYou notice a strange message inside the fallen book.\n";
                    cout << "NEW CLUE ADDED TO YOUR JOURNAL!\n";
                    clueFound[0] = true;
                }

            } else if (currentRoom == KITCHEN) {
                cout << "\nThe old kitchen clock ticks, even though it has no hands...\n";

            } else if (currentRoom == GARDEN) {
                cout << "\nThe wind moves through the overgrown garden...\n";

            } else if (currentRoom == BASEMENT) {
                cout << "\nYou hear a strange noise coming from somewhere in the darkness...\n";

                // BASEMENT JOURNAL CLUE
                // Gives the player a second clue when they enter
                // the basement. This clue is only added once.
                if (!clueFound[1]) {
                    cout << "\nYou notice strange writing on the basement wall.\n";
                    cout << "NEW CLUE ADDED TO YOUR JOURNAL!\n";
                    clueFound[1] = true;
                }

            } else if (currentRoom == LAUNDRY_ROOM) {
                cout << "\nThe rusty washing machine makes a quiet clicking sound...\n";
            }

            // Remembers the room that was just displayed.
            lastDisplayedRoom = currentRoom;
        }


        // ========================================================
        // NEW FEATURE: FLASHLIGHT FEATURE
        // ========================================================

        // Checks whether the player has collected the flashlight.
        // If they have it while in the basement, a special message appears.
        if (currentRoom == BASEMENT && itemRoom[FLASHLIGHT] == -1) {
            cout << "\nYour flashlight lights up the dark basement.\n";
            cout << "You can now see the corners of the room more clearly.\n";
        }


        // ========================================================
        // NEW FEATURE: ITEM DESCRIPTIONS
        // ========================================================

        // Shows any items that are still in the current room.
        // Displays the item's description without revealing
        // whether it is cursed.
        for (int i = 0; i < NUM_ITEMS; i++) {
            if (itemRoom[i] == currentRoom) {
                cout << "\nYou see a " << itemNames[i] << "." << endl;
                cout << itemDescriptions[i] << endl;
            }
        }


        // ========================================================
        // SHOW AVAILABLE EXITS
        // ========================================================

        // Shows the directions the player can travel from this room.
        cout << "\nExits: ";
        bool hasExits = false;

        for (int dir = 0; dir < NUM_DIRECTIONS; dir++) {
            if (connections[currentRoom][dir] != -1) {
                cout << DIRECTION_NAMES[dir] << " ";
                hasExits = true;
            }
        }

        if (!hasExits) {
            cout << "none";
        }

        cout << endl;


        // ========================================================
        // PART 9: READ PLAYER COMMAND
        // ========================================================

        string command;
        cout << "\nWhat would you like to do? ";

        // Reads the player's command.
        // If input ends unexpectedly, the game loop stops.
        if (!getline(cin, command)) {
            break;
        }

        // Separates the command into a verb and a target.
        // Example: "take blue key" becomes:
        // verb = "take"
        // target = "blue key"
        string verb = command;
        string target = "";

        size_t space = command.find(' ');

        if (space != string::npos) {
            verb = command.substr(0, space);
            target = command.substr(space + 1);
        }


        // ========================================================
        // PART 10: PLAYER COMMANDS
        // ========================================================

        // MOVEMENT COMMANDS
        // Checks whether the player can move in the requested direction.
        if (verb == "north" || verb == "n") {

            if (connections[currentRoom][NORTH] != -1) {
                currentRoom = connections[currentRoom][NORTH];
            } else {
                cout << "You can't go that way." << endl;
            }

        } else if (verb == "east" || verb == "e") {

            if (connections[currentRoom][EAST] != -1) {
                currentRoom = connections[currentRoom][EAST];
            } else {
                cout << "You can't go that way." << endl;
            }

        } else if (verb == "south" || verb == "s") {

            if (connections[currentRoom][SOUTH] != -1) {
                currentRoom = connections[currentRoom][SOUTH];
            } else {
                cout << "You can't go that way." << endl;
            }

        } else if (verb == "west" || verb == "w") {

            if (connections[currentRoom][WEST] != -1) {
                currentRoom = connections[currentRoom][WEST];
            } else {
                cout << "You can't go that way." << endl;
            }


        // LOOK COMMAND
        // The loop automatically displays the room again.
        } else if (verb == "look" || verb == "l") {


        // QUIT COMMAND
        // Stops the game when the player chooses to leave.
        } else if (verb == "quit" || verb == "q") {

            gameRunning = false;


        // ========================================================
        // TAKE / GET COMMAND
        // ========================================================

        // Checks whether the requested item is in the current room.
        } else if (verb == "take" || verb == "get") {

            bool found = false;

            for (int i = 0; i < NUM_ITEMS; i++) {

                if (itemRoom[i] == currentRoom && itemNames[i] == target) {

                    found = true;

                    // If the item is cursed, the player loses.
                    // The player only discovers the curse after
                    // attempting to pick up the item.
                    if (itemIsCursed[i]) {

                        cout << "\nThe " << itemNames[i]
                             << " is cursed! Darkness closes in..." << endl;

                        gameLost = true;

                    // Otherwise, the item is collected.
                    } else {

                        itemRoom[i] = -1;

                        cout << "\nYou take the " << itemNames[i] << "." << endl;
                    }
                }
            }

            // Displays a message if the requested item is not in the room.
            if (!found) {
                cout << "You don't see that here." << endl;
            }


        // ========================================================
        // OPEN DOOR COMMAND
        // ========================================================

        // Checks whether the player is in the laundry room
        // and has collected the blue key.
        } else if (verb == "open" && target == "door") {

            if (currentRoom != LAUNDRY_ROOM) {

                cout << "There's no door to open here." << endl;

            } else if (itemRoom[BLUE_KEY] == -1) {

                cout << "The blue key turns in the lock." << endl;
                gameWon = true;

            } else {

                cout << "The back door is locked. You need a key." << endl;
            }


        // ========================================================
        // HELP COMMAND
        // ========================================================

        // Displays a list of commands the player can use.
        } else if (verb == "help" || verb == "h") {

            cout << "\n";
            cout << "********************************************\n";
            cout << "*                 GAME HELP                *\n";
            cout << "********************************************\n";
            cout << "north or n - Move north\n";
            cout << "east or e  - Move east\n";
            cout << "south or s - Move south\n";
            cout << "west or w  - Move west\n";
            cout << "look or l  - Look around the room\n";
            cout << "take [item] - Pick up an item\n";
            cout << "get [item]  - Pick up an item\n";
            cout << "inventory or i - Check your items\n";
            cout << "journal or j - Read discovered clues\n";
            cout << "open door - Try to open the back door\n";
            cout << "help or h - Show this help list\n";
            cout << "quit or q - Leave the game\n";
            cout << "********************************************\n";


        // ========================================================
        // INVENTORY COMMAND
        // ========================================================

        // Displays all the items the player has collected.
        } else if (verb == "inventory" || verb == "i") {

            bool hasItems = false;

            cout << "\n";
            cout << "********************************************\n";
            cout << "*              YOUR INVENTORY              *\n";
            cout << "********************************************\n";

            // Checks every item to see whether it has been collected.
            // An itemRoom value of -1 means the item is in the inventory.
            for (int i = 0; i < NUM_ITEMS; i++) {

                if (itemRoom[i] == -1) {
                    cout << "- " << itemNames[i] << endl;
                    hasItems = true;
                }
            }

            // Lets the player know when they have not collected anything.
            if (!hasItems) {
                cout << "Your inventory is empty.\n";
            }

            cout << "********************************************\n";


        // ========================================================
        // MANSION JOURNAL COMMAND
        // ========================================================

        // Lets the player read all the clues they have discovered.
        } else if (verb == "journal" || verb == "j") {

            bool hasClues = false;

            cout << "\n";
            cout << "********************************************\n";
            cout << "*           YOUR MANSION JOURNAL            *\n";
            cout << "********************************************\n";

            // Goes through the clues and displays only the ones found.
            for (int i = 0; i < 2; i++) {

                if (clueFound[i]) {
                    cout << "\nClue #" << i + 1 << endl;
                    cout << journalClues[i] << endl;
                    hasClues = true;
                }
            }

            // If no clues have been found, the journal is empty.
            if (!hasClues) {
                cout << "\nYour journal is empty. Explore the mansion to find clues!\n";
            }

            cout << "\n********************************************\n";


        // ========================================================
        // UNKNOWN COMMAND
        // ========================================================

        // Displays this message if the player enters
        // an unrecognized command.
        } else {

            cout << "I don't understand that command." << endl;
        }
    }


    // ============================================================
    // PART 11: DECORATIVE ENDING SCREENS
    // ============================================================

    // Displays the losing screen if the player picks up a cursed item.
    if (gameLost) {

        cout << "\n";
        cout << "********************************************\n";
        cout << "*                                          *\n";
        cout << "*                 GAME OVER                *\n";
        cout << "*                                          *\n";
        cout << "********************************************\n";

        cout << "\nYou lose. The mansion keeps you forever." << endl;
    }

    // Displays the winning screen if the player unlocks the back door.
    if (gameWon) {

        cout << "\n";
        cout << "********************************************\n";
        cout << "*                                          *\n";
        cout << "*              YOU ESCAPED!                *\n";
        cout << "*                                          *\n";
        cout << "********************************************\n";

        cout << "\nThe door swings open. You escape the mansion. You win!" << endl;
    }


    // ============================================================
    // PART 12: GOODBYE MESSAGE
    // ============================================================

    // Displays a final message after the game ends.
    cout << "\nThanks for playing...\n";
    cout << "Until we meet again, beware the mansion!\n";

    return 0;
}
