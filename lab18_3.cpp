#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include<cstdio>

using namespace std;

struct student {
    string name;
    int id;
    char gender;
    float gpa;
};

struct course {
    string name;
    int id;
    vector<string> lecture_list;
    vector<student *> student_list;
};

student text2student(string text) {
    char name[100];
    int id;
    char gender;
    float gpa;
    sscanf(text.c_str(), "%[^,],%d,%c,%f", name, &id, &gender, &gpa);
    student s;
    s.name = name;
    s.id = id;
    s.gender = gender;
    s.gpa = gpa;
    return s;
}

student * findstudent(vector<student> &allstudents, int key) {
    for(unsigned int i = 0; i < allstudents.size(); i++) {
        if(allstudents[i].id == key) return &allstudents[i];
    }
    return 0;
}

void printReport(vector<course> allcourses) {
    for(unsigned int i = 0; i < allcourses.size(); i++) {
        cout << "-----------------------------------------------------------------------------\n";
        cout << "Course:             " << allcourses[i].name << " (" << allcourses[i].id << ")\n\n";
        cout << "Lecturers:          ";
        for(unsigned int j = 0; j < allcourses[i].lecture_list.size(); j++) {
            if(j != 0) cout << ", ";
            cout << allcourses[i].lecture_list[j];
        }
        cout << "\n\nStudents:           ";
        for(unsigned int j = 0; j < allcourses[i].student_list.size(); j++) {
            if(j != 0) cout << "                    ";
            printf("%-19s %-9d %c  %.2f\n", 
                allcourses[i].student_list[j]->name.c_str(), 
                allcourses[i].student_list[j]->id, 
                allcourses[i].student_list[j]->gender, 
                allcourses[i].student_list[j]->gpa);
        }
    }
    cout << "-----------------------------------------------------------------------------\n";
}

int main() {
    ifstream student_file("students.txt");
    ifstream course_file("courses.txt");
    vector<student> allstudents;
    vector<course> allcourses;
    string textline;

    while(getline(student_file, textline)) {
        if(textline != "") allstudents.push_back(text2student(textline));
    }

    int state = 0;
    while(getline(course_file, textline)) {
        if(textline == "DONE") break;
        if(textline == "" || textline.find("---") != string::npos) {
            state = 0; 
            continue;
        }

        if(state == 0) {
            course c;
            size_t open = textline.find_last_of("(");
            size_t close = textline.find_last_of(")");
            if(open != string::npos && close != string::npos) {
                c.name = textline.substr(0, open - 1);
                c.id = stoi(textline.substr(open + 1, close - open - 1));
                allcourses.push_back(c);
                state = 1;
            }
        } else if(state == 1) {
            if(textline == "> Lectures") state = 2;
        } else if(state == 2) {
            if(textline == "> Students") state = 3;
            else allcourses.back().lecture_list.push_back(textline);
        } else if(state == 3) {
            student *p = findstudent(allstudents, stoi(textline));
            if(p) allcourses.back().student_list.push_back(p);
        }
    }
    printReport(allcourses);
    return 0;
}