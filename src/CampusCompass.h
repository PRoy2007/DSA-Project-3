#pragma once

#include <map>
#include <string>
#include <tuple>
#include <vector>

using namespace std;
class CampusCompass {
private:
    // Edge key is the lexicographically ordered pair of location IDs.
    // Edge data: endpoint names, walking time, and whether the edge is open.
    map<pair<string, string>, tuple<string, string, int, bool>> edgeList;
    // Class code : location ID, start time, end time.
    map<string, tuple<string, string, string>> Allclasses;
    // Student ID : name, residence location ID, class count, class codes.
    map<string, tuple<string, string, int, vector<string>>> students;

    vector<pair<string, int>> getShortestEdges(const string& studentID) const;
    int getStudentZone(const string& studentID) const;
    static pair<string, string> edgeKey(string a, string b);

public:
    CampusCompass();
    bool ParseCSV(const string& edges_filepath, const string& classes_filepath);
    bool isValidName(const string& name);
    bool isValidClassCode(const string& classCode);
    bool isValidUFID(const string& UFID);
    bool isValidNthNode(const string& nthNode);
    bool ParseCommand(const string& command);

    bool toggleEdgeClosure(int numEdges, vector<pair<string, string>> edges);
    int checkEdgeStats(pair<string, string> edge); // 0 closed, 1 open, 3 DNE
    bool isConnected(string start, string end);

    bool insertStudent(string studentID, string name, string residenceID, int numClasses, vector<string> classes);
    bool removeStudent(string studentID);
    bool dropClass(string studentID, string classCode);
    bool replaceClass(string studentID, string oldClassCode, string newClassCode);
    int removeClass(string classCode);

    void printShortestEdge(string studentID);
    void printStudentZone(string studentID);
};
