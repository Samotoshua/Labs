#include "ProjectManagement.h"

int main() {
    ProjectManagement MyProjects;

    int option;
    string projectName;
    string taskName;

    cout << "Project Manager 2000" << endl;

    do {
        cout << "\nChoose your option:\n"
                "1 - addProject\n"
                "2 - addTask\n"
                "3 - changeTaskCondition\n"
                "4 - showProjects\n"
                "5 - showTasks\n"
                "6 - deleteTask\n"
                "7 - deleteProject\n"
                "8 - Load projects from file\n"
                "0 - Exit\n";

        if (!(cin >> option))
            return 1;

        try {
            switch (option) {
                case 1:
                    cout << "Enter project name: ";
                    cin >> projectName;

                    MyProjects.addProject(projectName);
                    break;

                case 2:
                    cout << "Enter project name: ";
                    cin >> projectName;

                    cout << "Enter task name: ";
                    cin >> taskName;

                    MyProjects.addTask(projectName, taskName);
                    break;

                case 3:
                    cout << "Enter project name: ";
                    cin >> projectName;

                    cout << "Enter task name: ";
                    cin >> taskName;

                    MyProjects.changeCond_(projectName, taskName);
                    break;

                case 4:
                    MyProjects.showProjects();
                    break;

                case 5:
                    cout << "Enter project name: ";
                    cin >> projectName;

                    MyProjects.showTasks(projectName);
                    break;

                case 6:
                    cout << "Enter project name: ";
                    cin >> projectName;

                    cout << "Enter task name: ";
                    cin >> taskName;

                    MyProjects.deleteTask(projectName, taskName);
                    break;

                case 7:
                    cout << "Enter project name: ";
                    cin >> projectName;

                    MyProjects.deleteProject(projectName);
                    break;

                case 8: {
                    string fileName;

                    cout << "Enter file name: ";
                    cin >> fileName;

                    std::ifstream file(fileName);

                    if (!file.is_open())
                        throw std::runtime_error("File not found!");

                    file >> MyProjects;

                    file.close();

                    cout << "Projects loaded successfully!" << endl;
                    break;
                }

                case 0:
                    cout << "Goodbye!" << endl;
                    break;

                default:
                    throw logic_error("Invalid option!");
            }
        }
        catch (const std::exception& error) {
            cout << "ERROR: " << error.what() << endl;
        }

    } while (option != 0);

    return 0;
}