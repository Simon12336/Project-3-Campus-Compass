#pragma once
#include <string>
#include "Graph.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include<cstddef>
#include <algorithm>
#include <iomanip>


using namespace std;


struct ClassInfo {
    string class_code;
    int locationID;
    string start_time;
    string end_time;
};
struct Student {
    string name;
    string studentID;
    int residentID;
    vector<string> classCodes;


};
class CampusCompass {
private:
    Graph graph;
    unordered_map<string, ClassInfo> classes;
    unordered_map<string, Student> students;
    int time_to_minutes(const string& time);


public:
    // Think about what helper functions you will need in the algorithm
    CampusCompass(); // constructor
    bool ParseCSV(const string &edges_filepath, const string &classes_filepath);
    bool ParseCommand(const string &command);
    bool insert(const string& name, const string& ufid,int residentID, size_t class_amount, const vector<string>& classeCodes );
    bool remove(const string& student_id);
    bool dropClass (const string& student_id, const string& class_code);
    bool replaceClass(const string& student_id, const string& class_to_drop, const string& class_to_add);
    int removeClass(const string& class_code);
    bool toggleEdgesClosure(int n, const vector<int>& locationIDs);
    string checkEdgeStatus(int id_1, int id_2);
    bool isConnected(int id_1, int id_2);
    string printShortestEdges(const string& student_id);
    string printStudentZone(const string& student_id);
    string verifySchedule(const string& student_id);
};
