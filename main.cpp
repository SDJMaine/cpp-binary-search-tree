/* *************************************************
*  Name: Shayene Johnson
*  Assignment: Assignment 5
*  Purpose: Main program for testing a
*           generic binary search tree template
************************************************* */

#define DOCTEST_CONFIG_IMPLEMENT
#include "main.h"

int main(int argc, char** argv) {
    /* **********************************
     * This function is the application driver.
     *
     * @param na : na
     * @exception na : na
     * @return (int) : application exit code
     * **********************************/

    std::cout << "App starting...\n";
    std::cout << "Binary Search Tree Assignment Start" << std::endl;

    doctest::Context ctx;
    ctx.applyCommandLine(argc, argv);
    int test_result = ctx.run();

    std::cout << "Binary Search Tree Assignment Done" << std::endl;
    return 0;
}
