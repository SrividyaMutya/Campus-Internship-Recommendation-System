#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_set>
#include <algorithm>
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
    // Load student skills into unordered_set for O(1) lookup
    unordered_set<string> studentSkills;
    string skill;
    while (studentFile >> skill) {
        studentSkills.insert(skill);
    }
    // Parse internships and calculate match scores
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
    sort(internships.begin(), internships.end(), [](const Internship &a, const Internship &b) {
        return a.score > b.score;
    });
    cout << "Recommended Internships:\n";
    for (auto &in : internships) {
        if (in.score == 0) continue;  // skip zero matches
        for (char &c : in.name) if (c == '_') c = ' ';  // fix BEFORE printing
        cout << in.name << " (Score: " << in.score << ")\n";
    }

    return 0;
}
