#include <iostream>   // Provides basic input and output (cin, cout)
#include <string>     // Enables use of the string data type for text
using namespace std;  // So you can write cout instead of std::cout

// ============================================
// CONSTANTS
// ============================================

// Maximum number of tasks that can be stored in the list
const int MAX_TASKS = 100;

// ============================================
// MAIN PROGRAM
// ============================================
int main() {

    // Array to store task descriptions (each task is a string)
    string tasks[MAX_TASKS];

    // Array to track whether each task is done (true = completed, false = not done)
    bool done[MAX_TASKS] = { false };

    // Keeps track of how many tasks have been added so far
    int taskCount = 0;

    // Menu input variable
    int choice;

    // Variables for user input during task operations
    int taskNumber, deleteIndex;

    // Display startup info
    cout << "===== MAXIMUM NUMBER OF TASKS: " << MAX_TASKS << " =====\n";

    // ============================================
    // MAIN LOOP — runs until user chooses to exit
    // ============================================
    while (true) {

        // Display the main menu every time the loop starts
        cout << "\n=== TO-DO LIST MENU ===\n";
        cout << "1. Add Task\n";
        cout << "2. View Tasks\n";
        cout << "3. Mark Task as Done\n";
        cout << "4. Delete Task\n";  // Menu option 4 — delete a specific task
        cout << "5. Exit\n";
        cout << "Enter your choice: ";

        // Get the user’s choice
        cin >> choice;

        // Ignore any leftover newline characters before using getline()
        cin.ignore();

        // ============================================
        // SWITCH — handles menu logic
        // ============================================
        switch (choice) {

            // ------------------------------
            // CASE 1: Add a new task
            // ------------------------------
        case 1:
            // Check if we have space for more tasks
            if (taskCount < MAX_TASKS) {
                cout << "Enter task: ";

                // Use getline to capture a full sentence (including spaces)
                getline(cin, tasks[taskCount]);

                // Mark the new task as not done
                done[taskCount] = false;

                // Increase task count
                taskCount++;

                cout << "Task added!\n";
            }
            else {
                // If task limit reached, show message
                cout << "Task list is full!\n";
            }
            break;

            // ------------------------------
            // CASE 2: View all tasks
            // ------------------------------
        case 2:
            if (taskCount == 0) {
                // If no tasks have been added yet
                cout << "No tasks yet.\n";
            }
            else {
                // Display all tasks in order
                cout << "\n=== Your Tasks ===\n";

                // Loop through all tasks
                for (int i = 0; i < taskCount; i++) {

                    // Display task number, completion status, and text
                    // Ternary operator -> if done[i] is true, print "✓", else print a blank space
                    cout << i + 1 << ". [" << (done[i] ? "✓" : " ") << "] " << tasks[i] << "\n";
                }
            }
            break;

            // ------------------------------
            // CASE 3: Mark a task as done
            // ------------------------------
        case 3:
            cout << "Enter task number to mark as done: ";
            cin >> taskNumber;

            // Check if the entered task number is valid
            if (taskNumber >= 1 && taskNumber <= taskCount) {
                // Mark the selected task as done (index - 1 because arrays start from 0)
                done[taskNumber - 1] = true;
                cout << "Task marked as done!\n";
            }
            else {
                // Invalid input error handling
                cout << "Invalid task number.\n";
            }
            break;

            // ------------------------------
            // CASE 4: Delete a task
            // ------------------------------
        case 4:
            cout << "Enter task number to delete: ";
            cin >> deleteIndex;

            // Validate the task number
            if (deleteIndex >= 1 && deleteIndex <= taskCount) {

                // Shift every task after the deleted one one position to the left
                // This effectively removes the selected task
                for (int i = deleteIndex - 1; i < taskCount - 1; i++) {
                    tasks[i] = tasks[i + 1]; // Move the next task up
                    done[i] = done[i + 1];   // Move the next task’s status up
                }

                // Reduce total task count after deletion
                taskCount--;

                cout << "Task deleted!\n";
            }
            else {
                cout << "Invalid task number.\n";
            }
            break;

            // ------------------------------
            // CASE 5: Exit the program
            // ------------------------------
        case 5:
            cout << "Goodbye!\n";
            return 0;  // End the program

            // ------------------------------
            // DEFAULT CASE: Invalid choice
            // ------------------------------
        default:
            cout << "Invalid choice. Try again.\n";
        }
    }

    // Although this line is never reached, we include it for completeness
    return 0;
}
