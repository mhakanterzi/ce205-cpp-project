//#define ENABLE_VEHICLELOG_TEST  // Uncomment this line to enable the Vehiclelog tests

#include "gtest/gtest.h"
#include "../../vehiclelog/header/vehiclelog.h"  // Adjust this include path based on your project structure
#include "../../vehiclelogapp/src/vehiclelogapp.cpp"



/**
 * @brief The main function of the test program.
 *
 * @param argc The number of command-line arguments.
 * @param argv An array of command-line argument strings.
 * @return int The exit status of the program.
 */
int main(int argc, char** argv) {
#ifdef ENABLE_VEHICLELOG_TEST
	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
#else
	return 0;
#endif
}