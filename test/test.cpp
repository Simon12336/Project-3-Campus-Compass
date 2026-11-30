// #include <catch2/catch_test_macros.hpp>
// #include <iostream>
// #include <fstream>
// #include "CampusCompass.h"
//
//
//
// using namespace std;
//
// bool createCSVFiles()
// {
//    ofstream edges("test.edges.csv");
//
//   if (!edges.is_open())
//   {
//     return false;
//   }
// edges<<"LocationID_1,LocationID_2,Name_1,Name_2,Time\n";
//   edges<<"1,2,HumeHall,GrahamHall,12\n";
//   edges<<"2,3,GrahamHall,Marston,23\n";
//   edges<<"3,4,Marston, LibWest,15\n";
//
//   edges.close();
//
//
//   ofstream classes("test.classes.csv");
//
//   if (!classes.is_open())
//   {
//     return false;
//   }
//   classes<<"ClassCode,LocationID,Start Time,End Time\n";
//   classes<<"COP3530,4,10:40,11:30\n";
//   classes<<"CDA3101,2,11:30,1:40\n";
//   classes<<"MAC6969, 3,13:00,14:00\n";
//
//   classes.close();
//
//
//
// return true;
//
// }
//
//
// TEST_CASE("Test 1- Invalid Inputs","[CampusCompass]") {
//   CampusCompass compass;
// //Invalid student name: name contains a number
//  REQUIRE_FALSE(compass.ParseCommand("insert \"Sim0n Kareng\" 12345678 1 1 COP3530"));
//
//
// //Invalid UFID: not 8 digits
//   REQUIRE_FALSE(compass.ParseCommand("insert \"Simon Kareng\" 1234567 1 1 COP3530"));
//
//   REQUIRE_FALSE(compass.ParseCommand("remove 1234567"));
// //Student does not exist
//   REQUIRE_FALSE(compass.ParseCommand("dropClass 12345678 COP3530"));
// //Invalid UFID: needs to be all integers
//   REQUIRE_FALSE(compass.ParseCommand("replaceClass 1234567E COP3530 CDA3101"));
//
//   //negative edge number
//   REQUIRE_FALSE(compass.ParseCommand("toggleEdgesClosure -1"));
//
//
// //Missing Second location
//   REQUIRE_FALSE(compass.ParseCommand("isConnected 1"));
//
// }
//
// TEST_CASE("Test 2- Edge Cases","[CampusCompass]")
// {
// REQUIRE(createCSVFiles());
//
//   CampusCompass compass;
//
//   REQUIRE(compass.ParseCSV("test.edges.csv", "test.classes.csv"));
//
//   SECTION("Duplicate UFID") {
//     REQUIRE(compass.ParseCommand("insert \"Timothy Kareng\" 12345678 1 1 COP3530"));
//
//     REQUIRE_FALSE(compass.ParseCommand("insert \"Simon Kareng\" 12345678 1 1 COP3530"));
//   }
//
//   SECTION("Replacing a class that a student is not in") {
//     REQUIRE(compass.ParseCommand("insert \"Simon Kareng\" 12345678 1 1 COP3530"));
//     REQUIRE_FALSE(compass.ParseCommand("replaceClass 12345678 CDA3101 MAC2311"));
//   }
//
//   SECTION("Toggling on and off an edge")
//   {
//     REQUIRE(compass.checkEdgeStatus(1,2)=="open");
//
//     REQUIRE(compass.ParseCommand("toggleEdgesClosure 1 1 2"));
//
//     REQUIRE(compass.checkEdgeStatus(1,2)=="closed");
//
//     REQUIRE(compass.ParseCommand("toggleEdgesClosure 1 1 2"));
//
//     REQUIRE(compass.checkEdgeStatus(1, 2)=="open");
//
//   }
//
//
// }
//
// TEST_CASE("Test 3- Class operations","[CampusCompass]") {
//   REQUIRE(createCSVFiles());
//   CampusCompass compass;
//
//   REQUIRE(compass.ParseCSV("test.edges.csv", "test.classes.csv"));
//
//   SECTION("Drop class drops the class")
//   {
//     //Dropping same class twice should fail
//     REQUIRE(compass.ParseCommand("insert \"Simon Kareng\" 12345678 1 1 COP3530" ));
//
//     REQUIRE(compass.ParseCommand("dropClass 12345678 COP3530"));
//
//     REQUIRE_FALSE(compass.ParseCommand("dropClass 12345678 COP3530"));
//
//     //Removing the last class should remove the studnet
//     REQUIRE_FALSE(compass.ParseCommand("remove 12345678"));
//
//   }
//   SECTION("removeClass removes a class from all students") {
//     REQUIRE(compass.ParseCommand("insert \"Simon Kareng\" 12345678 1 2 COP3530 CDA3101"));
//
//     REQUIRE(compass.ParseCommand("insert \"Timothy Kareng\" 12345677 1 1 COP3530"));
//
//     REQUIRE(compass.ParseCommand(
//         "removeClass COP3530"));
//
//     // Simon should not have COP3530 anymore
//     REQUIRE_FALSE(compass.ParseCommand("dropClass 12345678 COP3530"));
//
//     //Timothy should be removed
//     REQUIRE_FALSE(compass.ParseCommand("remove 12345677"));
//   }
//
//   SECTION("replaceClass replaces a class") {
//
//     REQUIRE(compass.ParseCommand("insert \"Simon Kareng\" 12345678 1 1 COP3530"));
//
//     REQUIRE(compass.ParseCommand("replaceClass 12345678 COP3530 CDA3101"));
//
//     // Old class should be dropped
//     REQUIRE_FALSE(compass.ParseCommand("dropClass 12345678 COP3530"));
//
//
//     // New class should be enrolled
//     REQUIRE(compass.ParseCommand("dropClass 12345678 CDA3101"));
//   }
//
//
//
//
// }
// TEST_CASE("Test 4- Shortest Path","[CampusCompass]")
// {
//   REQUIRE(createCSVFiles());
//   CampusCompass compass;
//   REQUIRE(compass.ParseCSV("test.edges.csv", "test.classes.csv"));
//
//   REQUIRE(compass.ParseCommand("insert \"Simon Kareng\" 12345678 1 1 COP3530"));
//
//   string initial_out= compass.printShortestEdges("12345678");
//
//   REQUIRE(initial_out=="Time For Shortest Edges: Simon Kareng\n""COP3530: 50\n");
//
//   REQUIRE(compass.ParseCommand("toggleEdgesClosure 1 2 3"));
//
//   string new_out=compass.printShortestEdges("12345678");
//
//   REQUIRE(new_out=="Time For Shortest Edges: Simon Kareng\n""COP3530: -1\n");
//
//
//
// }
//
