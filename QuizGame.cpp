#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <thread>
#include <conio.h>
using namespace std;
string questions[50];
string choices[50][4];
char answers[50];
int totalQs = 0;
string player;

void showMenu();
void playGame();
void showScores();
void loadFile(string filename);
void playQuiz(string level);
void useHelp(int& helps, int& timeLeft, string& qText, string opts[], char& rightAns);
void showResult(int score, int right, int wrong);
void saveScore(int points);
void saveLog(string name, int points, int right, int wrong);
char getAnswerWithTimer(int timeLimit, bool& timeout);

int main() {
    int option;

    cout << "-----------------------------------------\n";
    cout << "             QUIZ GAME (:\n";
    cout << "-----------------------------------------\n\n";

    cout << "Please enter your name: ";
    getline(cin, player);

    do {
        showMenu();
        cout << "Choose option (1-4): ";
        cin >> option;
        cin.ignore();

        switch (option) {
        case 1:
            playGame();
            break;
        case 2:
            showScores();
            break;
        case 3:
            cout << "\nThis shows your wrong questions\n";
            cout << "Bro learn from mistakes (:\n";
            break;
        case 4:
            cout << "\nThanks for playing, " << player << "!\n";
            cout << "Hope you enjoyed it (: Buahahahaha\n";
            break;
        default:
            cout << " Wrong choice. Try 1-4 only.\n";
        }

        if (option != 4) {
            cout << "\nPress Enter to go back...";
            cin.get();
        }

    } while (option != 4);

    return 0;
}

void showMenu() {
    system("cls");
    cout << "*****************************************\n";
    cout << "           MAIN MENU\n";
    cout << "*****************************************\n";
    cout << "1. Start New Quiz\n";

    cout << "2. Check High Scores\n";
    cout << "3. See Wrong Answers\n";
    cout << "4. Exit Game\n";
    cout << "*****************************************\n";
}
void playGame() {
    system("cls");
    cout << "Choose your topic:\n";
    cout << "-------------------\n";
    cout << "1. Science\n";
    cout << "2. Computers\n";
    cout << "3. Sports\n";
    cout << "4. History\n";
    cout << "5. IQ Puzzles\n";
    cout << "-------------------\n";

    int topic;
    cout << "Enter choice (1-5): ";
    cin >> topic;
    cin.ignore();
    string file;
    if (topic == 1) file = "science.txt";
    else if (topic == 2) file = "computer.txt";
    else if (topic == 3) file = "sports.txt";
    else if (topic == 4) file = "history.txt";
    else if (topic == 5) file = "iq.txt";
    else {
        cout << "Wrong topic number!\n";
        return;
    }
    loadFile(file);
    if (totalQs == 0) {
        cout << "Sorry, no questions found!\n";
        return;
    }
    system("cls");
    cout << "Select difficulty:\n";
    cout << "-------------------\n";
    cout << "1. Easy (Basic questions)\n";
    cout << "2. Medium (Somewhat tricky)\n";
    cout << "3. Hard (Expert level)\n";
    cout << "-------------------\n";
    int diff;
    cout << "Enter (1-3): ";
    cin >> diff;
    cin.ignore();
    string level;
    if (diff == 1) level = "Easy";
    else if (diff == 2) level = "Medium";
    else if (diff == 3) level = "Hard";
    else {
        cout << "Set to Easy by default.\n";
        level = "Easy";
    }
    playQuiz(level);
}
void loadFile(string filename) {
    ifstream file(filename);
    totalQs = 0;
    if (!file) {
        cout << "Error: Couldn't open " << filename << endl;
        return;
    }
    string text;
    int count = 0;
    while (getline(file, text) && count < 50) {
        if (text.empty()) continue;
        questions[count] = text;
        for (int i = 0; i < 4; i++) {
            if (getline(file, text)) {
                choices[count][i] = text;
            }
        }
        if (getline(file, text)) {
            answers[count] = text[0];
        }
        count++;
    }
    totalQs = count;
    file.close();
    cout << "Loaded " << count << " questions!\n";
}

char getAnswerWithTimer(int timeLimit, bool& timeout) {
    char answer = '\0';
    timeout = false;

    auto start = chrono::steady_clock::now();

    while (_kbhit()) _getch();

    for (int i = timeLimit; i >= 0; i--) {
        cout << "\rTime remaining: " << i << " seconds    ";
        cout.flush();

        if (_kbhit()) {
            answer = _getch();
            if (answer >= 'a' && answer <= 'z') {
                answer = toupper(answer);
            }
            cout << "\n"; 
            return answer;
        }

        if (i == 0) {
            timeout = true;
            cout << "\n\nTime's up!\n";
            return '\0';
        }

        this_thread::sleep_for(chrono::seconds(1));
    }

    return '\0';
}

void playQuiz(string level) {
    system("cls");
    cout << "*****************************************\n";
    cout << "         QUIZ TYPE - " << level << " mode\n";
    cout << "*****************************************\n";
    int score = 0;
    int right = 0;
    int wrong = 0;
    int combo = 0;
    int helps = 2;
    bool usedFifty = false;
    bool usedSkip = false;
    cout << "You have " << helps << " helps available!\n";
    cout << "Type 'H' during question for help options\n";
    cout << "You have 10 seconds for each question!\n\n";

    int qToShow = (totalQs < 10) ? totalQs : 10;
    for (int i = 0; i < qToShow; i++) {
        cout << "\nQuestion " << (i + 1) << "/" << qToShow << endl;
        cout << "-----------------------------------------\n";
        cout << questions[i] << "\n\n";
        cout << "Options:\n";
        for (int j = 0; j < 4; j++) {
            cout << char('A' + j) << ". " << choices[i][j] << endl;
        }
        cout << "\n-----------------------------------------\n";
        cout << "Score: " << score << " | Combo: " << combo << "x | Helps: " << helps << endl;

        bool timeout = false;
        char user = getAnswerWithTimer(10, timeout);

        if (timeout) {
            cout << "\nTime's up! Moving to next question.\n";
            wrong++;
            combo = 0;
            int lose;
            if (level == "Easy") lose = 1;
            else if (level == "Medium") lose = 2;
            else lose = 3;

            score -= lose;
            cout << "Lost " << lose << " points\n";

            ofstream save("progress.txt");
            if (save) {
                save << player << endl;
                save << score << endl;
                save << right << endl;
                save << wrong << endl;
                save.close();
            }

            if (i < qToShow - 1) {
                cout << "\nPress Enter for next question...";
                cin.ignore(); 
                cin.get();
                system("cls");
                cout << "+++++++++++++++++++++++++++++++++++++++++\n";
                cout << "         QUIZ TIME - " << level << " MODE\n";
                cout << "+++++++++++++++++++++++++++++++++++++++++\n";
            }
            continue;
        }

        if (user == 'H') {
            if (helps > 0) {
                useHelp(helps, i, questions[i], choices[i], answers[i]);
                i--;
                continue;
            }
            else {
                cout << "No helps left!\n";
                i--;
                continue;
            }
        }

        if (user < 'A' || user > 'D') {
            cout << "\nInvalid input! Please enter A, B, C, or D.\n";
            i--;
            continue;
        }

        if (user == answers[i]) {
            cout << "\n Correct! Mashallah!\n";
            right++;
            combo++;
            if (level == "Easy") score += 2;
            else if (level == "Medium") score += 4;
            else if (level == "Hard") score += 6;
            if (combo == 3) {
                score += 5;
                cout << " 3-in-a-row! +5 bonus!\n";
            }
            if (combo == 5) {
                score += 15;
                cout << " 5-in-a-row! +15 bonus!\n";
            }
        }
        else {
            cout << "\n Wrong Bro cheee! Right answer: " << answers[i] << endl;
            wrong++;
            combo = 0;
            int lose;
            if (level == "Easy") lose = 1;
            else if (level == "Medium") lose = 2;
            else lose = 3;

            score -= lose;
            cout << "Lost " << lose << " points\n";
        }

        ofstream save("progress.txt");
        if (save) {
            save << player << endl;
            save << score << endl;
            save << right << endl;
            save << wrong << endl;
            save.close();
        }

        if (i < qToShow - 1) {
            cout << "\nPress Enter for next question...";
            cin.ignore(); 
            cin.get();
            system("cls");
            cout << "+++++++++++++++++++++++++++++++++++++++++\n";
            cout << "         QUIZ TIME - " << level << " MODE\n";
            cout << "+++++++++++++++++++++++++++++++++++++++++\n";
        }
    }

    showResult(score, right, wrong);
    saveScore(score);
    saveLog(player, score, right, wrong);

    cout << "\nPress Enter to return to main menu...";
    cin.ignore();
    cin.get();
}
void useHelp(int& helps, int& qNum, string& qText, string opts[], char& rightAns) {
    system("cls");
    cout << "Help options (:\n";
    cout << "-------------\n";
    int choice;
    cout << "1. 50/50 (remove 2 wrong answers)\n";
    cout << "2. Skip this question\n";
    cout << "3. +10 seconds (not implemented here)\n";
    cout << "4. Cancel\n";
    cout << "-------------\n";
    cout << "Choose (1-4): ";
    cin >> choice;
    cin.ignore();
    if (choice == 1) {
        helps--;
        cout << "\n50/50 used! Removing 2 wrong options...\n";
        int removed = 0;
        for (int i = 0; i < 4 && removed < 2; i++) {
            char option = 'A' + i;
            if (option != rightAns) {
                opts[i] = "[REMOVED]";
                removed++;
            }
        }
    }
    else if (choice == 2) {
        helps--;
        cout << "\nQuestion skipped Bravo Boss Wow!\n";
        qNum++;
    }
    else if (choice == 3) {
        helps--;
        cout << "\n+10 seconds added!\n";
    }
    else if (choice == 4) {
        cout << "\nHelp cancelled ):\n";
    }
    cout << "\nPress Enter to continue...";
    cin.get();
}
void showResult(int score, int right, int wrong) {
    system("cls");
    cout << "=========================================\n";
    cout << "          QUIZ COMPLETE!\n";
    cout << "=========================================\n\n";

    cout << "Player: " << player << endl;
    cout << "Final Score: " << score << " points" << endl;
    cout << "Correct: " << right << endl;
    cout << "Wrong: " << wrong << endl;

    float percent = 0;
    if (right + wrong > 0) {
        percent = (float(right) / (right + wrong)) * 100;
    }
    cout << "Accuracy: " << percent << "%\n\n";
    cout << "Performance: ";
    if (percent >= 90) {
        cout << "EXCELLENT! Mashallah Brother *****\n";
    }
    else if (percent >= 70) {
        cout << "VERY GOOD! (: ****\n";
    }
    else if (percent >= 50) {
        cout << "Good! ***\n";
    }
    else if (percent >= 30) {
        cout << "Guzara Ho raha bro **\n";
    }
    else {
        cout << "TRY AGAIN ): *\n";
    }

    cout << "\n---------------------------------------\n";
}
void saveScore(int points) {
    ofstream file("highscores.txt", ios::app);

    if (file) {
        file << player << " " << points << endl;
        file.close();
        cout << "\nScore saved to highscores.txt\n";
    }
}
void showScores() {
    system("cls");
    cout << "TOP SCORES:\n";
    cout << "-----------\n";
    ifstream file("highscores.txt");
    if (!file) {
        cout << "No scores yet!\n";
        return;
    }
    string name;
    int score;
    int rank = 1;
    while (file >> name >> score) {
        cout << rank << ". " << name << " - " << score << " pts\n";
        rank++;
        if (rank > 10) break;
    }
    file.close();
}
void saveLog(string name, int points, int right, int wrong) {
    ofstream file("quizlog.txt", ios::app);
    if (file) {
        file << "--------------------------\n";
        file << "Player: " << name << "\n";
        file << "Score: " << points << "\n";
        file << "Right/Wrong: " << right << "/" << wrong << "\n";
        file << "Date: Today\n";
        file << "--------------------------\n\n";
        file.close();
    }
}