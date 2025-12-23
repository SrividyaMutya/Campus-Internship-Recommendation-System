#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_set>
using namespace std;

struct Internship {
    string name;
    vector<string> skills;
    int score;
};

int main() {
    ifstream internshipFile("internships.txt");
    ifstream studentFile("student_skills.txt");

    if (!internshipFile || !studentFile) {
        cout << "Error opening files\n";
        return 0;
    }

    unordered_set<string> studentSkills;
    string skill;

    while (studentFile >> skill) {
        studentSkills.insert(skill);
    }

    vector<Internship> internships;
    string line;

    while (getline(internshipFile, line)) {
        stringstream ss(line);
        Internship in;
        ss >> in.name;
        in.score = 0;

        string req;
        while (ss >> req) {
            in.skills.push_back(req);
            if (studentSkills.count(req))
                in.score++;
        }
        internships.push_back(in);
    }

    cout << "Recommended Internships:\n";
    for (auto &in : internships) {
        cout << in.name;
        for (char &c : in.name) if (c == '_') c = ' ';
        cout << " (Score: " << in.score << ")\n";
    }

    return 0;
}