#include <catch2/catch_test_macros.hpp>
#include <iostream>
#include <sstream>
#include <string>

#include "CampusCompass.h"

using namespace std;

TEST_CASE("Reject invalid commands", "[commands][invalid]") {
    CampusCompass compass;
    REQUIRE(compass.ParseCSV("data/edges.csv", "data/classes.csv"));

    ostringstream output;
    streambuf* originalOutput = cout.rdbuf(output.rdbuf());
    compass.ParseCommand("insert \"A11y\" 45679999 1 1 COP3530");
    compass.ParseCommand("insert \"Alex\" 123 1 1 COP3530");
    compass.ParseCommand("insert \"Alex\" 45679999 1 1 COP35");
    compass.ParseCommand("insert \"Alex\" 45679999 1 2 COP3530");
    compass.ParseCommand("remove 45679999 extra");

    cout.rdbuf(originalOutput);
    REQUIRE(output.str() == "unsuccessful\nunsuccessful\nunsuccessful\nunsuccessful\nunsuccessful\n");
}

TEST_CASE("Handle command edge cases", "[commands][edge-cases]") {
    CampusCompass compass;
    REQUIRE(compass.ParseCSV("data/edges.csv", "data/classes.csv"));

    ostringstream output;
    streambuf* originalOutput = cout.rdbuf(output.rdbuf());
    compass.ParseCommand("remove 99999999");
    compass.ParseCommand("dropClass 99999999 COP3502");
    compass.ParseCommand("removeClass COP3502");
    compass.ParseCommand("toggleEdgesClosure 1 1 2");
    compass.ParseCommand("checkEdgeStatus 2 1");
    compass.ParseCommand("toggleEdgesClosure 1 2 1");
    compass.ParseCommand("checkEdgeStatus 1 2");

    cout.rdbuf(originalOutput);
    REQUIRE(output.str() == "unsuccessful\nunsuccessful\nunsuccessful\nsuccessful\nclosed\nsuccessful\nopen\n");
}

TEST_CASE("Run dropClass, removeClass, remove, and replaceClass", "[commands][students]") {
    CampusCompass compass;
    REQUIRE(compass.ParseCSV("data/edges.csv", "data/classes.csv"));

    ostringstream output;
    streambuf* originalOutput = cout.rdbuf(output.rdbuf());
    compass.ParseCommand("insert \"Alex One\" 10000001 1 2 COP3502 COP3503");
    compass.ParseCommand("replaceClass 10000001 COP3502 COP3504");
    compass.ParseCommand("replaceClass 10000001 COP3503 COP3504");
    compass.ParseCommand("dropClass 10000001 COP3504");
    compass.ParseCommand("remove 10000001");
    compass.ParseCommand("remove 10000001");
    compass.ParseCommand("insert \"Sam Two\" 10000002 1 1 COP3502");
    compass.ParseCommand("insert \"Pat Three\" 10000003 1 2 COP3502 COP3503");
    compass.ParseCommand("removeClass COP3502");
    compass.ParseCommand("remove 10000002");
    compass.ParseCommand("dropClass 10000003 COP3503");

    cout.rdbuf(originalOutput);
    REQUIRE(output.str() ==
            "successful\nsuccessful\nunsuccessful\nsuccessful\nsuccessful\nunsuccessful\n"
            "successful\nsuccessful\n2\nunsuccessful\nsuccessful\n");
}

TEST_CASE("Shortest route becomes unavailable after closing its destination edges", "[graph][shortest-path]") {
    CampusCompass compass;
    REQUIRE(compass.ParseCSV("data/edges.csv", "data/classes.csv"));

    ostringstream output;
    streambuf* originalOutput = cout.rdbuf(output.rdbuf());
    compass.ParseCommand("insert \"Route Student\" 10000004 1 1 COP3502");
    compass.ParseCommand("printShortestEdges 10000004");
    compass.ParseCommand("toggleEdgesClosure 4 13 23 14 23 22 23 23 24");
    compass.ParseCommand("printShortestEdges 10000004");

    cout.rdbuf(originalOutput);
    REQUIRE(output.str() ==
            "successful\n"
            "Time For Shortest Edges: Route Student\nCOP3502: 25\n"
            "successful\n"
            "Time For Shortest Edges: Route Student\nCOP3502: -1\n");
}
