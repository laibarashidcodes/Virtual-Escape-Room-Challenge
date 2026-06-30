#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <ctime>
#include <cstdlib>
using namespace std;

string playerName;

void askFeedback(double scoreOrTime, bool isPuzzleGame) {
    string feedback, satisfaction;
    cout << "\nWe'd love to hear your thoughts!\nLeave feedback about the game: ";
    getline(cin, feedback);

    cout << "Were you satisfied with the game? (Satisfied / Unsatisfied): ";
    getline(cin, satisfaction);

    cout << "\n--- Feedback Summary ---\n";
    cout << "Name: " << playerName << "\n";
    if (isPuzzleGame)
        cout << "Puzzle Game Score: " << scoreOrTime << "\n";
    else
        cout << "Object Game Time: " << scoreOrTime << " seconds\n";
    cout << "Feedback: " << feedback << "\n";
    cout << "Satisfaction: " << satisfaction << "\n";
    cout << "------------------------\n";
    cout << "Thanks for your feedback!\n";
}

// ===================== OBJECT INTERACTION CLASSES =====================
class RoomObject {
protected:
    string name, description, hint;
public:
    RoomObject(string n, string d, string h) : name(n), description(d), hint(h) {}

    string getName() const {
        return name;
    }

    void lookAt() {
        cout << "\nYou look at the " << name << ".\n" << description << "\n";
    }

    void interact() {
        cout << "\nYou interact with the " << name << ".\nHint: " << hint << "\n";
    }
};

// SPOOKY MULTI-STAGE OBJECT ESCAPE ROOM WITH GHOST NPC
class Door {
    string correctCode;
public:
    Door(string code) : correctCode(code) {}
    bool unlock(string inputCode) {
        return inputCode == correctCode;
    }
};

class GhostNPC {
    vector<string> phrases = {
        "You shouldn't be here...",
        "I see you... but can you see me?",
        "The code is in the mirror... or is it?",
        "Better be quick...or.... ",
        "A number carved in shadows...",
    };
public:
    void whisper() {
        int index = rand() % phrases.size();
        cout << "\n Ghostly whisper: \"" << phrases[index] << "\"\n";
    }
};

class ObjectEscapeRoom {
    vector<vector<RoomObject>> rooms;
    vector<Door> doors;
    GhostNPC ghost;

public:
    ObjectEscapeRoom() {
        srand(static_cast<unsigned>(time(nullptr)));

        rooms.push_back({
            RoomObject("dusty bookshelf", "\nShelves creak with every step. A cobweb-covered tome reads: 'Only the lost can be found.'", "Search the nines(9) for something out of place..."),
            RoomObject("bloodstained note", "\nThe note reads: 'The code lies beneath the wisdom of the age (36).'", "Check under the oldest-looking book."),
            RoomObject("haunted globe", "\nA spinning globe that never stops. The number (7) is faintly scratched at Antarctica.", "This must be the first code...")
        });
        doors.push_back(Door("9367"));

        rooms.push_back({
            RoomObject("old mirror", "\nA cracked mirror reflects shadows that aren’t yours.", "There’s a number written backwards: 67."),
            RoomObject("trapped trunk", "\nIt growls when opened. Inside: a torn paper with 'use code 76 from reflection'.", "The remaining you may find in the mirror...")
        });
        doors.push_back(Door("7667"));

        rooms.push_back({
            RoomObject("ritual circle", "\nSymbols flicker in and out of sight. In chalk: 5.", "A final seal perhaps?"),
            RoomObject("flickering lantern", "\nThe flame sputters as you draw near. '9 shall set you free,' it whispers.", "The number 9 glows faintly."),
            RoomObject("possessed rag doll", "\nIt stares into your soul. A sewn-in tag says 'The last two digits : 65.'", "It’s not just a toy.")
        });
        doors.push_back(Door("5965"));
    }

    void startGame() {
        clock_t startTime = clock();
        cout << "\n===  Haunted Escape: Object-Based Adventure ===\n";
        for (size_t i = 0; i < rooms.size(); ++i) {
            cout << "\nYou enter Room " << i + 1 << "... The air is thick and cold.\n";
            ghost.whisper();
            bool escapedRoom = false;
            while (!escapedRoom) {
                cout << "\nObjects in the room:" << endl;
                for (size_t j = 0; j < rooms[i].size(); ++j) {
                    cout << j + 1 << ". Inspect " << rooms[i][j].getName() << endl;
                }
                cout << rooms[i].size() + 1 << ". Try the door" << endl;

                cout << "Choose an action: ";
                string choice;
                cin >> choice;
                cin.ignore();

                if (!isdigit(choice[0])) {
                    cout << "Invalid input. Try again.\n";
                    continue;
                }

                int selected = stoi(choice) - 1;
                if (selected >= 0 && selected < (int)rooms[i].size()) {
                    rooms[i][selected].lookAt();
                    cout << "Interact? (y/n): ";
                    char interactChoice;
                    cin >> interactChoice;
                    cin.ignore();
                    if (tolower(interactChoice) == 'y') {
                        rooms[i][selected].interact();
                        if (rand() % 3 == 0) ghost.whisper();
                    }
                } else if (selected == (int)rooms[i].size()) {
                    cout << "Enter the four digit code(remember the sequence..): ";
                    string code;
                    cin >> code;
                    cin.ignore();
                    if (doors[i].unlock(code)) {
                        cout << "\n? The door creaks open... you advance!\n";
                        cout<<R"(  
                             _           _     __                         
      /\  /\_ _ _   _ _ _ | |_ _  _| |   /\_  _ _ _ _ _   _ 
     / // / _` | | | | ' \| _/ _ \/ _` |  /\/ _|/ _/ ` | ' \ / _ \
    / _  / (| | || | | | | ||  _/ (| | //\_ \ (| (| | |) |  _/
    \/ // \,|\_,|| ||\_\_|\,| \_/|_/\_\,| ._/ \__|
                                                          |_|              )";
                        escapedRoom = true;
                    } else {
                        cout << "\n? The door resists. The room seems to darken...\n";
                        ghost.whisper();
                    }
                } else {
                    cout << "Invalid action. Try again.\n";
                }
            }
        }

        clock_t endTime = clock();
        double timeTaken = double(endTime - startTime) / CLOCKS_PER_SEC;
        cout << "\n You escaped all the haunted rooms in " << timeTaken << " seconds!\n";
        askFeedback(timeTaken, false);
    }
};

// ===================== PUZZLE-BASED ROOM CLASSES =====================

class Question {
public:
    string puzzle;
    vector<string> options;
    string correctAnswer;
    vector<string> hints;

    Question(string p, vector<string> opts, string ans, vector<string> h)
        : puzzle(p), options(opts), correctAnswer(ans), hints(h) {}
};

class Room {
protected:
    vector<Question> questions;
    int maxAttempts;
    int timeLimit;

public:
    Room(vector<Question> qList, int attempts = 3, int timeL = 30)
        : questions(qList), maxAttempts(attempts), timeLimit(timeL) {}

    virtual void displayRoomInfo() const = 0;

    void setTimeLimit(int limit) {
        timeLimit = limit;
    }

    virtual bool play() {
        for (Question& q : questions) {
            cout << "\n Spooky Puzzle: " << q.puzzle << endl;
            for (size_t i = 0; i < q.options.size(); ++i) {
                cout << i + 1 << ". " << q.options[i] << endl;
            }

            int attempts = 0;
            int hintIndex = 0;
            string userAnswer;
            time_t startTime = time(0);

            while (attempts < maxAttempts) {
                time_t currentTime = time(0);
                int elapsed = difftime(currentTime, startTime);

                if (elapsed >= timeLimit) {
                    cout << "\n Time's up! The spirits grow restless...\n";
                    return false;
                }

                cout << "\n Choose wisely: \n";
                cout << "Type 1-" << q.options.size() << " for your answer or 'h' for a haunted hint: ";
                getline(cin, userAnswer);

                if (userAnswer == "h" || userAnswer == "H") {
                    if (hintIndex < q.hints.size()) {
                        cout << "Hint: " << q.hints[hintIndex++] << endl;
                    } else {
                        cout << "No more whispers from the shadows...\n";
                    }
                    continue;
                }

                int answerIndex = stoi(userAnswer) - 1;
                if (answerIndex >= 0 && answerIndex < (int)q.options.size()) {
                    if (q.options[answerIndex] == q.correctAnswer) {
                        cout << " Correct! You hear a door creak open...\n";
                        break;
                    } else {
                        cout << " Wrong... a cold breeze chills your spine.\n";
                        attempts++;
                    }
                } else {
                    cout << " Invalid answer. Choose 1-" << q.options.size() << " or 'h'.\n";
                }

                if (attempts == maxAttempts) {
                    cout << " The correct answer was: " << q.correctAnswer << "... Shadows close in...\n";
                    return false;
                }
            }
        }
        return true;
    }

    virtual ~Room() {}
};

class RiddleRoom : public Room {
public:
    RiddleRoom() : Room({
        Question(
            "What has hands but never claps... yet watches you in the dark?",
            {"Clock of doom", "Ghoul monkey", "Cursed fan", "Possessed robot"},
            "Clock of doom",
            {"It ticks... always watching.", "Tells time, never touches."}
        ),
        Question(
            "It soaks in sorrow, it dries your fears — what am I?",
            {"Storm cloud", "Bloody towel", "River ghost", "Sun's embrace"},
            "Bloody towel",
            {"Used after a bath of terror.", "Absorbs what it never releases."}
        ),
        Question(
            "The more you take, the more the shadows follow. What are they?",
            {"Time loops", "Footsteps in dust", "Spectral echoes", "Fleeting breath"},
            "Footsteps in dust",
            {"Think about movement through the haunted halls.", "Left behind with every fleeing step."}
        ),
        Question(
            "A head to scream, a tail to sting, but no body to rot — what am I?",
            {"Decapitated coin", "Banshee fang", "Dead comet", "Silver hairpin"},
            "Decapitated coin",
            {"Flip me to decide your doom.", "Often used in twisted fate games."}
        ),
        Question(
            "I visit a moment, twice in a whisper, but never in a century. What am I?",
            {"Ghastly blink", "Cursed moon", "The letter M", "Vanishing echo"},
            "The letter M",
            {"Look between the shadows of the words.", "Focus on the letters, not the ghosts."}
        )
    }) {}

    void displayRoomInfo() const override {
    	cout<<"You have escaped the MATH ROOM...."<<endl;
        cout << "Next room:   \n ** RIDDLE ROOM ** - Whispers echo behind the riddles...\n";
    }
};
class MathRoom : public Room {
public:
    MathRoom() : Room({
        Question(
            "Seven candles flicker in a dark hall. Two are blown out by a cold breath. How many still burn?",
            {"5", "2", "7", "None"},
            "5",
            {"Only two were extinguished.", "How many remain lit, not total."}
        ),
        Question(
            "A mirror multiplies me into infinite shadows. I vanish when squared. What number am I?",
            {"0", "1", "-1", "Infinity"},
            "0",
            {"Anything times me... becomes nothing.", "I am the void in math."}
        ),
        Question(
            "A cursed sequence: 2, 6, 12, 20, 30... What comes next?",
            {"36", "42", "40", "56"},
            "42",
            {"Look at the gaps. They grow eerily even.", "Add 4, then 6, then 8... next is?"}
        ),
        Question(
            "I whisper ‘1 = 5, 2 = 25, 3 = 325...’ What then is 5?",
            {"1", "54325", "5", "None of the above"},
            "54325",
            {"It’s a trick. The first line tells all.", "The answer is hidden in the riddle."}
        ),
        Question(
            "In a haunted maze, you take half the distance each time. When do you reach the end?",
            {"Never", "Eventually", "Depends", "After 10 moves"},
            "Never",
            {"Half of half of half... do you ever reach?", "The path never ends."}
        )
    }) {}

    void displayRoomInfo() const override {
        cout << "You Entered:   \n*** MATH ROOM *** - Numbers bleed down the walls...\n";
    }
};

class LogicRoom : public Room {
public:
    LogicRoom() : Room({
        Question(
            "You hear: 'All but 9 have vanished into the dark.' How many souls remain?",
            {"0", "9", "8", "17"},
            "9",
            {"All but 9... means 9 still stay.", "Don't overthink the haunting."}
        ),
        Question(
            "A plane crashes on the border of shadow and light. Where do they bury the survivors?",
            {"In the dark", "In the light", "Nowhere", "At the border"},
            "Nowhere",
            {"They still breathe... barely.", "Survivors are not buried."}
        ),
        Question(
            "It stares back at you, but doesn’t live. Tells no lies, but reveals all. What is it?",
            {"Haunted mirror", "Ghost", "Photograph", "Eyes of the dead"},
            "Haunted mirror",
            {"Always reflects truth.", "But never speaks."}
        ),
        Question(
            "Two’s company, three’s a crowd... what are four and five?",
            {"Nine", "Chaos", "Ten", "Family"},
            "Nine",
            {"Just simple cursed math.", "Add them... if you dare."}
        ),
        Question(
            "You hold your right hand... in what?",
            {"Mirror", "Your left hand", "Your fate", "Your mind"},
            "Your left hand",
            {"You can't hold your right hand in itself.", "Try it physically, if you dare."}
        )
    }) {}

    void displayRoomInfo() const override {
    	cout<<"You have escaped the RIDDLE ROOM...."<<endl;
        cout << "Next room:  \n*** LOGIC ROOM **** - Shadows twist logic into riddles...\n";
    }
};


class PuzzleEscapeGame {
    vector<unique_ptr<Room>> rooms;
    int score;
public:
    PuzzleEscapeGame() : score(0) {
        rooms.push_back(unique_ptr<Room>(new MathRoom()));
        rooms.push_back(unique_ptr<Room>(new RiddleRoom()));
        rooms.push_back(unique_ptr<Room>(new LogicRoom()));
    }

    void startGame();
};

void PuzzleEscapeGame::startGame() {
    cout << "\n====  Spooky Puzzle Escape Game  ====\n" << endl;
    for (auto& room : rooms) {
        room->displayRoomInfo();

        int userTime;
        cout << "Enter time limit (in seconds) for this puzzle: ";
        cin >> userTime;
        cout << "\n You better answer all the questions within the time limit... or else...\n";
        cin.ignore();

        room->setTimeLimit(userTime);

        if (room->play()) {
            score += 10;
            cout << " Score: " << score << "\n";
        } else {
            cout << R"(
   _                         _                 
  / _ \_ _ _ _ _   _    /_\_   __ _ __ 
 / /\/ _` | ' ` _ \ / _ \  //  //\ \ / / _ \ '__|
/ /\\ (| | | | | | |  _/ / \//  \ V /  __/ |   
\_/\,|| || ||\_| \_/    \/ \_|_|   

         The spirits claimed another soul... 
)" << endl;
            cout << " Final Score: " << score << "\n";
            askFeedback(score, true);
            return;
        }
    }

    cout << R"(
                  _    _ _       
/\/\_  _   _  / / /\ \ ()_ __  
\_ / _ \| | | | \ \/  \/ / | ' \ 
 / \ () | || |  \  /\  /| | | | |
 \/\_/ \,|   \/  \/ ||| |_| 

           VICTORY! 
)" ;
    cout << "\n" << playerName << "! You escaped all rooms!\n";
    cout << " Final Score: " << score << "\n";
    askFeedback(score, true);
}

// =========================== MAIN ===========================
int main() {
    cout << R"(
   ('-.    .-')                ('-.      _ (`-.    ('-.         _  .-')                            _   .-')    
 (  OO)  ( OO ).             ( OO ).-. ( (OO  ) _(  OO)       ( \( -O )                          ( '.( OO )  
(,------.()---\)   .-----.  / . --. /_.`     \(,------.       ,------.  .-'),-----.  .-'),-----. ,--.   ,--.)
 |  .---'/    _ |   '  .--./  | \-.  \(__...--'' |  .---'       |   /`. '( OO'  .-.  '( OO'  .-.  '|   `.'   | 
 |  |    \  :` `.   |  |('-..-'-'  |  ||  /  | | |  |           |  /  | |/   |  | |  |/   |  | |  ||         | 
(|  '--.  '..`''.) /) |OO  )\| |.'  ||  |.' |(|  '--.        |  |.' |\) |  |\|  |\) |  |\|  ||  |'.'|  | 
 |  .--' .-.)   \ ||  |`-'|  |  .-.  ||  .__.' |  .--'        |  .  '.'  \ |  | |  |  \ |  | |  ||  |   |  | 
 |  `---.\       /(_'  '--'\  |  | |  ||  |      |  `---.       |  |\  \    `'  '-'  '   `'  '-'  '|  |   |  | 
 ------' `-----'    `-----'  `--' `--'--'      `------'       `--' '--'     `-----'      `-----' `--'   `--' 
)";

    cout << "===== Welcome to the Haunted Escape Room Challenge =====\n";

    string playAgain;
    do {
        playerName.clear();
        cin.clear();
        cin.ignore();
        cout << "Your name: ";
        getline(cin, playerName);

        int choice;
        cout << "\nChoose Game Mode:\n1. Spookie Puzzle Game\n2. Haunted Object Game\nEnter your choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            cout << "I see you wish to test your intelligence........\nHEHEHEE...";
            PuzzleEscapeGame game;
            game.startGame();
        } else if (choice == 2) {
            ObjectEscapeRoom room;
            room.startGame();
        } else {
            cout << "Invalid choice.\n";
        }

        cout << "\nWould you like to play again? (yes/no): ";
        getline(cin, playAgain);

    } while (playAgain == "yes" || playAgain == "Yes" || playAgain == "y");

    cout << "\nThanks for playing the ULTIMATE Escape Room Challenge, " << playerName << "! Goodbye!\n";
    return 0;
}