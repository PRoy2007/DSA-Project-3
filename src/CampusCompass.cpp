#include "CampusCompass.h"
#include <fstream>
#include "iostream"
#include <sstream>
#include <algorithm>


using namespace std;
CampusCompass::CampusCompass() {}

bool CampusCompass::ParseCSV(const string &edges_filepath, const string &classes_filepath) {
    ifstream inputEdgeFile(edges_filepath);
    string line;
    getline(inputEdgeFile, line); //to discard first line as it's column headers

    string locationID1;
    string locationID2;
    string name1;
    string name2;
    int weight;
    
    while(getline(inputEdgeFile, line)) {
        istringstream inputString(line);
        getline(inputString, locationID1, ',');
        getline(inputString, locationID2, ',');
        getline(inputString, name1, ',');
        getline(inputString, name2, ',');
        getline(inputString, line);
        weight = stoi(line);
        
        pair<string, string> edgeCoord = make_pair(locationID1, locationID2);
        this->edgeList.emplace(edgeCoord, make_tuple(name1, name2, weight, true));
    }

    ifstream inputClassFile(classes_filepath);
    getline(inputClassFile, line); //to discard first line as it's column headers

    string classCode;
    string locationID;
    string startTime;
    string endTime;

    
    while(getline(inputClassFile, line)) {
        istringstream inputString(line);
        getline(inputString, classCode, ',');
        getline(inputString, locationID, ',');
        getline(inputString, startTime, ',');
        getline(inputString, endTime);
     
        this->Allclasses.emplace(classCode, make_tuple(locationID, startTime, endTime));
    }

    return true;
}

bool CampusCompass::ParseCommand(const string &command) { // the main func will look like init graph, load cvs, parsecommand in loop if commade == something -> break loop
    // do whatever regex you need to parse validity
    // hint: return a boolean for validation when testing. For example:
    bool is_valid = true; // replace with your actual validity checking

    return is_valid;
}

// graph stuff

bool CampusCompass::toggleEdgeClosure(int numEdges, vector<pair<string, string>> edges) {
    for(int i = 0; i < numEdges; i++) {  
        get<3>(edgeList[edges[i]]) = !get<3>(edgeList[edges[i]]);
    }
    return false;
}

int CampusCompass::checkEdgeStats(pair<string, string> edge) {
    return get<3>(edgeList[edge]);
}

bool CampusCompass::isConnected(string start, string end) {
    return false;
}

// student stuff

bool CampusCompass::insertStudent(string studentID, string residenceID, int numClasses, vector<string> classes) {
    auto [iterator, isInserted] = this->students.emplace(studentID, make_tuple(residenceID, numClasses, classes));

    return isInserted;
}
bool CampusCompass::removeStudent(string studentID) {
    bool erased = this->students.erase(studentID);
    return erased;
}

bool CampusCompass::dropClass(string studentID, string classCode) {
    vector<string> &studentClasses = get<3>(students[studentID]);
    studentClasses.erase(std::remove(studentClasses.begin(), studentClasses.end(), classCode), studentClasses.end());
    for(int i = 0; i < studentClasses.size(); i++) {
        if (studentClasses[i] == classCode) {
            return false;
        }
    }
    return true;
}

bool CampusCompass::replaceClass(string studentID, string oldClassCode, string newClassCode) {
    vector<string> &studentClasses = get<3>(students[studentID]);
    for(int i = 0; i < studentClasses.size(); i++) {
        if(studentClasses[i]==oldClassCode) {
            studentClasses[i] = newClassCode;
            return true;
        }
    }

    return false;
}

int CampusCompass::removeClass(string classCode) {
    int numStudentsDroppedFrom = 0;
    for (auto& [studentID, studentData] : students) { 
        if (dropClass(studentID, classCode)) {
            numStudentsDroppedFrom++;
        }
    }

    return numStudentsDroppedFrom;
}

// graph + student stuff
vector<pair<string, int>> getShortestEdges(string studentID) {
    vector<pair<string, int>> shorestEdges;
    return;
}

void CampusCompass::printShortestEdge(string studentID) {

}

int getStudentZone(string studentID) {

    return 0;
}

void CampusCompass::printStudentZone(string studentID) {

}


