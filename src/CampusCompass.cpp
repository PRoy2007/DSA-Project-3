#include "CampusCompass.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>
#include <regex>
#include <set>
#include <sstream>

using namespace std;

// so we can consistently use the same key for an edge regardless of the order of locations
pair<string, string> realEdge(string location1, string location2) {
    if (location2 < location1) {
        string temporary = location1;
        location1 = location2;
        location2 = temporary;
    }
    return pair<string, string>(location1, location2);
}

vector<string> splitCsvLine(const string& line) {
    vector<string> lineParts;
    stringstream input(line);
    string onePart;
    while (getline(input, onePart, ',')) {
        lineParts.push_back(onePart);
    }

    return lineParts;
}

// some functions are easier with adjacency list rather than edge list
map<string, vector<pair<string, int>>> makeAdjacencyList(const map<pair<string, string>, tuple<string, string, int, bool>>& edges) {
    map<string, vector<pair<string, int>>> adjacenyRep;

    for (const auto& [edge, edgeData] : edges) {
        if (!get<3>(edgeData)) continue;
        int time = get<2>(edgeData);
        adjacenyRep[edge.first].push_back(pair<string, int>(edge.second, time));
        adjacenyRep[edge.second].push_back(pair<string, int>(edge.first, time));
    }
    return adjacenyRep;
}

// for shortest paths. uses adjacency list representation of the graph
map<string, int> dijkstra(const map<string, vector<pair<string, int>>>& graph, const string& start, map<string, string>* previous = nullptr) {
    map<string, int> distances;
    priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> nodesQueue;
    distances[start] = 0;
    nodesQueue.push(pair<int, string>(0, start));
    while (!nodesQueue.empty()) {
        int currentTime = nodesQueue.top().first;
        string currentLocation = nodesQueue.top().second;
        nodesQueue.pop();
        if (distances[currentLocation] != currentTime) continue;
        auto neighbors = graph.find(currentLocation);
        if (neighbors == graph.end()) continue;

        for (auto& [nextLocation, edgeTime] : neighbors->second) {
            int calculatedTime = currentTime + edgeTime;

            auto oldDistance = distances.find(nextLocation);
            if (oldDistance == distances.end() || calculatedTime < oldDistance->second) {
                distances[nextLocation] = calculatedTime;
                if (previous != nullptr) (*previous)[nextLocation] = currentLocation;
                nodesQueue.push(pair<int, string>(calculatedTime, nextLocation));
            }
        }
    }
    return distances;
}

CampusCompass::CampusCompass() {}

// come back to this. unsure if this is needed
pair<string, string> CampusCompass::edgeKey(string location1, string location2) {
    return realEdge(location1, location2); // Ensure consistency with the rest of the code
}

bool CampusCompass::ParseCSV(const string& edges_filepath, const string& classes_filepath) {
    ifstream edgeFile(edges_filepath);
    ifstream classFile(classes_filepath);
    if (!edgeFile.is_open() || !classFile.is_open()) return false;
    string line;
    if (!getline(edgeFile, line) || !getline(classFile, line)) return false;

    map<string, tuple<string, string, string>> loadedClasses;
    while (getline(edgeFile, line)) {
        vector<string> fields = splitCsvLine(line);
        if (fields.size() != 5 || fields[0].empty() || fields[1].empty()) return false;
        stringstream timeInput(fields[4]);
        int time;
        timeInput >> time;
        pair<string, string> edge = realEdge(fields[0], fields[1]);
        string name1 = fields[2];
        string name2 = fields[3];
        if (edge.first != fields[0]) {
            name1 = fields[3];
            name2 = fields[2];
        }
        edgeList.emplace(edge, make_tuple(name1, name2, time, true));
    }
    while (getline(classFile, line)) {
        vector<string> fields = splitCsvLine(line);
        if (fields.size() != 4 || fields[0].empty() || fields[1].empty()) return false;
        loadedClasses.emplace(fields[0], make_tuple(fields[1], fields[2], fields[3]));
    }

    Allclasses = loadedClasses;
    return true;
}

bool CampusCompass::isValidName(const string& name) {
    regex validName("^[A-Za-z ]+$");
    return regex_match(name, validName);
}
bool CampusCompass::isValidClassCode(const string& classCode) {
    regex validClassCode("^[A-Z]{3}[0-9]{4}$");
    return regex_match(classCode, validClassCode);
}
bool CampusCompass::isValidUFID(const string& UFID) {
    regex validUFID("^[0-9]{8}$");
    return regex_match(UFID, validUFID);
}
bool CampusCompass::isValidNthNode(const string& nthNode) {
    regex validNthNode("^[0-9]+$");
    return regex_match(nthNode, validNthNode);
}

bool CampusCompass::ParseCommand(const string& command) {
    stringstream input(command);
    string commandName;
    input >> commandName;
    string extra;
    if (commandName == "insert") {
        while (input.peek() == ' ' || input.peek() == '\t') input.get();
        string name;
        if (input.peek() != '"') {
            cout << "unsuccessful" << endl;
            return false;
        }
        input.get(); // remove the opening quote
        if (!getline(input, name, '"')) {
            cout << "unsuccessful" << endl;
            return false;
        }
        string studentID, residenceID;
        int numClasses;
        if (!(input >> studentID >> residenceID >> numClasses) || numClasses < 1 || numClasses > 6 ||
            !isValidName(name) || !isValidUFID(studentID) || !isValidNthNode(residenceID)) {
            cout << "unsuccessful" << endl;
            return false;
        }
        vector<string> classes;
        for (int i = 0; i < numClasses; i++) {
            string classCode;
            if (!(input >> classCode) || !isValidClassCode(classCode)) {
                cout << "unsuccessful" << endl;
                return false;
            }
            classes.push_back(classCode);
        }
        if (input >> extra) {
            cout << "unsuccessful" << endl;
            return false;
        }
        bool success = insertStudent(studentID, name, residenceID, numClasses, classes);
        cout << (success ? "successful" : "unsuccessful") << endl;
        return success;
    }
    if (commandName == "remove") {
        string studentID;
        if (!(input >> studentID) || input >> extra || !isValidUFID(studentID)) {
            cout << "unsuccessful" << endl;
            return false;
        }
        bool success = removeStudent(studentID);
        cout << (success ? "successful" : "unsuccessful") << endl;
        return success;
    }
    if (commandName == "dropClass") {
        string studentID, classCode;
        if (!(input >> studentID >> classCode) || input >> extra || !isValidUFID(studentID) ||
            !isValidClassCode(classCode)) {
            cout << "unsuccessful" << endl;
            return false;
        }
        bool success = dropClass(studentID, classCode);
        cout << (success ? "successful" : "unsuccessful") << endl;
        return success;
    }
    if (commandName == "replaceClass") {
        string studentID, oldClassCode, newClassCode;
        if (!(input >> studentID >> oldClassCode >> newClassCode) || input >> extra ||
            !isValidUFID(studentID) || !isValidClassCode(oldClassCode) || !isValidClassCode(newClassCode)) {
            cout << "unsuccessful" << endl;
            return false;
        }
        bool success = replaceClass(studentID, oldClassCode, newClassCode);
        cout << (success ? "successful" : "unsuccessful") << endl;
        return success;
    }
    if (commandName == "removeClass") {
        string classCode;
        if (!(input >> classCode) || input >> extra || !isValidClassCode(classCode)) {
            cout << "unsuccessful" << endl;
            return false;
        }
        int numStudents = removeClass(classCode);
        if (numStudents < 0) {
            cout << "unsuccessful" << endl;
            return false;
        }
        cout << numStudents << endl;
        return true;
    }
    if (commandName == "toggleEdgesClosure") {
        int numEdges;
        if (!(input >> numEdges) || numEdges < 0) {
            cout << "unsuccessful" << endl;
            return false;
        }
        vector<pair<string, string>> edges;
        for (int i = 0; i < numEdges; i++) {
            string location1, location2;
            if (!(input >> location1 >> location2) || !isValidNthNode(location1) || !isValidNthNode(location2)) {
                cout << "unsuccessful" << endl;
                return false;
            }
            edges.push_back(pair<string, string>(location1, location2));
        }
        if (input >> extra) {
            cout << "unsuccessful" << endl;
            return false;
        }
        bool success = toggleEdgeClosure(numEdges, edges);
        cout << (success ? "successful" : "unsuccessful") << endl;
        return success;
    }
    if (commandName == "checkEdgeStatus") {
        string location1, location2;
        if (!(input >> location1 >> location2) || input >> extra ||
            !isValidNthNode(location1) || !isValidNthNode(location2)) {
            cout << "unsuccessful" << endl;
            return false;
        }
        int status = checkEdgeStats(pair<string, string>(location1, location2));
        if (status == 3) cout << "DNE" << endl;
        else if (status == 1) cout << "open" << endl;
        else cout << "closed" << endl;
        return true;
    }
    if (commandName == "isConnected") {
        string location1, location2;
        if (!(input >> location1 >> location2) || input >> extra ||
            !isValidNthNode(location1) || !isValidNthNode(location2)) {
            cout << "unsuccessful" << endl;
            return false;
        }
        bool success = isConnected(location1, location2);
        cout << (success ? "successful" : "unsuccessful") << endl;
        return success;
    }
    if (commandName == "printShortestEdges") {
        string studentID;
        if (!(input >> studentID) || input >> extra || !isValidUFID(studentID) || !students.count(studentID)) {
            cout << "unsuccessful" << endl;
            return false;
        }
        printShortestEdge(studentID);
        return true;
    }
    if (commandName == "printStudentZone") {
        string studentID;
        if (!(input >> studentID) || input >> extra || !isValidUFID(studentID) || !students.count(studentID)) {
            cout << "unsuccessful" << endl;
            return false;
        }
        printStudentZone(studentID);
        return true;
    }
    cout << "unsuccessful" << endl;
    return false;
}

bool CampusCompass::toggleEdgeClosure(int numEdges, vector<pair<string, string>> edges) {
    if (numEdges < 0) return false;
    for (int i = 0; i < numEdges; i++) {
        if (edgeList.find(edgeKey(edges[i].first, edges[i].second)) == edgeList.end()) return false;
    }
    for (int i = 0; i < numEdges; i++) {
        pair<string, string> key = edgeKey(edges[i].first, edges[i].second);
        get<3>(edgeList[key]) = !get<3>(edgeList[key]);
    }
    return true;
}

int CampusCompass::checkEdgeStats(pair<string, string> edge) {
    pair<string, string> key = edgeKey(edge.first, edge.second);
    if (edgeList.find(key) == edgeList.end()) return 3; //DNE
    return get<3>(edgeList[key]) ? 1 : 0;
}

bool CampusCompass::isConnected(string start, string end) {
    if (start == end)
        return true;
    map<string, vector<pair<string, int>>> graph = makeAdjacencyList(edgeList);
    map<string, int> distances = dijkstra(graph, start);
    return distances.find(end) != distances.end();
}

bool CampusCompass::insertStudent(string studentID, string name, string residenceID, int numClasses, vector<string> classes) {
    if (students.count(studentID)) return false;
    set<string> uniqueClasses;
    for (const string& classCode : classes) {
        if (!Allclasses.count(classCode) || !uniqueClasses.insert(classCode).second) return false;
    }
    students.emplace(studentID, make_tuple(name, residenceID, numClasses, classes));
    return true;
}

bool CampusCompass::removeStudent(string studentID) {
    return students.erase(studentID) != 0;
}

bool CampusCompass::dropClass(string studentID, string classCode) {
    auto student = students.find(studentID);
    if (student == students.end() || !Allclasses.count(classCode)) return false; // no student or class
    vector<string>& classes = get<3>(student->second);
    auto classPosition = find(classes.begin(), classes.end(), classCode);
    if (classPosition == classes.end()) return false;
    classes.erase(classPosition);
    if (classes.empty())
        students.erase(student);
    else
        get<2>(student->second) = classes.size();
    return true;
}

bool CampusCompass::replaceClass(string studentID, string oldClassCode, string newClassCode) {
    auto student = students.find(studentID);
    if (student == students.end() || !Allclasses.count(newClassCode)) return false;
    vector<string>& classes = get<3>(student->second);
    auto oldClass = find(classes.begin(), classes.end(), oldClassCode);
    if (oldClass == classes.end() || find(classes.begin(), classes.end(), newClassCode) != classes.end()) return false;
    *oldClass = newClassCode;
    return true;
}

int CampusCompass::removeClass(string classCode) {
    if (!Allclasses.count(classCode)) return -1;
    int numStudents = 0;
    auto student = students.begin();
    while (student != students.end()) {
        vector<string>& classes = get<3>(student->second);
        bool hadClass = find(classes.begin(), classes.end(), classCode) != classes.end();
        classes.erase(remove(classes.begin(), classes.end(), classCode), classes.end());
        if (hadClass) numStudents++;
        if (classes.empty()) student = students.erase(student);
        else {
            get<2>(student->second) = classes.size();
            student++;
        }
    }
    return numStudents == 0 ? -1 : numStudents;
}

vector<pair<string, int>> CampusCompass::getShortestEdges(const string& studentID) const {
    vector<pair<string, int>> shortestTimes;
    auto student = students.find(studentID);
    if (student == students.end()) return shortestTimes;
    map<string, vector<pair<string, int>>> graph = makeAdjacencyList(edgeList);
    map<string, int> distances = dijkstra(graph, get<1>(student->second));
    const vector<string>& classes = get<3>(student->second);
    for (const string& classCode : classes) {
        int time = -1;
        auto classInfo = Allclasses.find(classCode);
        if (classInfo != Allclasses.end()) {
            auto distance = distances.find(get<0>(classInfo->second));
            if (distance != distances.end()) time = distance->second;
        }
        shortestTimes.push_back(pair<string, int>(classCode, time));
    }
    sort(shortestTimes.begin(), shortestTimes.end(),
         [](const pair<string, int>& first, const pair<string, int>& second) {
             return first.first < second.first;
         });
    return shortestTimes;
}

void CampusCompass::printShortestEdge(string studentID) {
    auto student = students.find(studentID);
    if (student == students.end()) return;
    cout << "Time For Shortest Edges: " << get<0>(student->second) << endl;
    vector<pair<string, int>> shortestTimes = getShortestEdges(studentID);
    for (const pair<string, int>& shortestTime : shortestTimes) {
        cout << shortestTime.first << ": " << shortestTime.second << endl;
    }
}

int CampusCompass::getStudentZone(const string& studentID) const {
    auto student = students.find(studentID);
    if (student == students.end()) return -1;
    map<string, vector<pair<string, int>>> graph = makeAdjacencyList(edgeList);
    map<string, string> previous;
    map<string, int> distances = dijkstra(graph, get<1>(student->second), &previous);
    set<string> vertices;
    string residence = get<1>(student->second);
    vertices.insert(residence);
    const vector<string>& classes = get<3>(student->second);
    for (const string& classCode : classes) {
        auto classInfo = Allclasses.find(classCode);
        if (classInfo == Allclasses.end()) return -1;
        string location = get<0>(classInfo->second);
        if (distances.find(location) == distances.end()) return -1;
        vertices.insert(location);
        while (location != residence) {
            auto parent = previous.find(location);
            if (parent == previous.end()) return -1;
            location = parent->second;
            vertices.insert(location);
        }
    }

    struct MstEdge { string location1; string location2; int time; };
    vector<MstEdge> possibleEdges;
    for (const auto& [edge, edgeData] : edgeList) {
        if (get<3>(edgeData) && vertices.count(edge.first) && vertices.count(edge.second)) {
            MstEdge nextEdge;
            nextEdge.location1 = edge.first;
            nextEdge.location2 = edge.second;
            nextEdge.time = get<2>(edgeData);
            possibleEdges.push_back(nextEdge);
        }
    }
    sort(possibleEdges.begin(), possibleEdges.end(), [](const MstEdge& first, const MstEdge& second) {
        if (first.time != second.time) return first.time < second.time;
        if (first.location1 != second.location1) return first.location1 < second.location1;
        return first.location2 < second.location2;
    });

    map<string, string> componentParent;
    for (const string& location : vertices) componentParent[location] = location;
    int totalTime = 0;
    int edgesUsed = 0;
    int totalVertices = 0;
    for (auto location = vertices.begin(); location != vertices.end(); location++) totalVertices++;
    for (const MstEdge& possibleEdge : possibleEdges) {
        string root1 = possibleEdge.location1;
        while (componentParent[root1] != root1) root1 = componentParent[root1];
        string root2 = possibleEdge.location2;
        while (componentParent[root2] != root2) root2 = componentParent[root2];
        if (root1 != root2) {
            componentParent[root1] = root2;
            totalTime += possibleEdge.time;
            edgesUsed++;
            if (edgesUsed + 1 == totalVertices) break;
        }
    }
    if (totalVertices > 1 && edgesUsed + 1 != totalVertices) return -1;
    return totalTime;
}

void CampusCompass::printStudentZone(string studentID) {
    auto student = students.find(studentID);
    if (student == students.end()) return;
    cout << "Student Zone Cost For " << get<0>(student->second) << ": "
         << getStudentZone(studentID) << endl;
}
