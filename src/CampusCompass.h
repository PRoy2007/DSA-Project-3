#pragma once
#include <string>
#include <vector>
#include <map>

using namespace std;

class CampusCompass {
private:
    // pair<location_id1, loactiton_id2> tuple<name1, name2, time/weigt, open>
    map<pair<string,string>, tuple<string, string, int, bool>> edgeList;
    // classcode, locaionID, start time, end time
    map<string, tuple<string, string, string>> Allclasses;
    // studentID, tuple<name, residenceID, # classes, vector<class codes>
    map<string, tuple<string, string, int, vector<string>>> students; 
    
    
    vector<pair<string, int>> getShortestEdges(string studentID); // pair<classcode, time>

    // cost of MST. minimum-cost set of edges required 
    // to connect their residence and all their accesible classes' 
    // locations, based on their shortest-path routes. will only test valid subgraphs
    int getStudentZone(string studentID);
public:
    // Think about what helper functions you will need in the algorithm
    CampusCompass(); // constructor
    bool ParseCSV(const string &edges_filepath, const string &classes_filepath);
    bool ParseCommand(const string &command);
    vector<string> isValidCommand(const string &command);
    
    //graph commands
    bool toggleEdgeClosure(int numEdges, vector<pair<string, string>> edges);
    int checkEdgeStats(pair<string, string>); // 0:open, 1:closed, 3:DNE
    bool isConnected(string start, string end); // I expect this to be difficult

    //student commands
    bool insertStudent(string studentID, string name, string residenceID, int numClasses, vector<string>);
    bool removeStudent(string studentID);
    bool dropClass(string studentID, string classCode);
    bool replaceClass(string studentID, string oldClassCode, string newClassCode);
    int removeClass(string classCode); //Removes a class CLASSCODE from the schedule for all students.

    //student+graph commands
    void printShortestEdge(string studentID);
    void printStudentZone(string studentID);
};


/*
order of implementation
1. parsing
2. students 
3. graph
4. student+graph
*/