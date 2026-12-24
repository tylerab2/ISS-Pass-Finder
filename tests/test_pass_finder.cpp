#include "../src/PassFinder.h"
#include <cassert>
#include <iostream>
using namespace std;

void testOnePass() {
    PassFinder finder(10);
    assert(finder.addSample("t1", 5) == false);
    assert(finder.addSample("t2", 12) == false);
    assert(finder.addSample("t3", 20) == false);
    assert(finder.addSample("t4", 15) == false);
    assert(finder.addSample("t5", 5) == true);   // the pass ends here

    Pass p = finder.getLastPass();
    assert(p.start == "t2");
    assert(p.end == "t5");
    assert(p.maxElevation == 20);
    assert(p.minutes == 1.5);
}

void testNoPass() {
    PassFinder finder(10);
    assert(finder.addSample("t1", 1) == false);
    assert(finder.addSample("t2", 5) == false);
    assert(finder.addSample("t3", 9) == false);
    assert(finder.addSample("t4", 3) == false);

}

void testExactlyCutoff() {
    PassFinder finder(10);
    assert(finder.addSample("t1", 5) == false);
    assert(finder.addSample("t2", 10) == false);
    assert(finder.addSample("t3", 5) == true);

    Pass p = finder.getLastPass();
    assert(p.minutes == 0.5);
}

void testTwoPasses() {
    PassFinder finder (10);
    assert(finder.addSample("t1", 5) == false);
    assert(finder.addSample("t2", 50) == false);
    assert(finder.addSample("t3", 5) == true);

    Pass first = finder.getLastPass();
    assert(first.start == "t2");
    assert(first.maxElevation == 50);

    assert(finder.addSample("t4", 20) == false);
    assert(finder.addSample("t5", 5) == true);

    Pass second = finder.getLastPass();
    assert(second.start == "t4");
    assert(second.maxElevation == 20);

    

}

void testDataEndsMidPass() {
    PassFinder finder(10);
    assert(finder.addSample("t1", 5) == false);
    assert(finder.addSample("t2", 12) == false);
    assert(finder.addSample("t3", 20) == false);

    assert(finder.finish() == true);     // no more data, but a pass was still going

    Pass p = finder.getLastPass();

    assert(finder.finish() == false);     // called again, with nothing left to report

    assert(p.start == "t2");
    assert(p.end == "t3");
    assert(p.maxElevation == 20);
    assert(p.minutes == 1.0);


}

int main() {
    testOnePass();
    testNoPass();
    testExactlyCutoff();
    testTwoPasses();
    cout << "All tests passed" << endl;
    return 0;
}