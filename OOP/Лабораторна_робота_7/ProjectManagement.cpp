#include "ProjectManagement.h"

ProjectManagement::ProjectManagement() : Projects{} {}

ProjectManagement::ProjectManagement(const string& project_name) {
    Projects.insert({project_name, {}});
}

ProjectManagement::ProjectManagement(const string& project_name, const string& descr_) {
    Projects.insert({project_name, {{descr_, false}}});
}

void ProjectManagement::addTask(const string& project_name,
                                const string& descr_) {
    if (!Projects.contains(project_name))
        throw logic_error("Project not found!");

    auto &tasks = Projects[project_name];

    auto it = std::find_if(tasks.begin(), tasks.end(),
        [&descr_](const pair<string, bool>& task) {
            return task.first == descr_;
        });

    if (it != tasks.end())
        throw logic_error("Task already exists!");

    tasks.emplace_back(descr_, false);

    cout << "Task added successfully!" << endl;
}

void ProjectManagement::deleteTask(const string& project_name,
                                   const string& descr_) {
    if (!Projects.contains(project_name))
        throw logic_error("Project not found!");

    auto &tasks = Projects[project_name];

    vector<pair<string, bool>>::iterator it;

    for (it = tasks.begin(); it != tasks.end(); ++it) {
        if (it->first == descr_) {
            tasks.erase(it);

            cout << "Task deleted successfully!" << endl;
            return;
        }
    }

    throw logic_error("Task not found!");
}
void ProjectManagement::addProject(const string& project_name) {
    if (!Projects.insert({project_name, {}}).second)
        throw logic_error("Project already exists!");

    cout << "Project added successfully!" << endl;
}

void ProjectManagement::deleteProject(const string& project_name) {
    if (!Projects.erase(project_name))
        throw logic_error("Project not found!");

    cout << "Project deleted successfully!" << endl;
}

void ProjectManagement::changeCond_(const string& project_name, const string& task_name) {
    if (!Projects.contains(project_name))
        throw logic_error("Project not found!");

    for (auto &task : Projects[project_name]) {
        if (task.first == task_name) {
            task.second = !task.second;

            cout << "Task condition changed successfully!" << endl;
            return;
        }
    }

    throw logic_error("Task not found!");
}

void ProjectManagement::changeCond_(const string& project_name, const string& task_name, bool cond_) {
    if (!Projects.contains(project_name))
        throw logic_error("Project not found!");

    for (auto &task : Projects[project_name]) {
        if (task.first == task_name) {
            task.second = cond_;

            cout << "Task condition set successfully!" << endl;
            return;
        }
    }

    throw logic_error("Task not found!");
}

std::istream& operator>>(std::istream& in, ProjectManagement& pm) {
    int projectCount;
    int taskCount;
    string projectName;
    string taskName;
    bool condition;

    if (!(in >> projectCount) || projectCount < 0)
        throw std::runtime_error("Invalid project count!");

    map<string, vector<pair<string, bool>>> temp;

    for (int i = 0; i < projectCount; i++) {

        if (!(in >> projectName >> taskCount) || taskCount < 0)
            throw std::runtime_error("Invalid project data!");

        temp.insert({projectName, {}});

        for (int j = 0; j < taskCount; j++) {

            if (!(in >> taskName >> condition))
                throw std::runtime_error("Invalid task data!");

            temp[projectName].emplace_back(taskName, condition);
        }
    }

    pm.Projects = temp;

    return in;
}

void ProjectManagement::showProjects() const {
    for (auto &p : Projects) {
        cout << p.first << endl;
    }
}

void ProjectManagement::showTasks(const string& project_name) const {
    if (!Projects.contains(project_name))
        throw logic_error("Project not found!");

    const auto &tasks = Projects.at(project_name);

    if (tasks.empty()) {
        cout << "Project has no tasks!" << endl;
        return;
    }

    cout << "Project: " << project_name << endl;

    for (const auto &task : tasks) {
        cout << task.first << " - " << (task.second ? "Completed" : "Not completed") << endl;
    }
}
