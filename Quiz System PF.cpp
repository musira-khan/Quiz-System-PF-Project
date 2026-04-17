#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

int choice;
int randomNum;
int numQuestions; 
string userAnswer;
int score;

string topics[7] = {
    "If-Else Statements",
    "Switch",
    "Loops",
    "Functions",
    "Arrays",
    "Dynamic Arrays",
    "Pointers"
};

string topicQuestion[7][10]; 
string topicAnswer[7][10];   

void adminMenu() {
    while (true) {
        cout << "\nAs an admin, you want to:\n";
        cout << "1. Add Questions and Answers\n";
        cout << "2. Edit Questions or Answers\n";
        cout << "3. Delete Questions\n";
        cout << "4. Exit Admin Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                int topicIndex, numQuestionsToAdd;
                cout << "\nSelect the topic to add questions to:\n";
                for (int i = 0; i < 7; i++) {
                    cout << i + 1 << ". " << topics[i] << endl;
                }
                cin >> topicIndex;

                if (topicIndex < 1 || topicIndex > 7) {
                    cout << "Invalid topic selection!\n";
                    continue;
                }
                topicIndex--; 

                cout << "How many questions do you want to add? (Max 10 per topic): ";
                cin >> numQuestionsToAdd;
                if (numQuestionsToAdd < 1 || numQuestionsToAdd > 10) {
                    cout << "Invalid number of questions!\n";
                    continue;
                }

                cin.ignore(); 
                for (int i = 0; i < numQuestionsToAdd; i++) {
                    cout << "Enter Question " << i + 1 << ": ";
                    getline(cin, topicQuestion[topicIndex][i]);
                    cout << "Enter Answer for Question " << i + 1 << ": ";
                    getline(cin, topicAnswer[topicIndex][i]);
                }
                break;
            }

            case 2: {
                int topicIndex, questionIndex;
                cout << "\nSelect the topic to edit questions in:\n";
                for (int i = 0; i < 7; i++) {
                    cout << i + 1 << ". " << topics[i] << endl;
                }
                cin >> topicIndex;

                if (topicIndex < 1 || topicIndex > 7) {
                    cout << "Invalid topic selection!\n";
                    continue;
                }
                topicIndex--;

                cout << "Enter the question number to edit (1-10): ";
                cin >> questionIndex;
                if (questionIndex < 1 || questionIndex > 10) {
                    cout << "Invalid question number!\n";
                    continue;
                }
                questionIndex--; 

                cin.ignore(); 
                cout << "Enter the new Question: ";
                getline(cin, topicQuestion[topicIndex][questionIndex]);
                cout << "Enter the new Answer: ";
                getline(cin, topicAnswer[topicIndex][questionIndex]);
                break;
            }

            case 3: {
                int topicIndex, questionIndex;
                cout << "\nSelect the topic to delete questions from:\n";
                for (int i = 0; i < 7; i++) {
                    cout << i + 1 << ". " << topics[i] << endl;
                }
                cin >> topicIndex;

                if (topicIndex < 1 || topicIndex > 7) {
                    cout << "Invalid topic selection!\n";
                    continue;
                }
                topicIndex--; 

                cout << "Enter the question number to delete (1-10): ";
                cin >> questionIndex;
                if (questionIndex < 1 || questionIndex > 10) {
                    cout << "Invalid question number!\n";
                    continue;
                }
                questionIndex--; 

                topicQuestion[topicIndex][questionIndex] = "";
                topicAnswer[topicIndex][questionIndex] = "";
                cout << "Question deleted successfully!" << endl;
                break;
            }

            case 4:
                cout << "Exiting Admin Menu..." << endl;
                return;

            default:
                cout << "Invalid choice! Try again." << endl;
                break;
        }
    }
}

void userMenu() {
    cout << "\n*** Hello! Let's dive deep into programming! ***\n";
    cout << "Select the topic you want to practice:\n";

    for (int i = 0; i < 7; i++) {
        cout << i + 1 << ". " << topics[i] << endl;
    }
    cin >> choice;

    if (choice < 1 || choice > 7) {
        cout << "INVALID INPUT! Enter your choice in the range 1-7:\n";
        return;
    }

    int topicIndex = choice - 1;
    
    
    bool hasQuestions = false;
    for (int i = 0; i < 10; i++) {
        if (!topicQuestion[topicIndex][i].empty()) {
            hasQuestions = true;
            break;
        }
    }

    if (!hasQuestions) {
        cout << "No questions available for this topic! Please try another topic." << endl;
        return;
    }

    cout << "Enter the number of questions you want to solve (1-10): ";
    cin >> numQuestions;

    if (numQuestions < 1 || numQuestions > 10) {
        cout << "Invalid number of questions! Try again.\n";
        return;
    }

    score = 0; 
    srand(time(0));

    for (int i = 0; i < numQuestions; i++) {
        bool foundQuestion = false;

        while (!foundQuestion) {
            randomNum = rand()%10 + 0;

            if (!topicQuestion[topicIndex][randomNum].empty()) {
                cout << topicQuestion[topicIndex][randomNum] << endl;
                cout << "Your answer: ";
                cin.ignore(); 
                getline(cin, userAnswer);

                if (userAnswer == topicAnswer[topicIndex][randomNum]) {
                    score++;
                }
                foundQuestion = true; 
            }
        }
    }

    cout << "Your total score: " << score << "/" << numQuestions << endl;
}

int main() {
    cout << "\nWELCOME TO .cppsuccess :)\n";

    while (true) {
        cout << "\nYou want to continue as:\n";
        cout << "1. Admin\n2. User\n3. EXIT\n";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 1) {
            adminMenu();
        } else if (choice == 2) {
            userMenu();
        } else if (choice == 3) {
            cout << "Exiting..." << endl;
            return 0;
        } else {
            cout << "Invalid choice! Try again." << endl;
        }
    }
}
