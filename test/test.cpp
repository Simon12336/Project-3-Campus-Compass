#include <catch2/catch_test_macros.hpp>
#include <iostream>
#include <fstream>
#include "CampusCompass.h"



using namespace std;

bool createCSVFiles()
{
   ofstream edges("test.edges.csv");

  if (!edges.is_open())
  {
    return false;
  }
edges<<"LocationID_1,LocationID_2,Name_1,Name_2,Time\n";
  edges<<"1,2,HumeHall,GrahamHall,12\n";
  edges<<"2,3,GrahamHall,Marston,23\n";
  edges<<"3,4,Marston, LibWest,15\n";

  edges.close();


  ofstream classes("test.classes.csv");

  if (!classes.is_open())
  {
    return false;
  }
  classes<<"ClassCode,LocationID,Start Time,End Time\n";
  classes<<"COP3530,4,10:40,11:30\n";
  classes<<"CDA3101,2,11:30,1:40\n";
  classes<<"MAC6969, 3,13:00,14:00\n";

  classes.close();



return true;

}


TEST_CASE("Test 1- Invalid Inputs","[CampusCompass]") {
  CampusCompass compass;
//Invalid student name: name contains a number
 REQUIRE_FALSE(compass.ParseCommand("insert \"Sim0n Kareng\" 12345678 1 1 COP3530"));


//Invalid UFID: not 8 digits
  REQUIRE_FALSE(compass.ParseCommand("insert \"Simon Kareng\" 1234567 1 1 COP3530"));

  REQUIRE_FALSE(compass.ParseCommand("remove 1234567"));
//Student does not exist
  REQUIRE_FALSE(compass.ParseCommand("dropClass 12345678 COP3530"));
//Invalid UFID: needs to be all integers
  REQUIRE_FALSE(compass.ParseCommand("replaceClass 1234567E COP3530 CDA3101"));

  //negative edge number
  REQUIRE_FALSE(compass.ParseCommand("toggleEdgesClosure -1"));


//Missing Second location
  REQUIRE_FALSE(compass.ParseCommand("isConnected 1"));

}

TEST_CASE("Test 2- Edge Cases","[CampusCompass]")
{
REQUIRE(createCSVFiles());

  CampusCompass compass;

  SECTION("Duplicate UFID") {
    REQUIRE(compass.ParseCommand("insert\"Timothy Kareng\" 12345678 1 1 COP3530"));

    REQUIRE_FALSE(compass.ParseCommand("insert\"Simon Kareng\" 12345678 1 1 COP3530"));
  }

  SECTION()


}

// TEST_CASE("Test 2", "[tag]") {
//   // you can also use "sections" to share setup code between tests, for example:
//   int one = 1;
//
//   SECTION("num is 2") {
//     int num = one + 1;
//     REQUIRE(num == 2);
//   };
//
//   SECTION("num is 3") {
//     int num = one + 2;
//     REQUIRE(num == 3);
//   };

  // each section runs the setup code independently to ensure that they don't
  // affect each other
// }

// Refer to Canvas for a list of required tests. 
// We encourage you to write more than required to ensure proper functionality, but only the ones on Canvas will be graded.

// See the following for an example of how to easily test your output.
// Note that while this works, I recommend also creating plenty of unit tests for particular functions within your code.
// This pattern should only be used for final, end-to-end testing.

// This uses C++ "raw strings" and assumes your CampusCompass outputs a string with
//   the same thing you print.
// TEST_CASE("Example CampusCompass Output Test", "[flag]") {
//   // the following is a "raw string" - you can write the exact input (without
//   //   any indentation!) and it should work as expected
//   // this is based on the input and output of the first public test case
//   string input = R"(6
// insert "Student A" 10000001 1 1 COP3502
// insert "Student B" 10000002 1 1 COP3502
// insert "Student C" 10000003 1 2 COP3502 MAC2311
// dropClass 10000001 COP3502
// remove 10000001
// removeClass COP3502
// )";
//
//   string expectedOutput = R"(successful
// successful
// successful
// successful
// unsuccessful
// 2
// )";

  // string actualOutput;

  // somehow pass your input into your CampusCompass and parse it to call the
  // correct functions, for example:
  /*
  CampusCompass c;
  c.parseInput(input)
  // this would be some function that sends the output from your class into a string for use in testing
  actualOutput = c.getStringRepresentation()
  */

//   REQUIRE(actualOutput == expectedOutput);
// }
