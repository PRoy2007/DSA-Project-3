#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <map> // so we can iterate through students when removing classes

using namespace std;

class CampusCompass {
private:
    // pair<location_id1, loactiton_id2> tuple<name1, name2, time/weigt, open>
    unordered_map<pair<int,int>, tuple<string, string, int, bool>> edgeList;
    // classcode, locaionID, start time, end time
    unordered_map<string, tuple<int, int, int>> Allclasses;
    // studentID, tuple<name, residenceID, # classes, vector<class codes>
    map<int, tuple<string, int, int, vector<string>>> students; // this is lowkey a disgusting variable. may change
    
    
    vector<pair<int, int>> getShortestEdges(int studentID); // pair<classcode, time>

    // cost of MST. minimum-cost set of edges required 
    // to connect their residence and all their accesible classes' 
    // locations, based on their shortest-path routes. will only test valid subgraphs
    int getStudentZone(int studentID);
public:
    // Think about what helper functions you will need in the algorithm
    CampusCompass(); // constructor
    bool ParseCSV(const string &edges_filepath, const string &classes_filepath);
    bool ParseCommand(const string &command);
    
    //graph commands
    bool toggleEdgeClosure(int numEdges, vector<pair<int, int>> edges);
    int checkEdgeStats(pair<int, int>); // 0:open, 1:closed, 3:DNE
    bool isConnected(int start, int end); // I expect this to be difficult

    //student commands
    bool insertStudent(int studentID, int residenceID, int numClasses, vector<string>);
    bool removeStudent(int studentID);
    bool dropClass(int studentID, string classCode);
    bool replaceClass(int studentID, string oldClassCode, string newClassCode);
    bool removeClass(string classCode); //Removes a class CLASSCODE from the schedule for all students. remember "std::erase(vec, 2); // Removes all 2s; vec is now {1, 3, 4}"

    //student+graph commands
    void printShortestEdge(int studentID);
    void printStudentZone(int studentID);
};


/*
order of implementation
1. parsing
2. students 
3. graph
4. student+graph

*/