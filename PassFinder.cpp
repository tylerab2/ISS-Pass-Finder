#include "PassFinder.h"
#include <string>


using namespace std;


PassFinder::PassFinder(double minElevation) {
    cutoff = minElevation;
}

bool PassFinder::addSample(string time, double elevation) {
    // 1. above cutoff and not in a pass: start one
    if (elevation >= cutoff && inPass != true) {
        inPass = true;
        passStart = time;
        passMax = elevation;
        samplesInPass = 1;
        lastTime = time;
    }
    // 2. above cutoff and already in a pass: update it
    else if (cutoff <= elevation && inPass == true) {
        if (elevation > passMax) {
            passMax = elevation;
        }
        lastTime = time;
        samplesInPass++;
    }
    // 3. below cutoff and in a pass: fill in lastPass, reset, return true
    else if (cutoff > elevation && inPass == true) {
        lastPass.start = passStart;
        lastPass.end = time;
        lastPass.maxElevation = passMax;
        lastPass.minutes = samplesInPass * 30 / 60.0;
        inPass = false;
        samplesInPass = 0;
        return true;
    }
    return false;
}

Pass PassFinder::getLastPass() {
    return lastPass;
}

bool PassFinder::finish() {
    if (!inPass) {
        return false;
    }

    lastPass.start = passStart;
    lastPass.end = lastTime;
    lastPass.maxElevation = passMax;
    lastPass.minutes = samplesInPass * 30 / 60.0;
    inPass = false;
    samplesInPass = 0;

    return true;

}