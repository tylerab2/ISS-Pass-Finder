#include <iostream>   // cin, cout
#include <fstream>    // ifstream (reading files)
#include <string>
#include <vector>
using namespace std;

struct Sample {
    string date;       // like 2019-06-05
    string time;       // like 08:15:00
    double elevation;  // degrees above the horizon
    
};

int increment;
bool inPass = false;
string currentPass;
double passHighestElevation;
double SamplesInPass;
int passCounter;

int main() {

    // Open the file. Works like cin, but reads from the file instead of the keyboard.
    ifstream file("iss_elevations.txt");
    if (!file) {
        cout << "Couldn't open iss_elevations.txt. Is it in the right folder?" << endl;
        return 1;
    }

    vector<Sample> samples;
    string date, time;
    double elevation;
    
    double minElevation;
    cout << "Please input the minimum elevation the ISS needs to be at for it to be counted as a pass: ";
    cin >> minElevation;
    if (minElevation < 0 || minElevation > 90){
        cout << "Minimum Elevation can't be negative or over 90 degrees" << endl;
        return 1;
    };

    // Same as cin >> date >> time >> elevation, once per line.
    // The loop stops by itself when the file runs out.
    while (file >> date >> time >> elevation) {
        

        Sample a;
        a.date = date;
        a.time = time;
        a.elevation = elevation;

        samples.push_back(a);

    }

    // TODO 2: print how many samples there are.
    cout << "There are: " << samples.size() << " samples." << endl;
    
    // TODO 3: find and print the highest elevation in samples.
    double maxElevation = samples[0].elevation;
    for (size_t i = 0; i < samples.size(); i++) {
        if (samples[i].elevation > maxElevation) {
            maxElevation = samples[i].elevation;
        }
    }
    
    cout << "The highest elevation is: " << maxElevation << endl;

    for (size_t i = 0; i < samples.size(); i++) {
        if (samples[i].elevation >= minElevation && !inPass) {
            inPass = true;
            currentPass = samples[i].time;
            passHighestElevation = samples[i].elevation; 
            SamplesInPass++;
        }
        else if (samples[i].elevation >= minElevation && inPass)
        {
            SamplesInPass++;
            if (samples[i].elevation > passHighestElevation) {
                passHighestElevation = samples[i].elevation;
                
            }
        }
        else if (samples[i].elevation < minElevation && inPass) {
            cout << "Pass start: " << currentPass << endl;
            cout << "Pass end: " << samples[i].time << endl;
            cout << "Max elevation in pass: " << passHighestElevation << endl;
            cout << "Pass duration: " << SamplesInPass * 30 / 60 << " min" << endl << endl;
            inPass = false;
            SamplesInPass = 0;
            passCounter++;
        }
    }
    if (passCounter == 0) {
        cout << "No passes were found" << endl;
    }

    return 0;
}