#pragma once
#include <iostream>
#include <string>

using namespace std;

struct Pass {
    string start;
    string end;
    double maxElevation;
    double minutes;
};

class PassFinder {
public:
    PassFinder(double _minElevation);

    bool addSample(string time, double elevation);

    Pass getLastPass();

    bool finish();

private:
    double cutoff;            // minimum elevation the user picked
    bool inPass = false;
    string passStart, lastTime;
    double passMax = 0;
    int samplesInPass = 0;
    Pass lastPass;            // the last finished pass
};