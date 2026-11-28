#ifndef LAB7_PROJECTMANAGEMENT_H
#define LAB7_PROJECTMANAGEMENT_H

#include <map>
#include <string>
#include <algorithm>
#include <fstream>
#include <exception>
#include <vector>
#include <iostream>

using std::map, std::string, std::vector, std::pair, std::fstream, std::iterator,
        std::cin, std::cout, std::endl, std::logic_error;

class ProjectManagement {
    private:
        map<string, vector<pair<string, bool>>> Projects;
        inline static int count = 0;

    public:
        ProjectManagement();

        explicit ProjectManagement(const string& project_name);
        ProjectManagement(const string& project_name, const string& descr_);
        ProjectManagement(const ProjectManagement& other) = default;

        ~ProjectManagement() = default;

        ProjectManagement& operator=(const ProjectManagement& other) = default;

        void addTask(const string& project_name, const string& descr_);
        void deleteTask(const string& project_name, const string& descr_);

        void addProject(const string& project_name);
        void deleteProject(const string& project_name);

        void changeCond_(const string& project_name, const string& task_name);
        void changeCond_(const string& project_name, const string& task_name, bool cond_);

        friend std::istream& operator>>(std::istream& in, ProjectManagement& pm);

        void showTasks(const string& project_name) const;
        void showProjects() const;

        auto& operator[](const string& project_name) {
            return Projects[project_name];
        }

};


#endif