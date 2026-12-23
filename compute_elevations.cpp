#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <numbers>

using namespace std;

bool inPass = false;
string currentPass;
double passHighestElevation;
double SamplesInPass;
int passCounter;

struct Sample {
string date;
string time;
//sample ISS position
double x;
double y;
double z;
//sample ISS line of sight
double rx, ry, rz;
double Range, dotProduct, elevation;
};


int main () {

    //vero lat and lon + earth radius
    double pi = numbers::pi;
    double lat = 27.64 * pi / 180;
    double lon = -80.40 * pi / 180;
    double equatorRadius = 6378.1237;
    double e2 = 0.00669437999;
    double N;

    //up direction
    double ux = cos(lat) * cos(lon);
    double uy = cos(lat) * sin(lon);
    double uz = sin(lat);

    //calculate N
    N = equatorRadius / sqrt(1 - e2 * uz * uz);

    //position up scaled by earths radius
    double px = N * ux;
    double py = N * uy;
    double pz = N * (1 - e2) * uz;

    
    cout << fixed << setprecision(3);

    ifstream file("iss_positions.txt");
    if (!file) {
        cout << "Couldn't open iss_positions.txt. Is it in the right folder?" << endl;
        return 1;
    }

    vector<Sample> samples;
    string date, time;
    double x, y, z;
    //sample ISS line of sight

    double minElevation;
    cout << "Please input the minimum elevation the ISS needs to be at for it to be counted as a pass: ";
    cin >> minElevation;
    if (minElevation < 0 || minElevation > 90){
        cout << "Minimum Elevation can't be negative or over 90 degrees" << endl;
        return 1;
    }

    while(file >> date >> time >> x >> y >> z) {
        //read sample data
        Sample a;
        a.date = date;
        a.time = time;
        a.x = x;
        a.y = y;
        a.z = z;

        //line of sight from this sample of ISS to vero
        a.rx = a.x - px;
        a.ry = a.y - py;
        a.rz = a.z - pz;

        //Range(idstance to ISS from vero)
        a.Range = sqrt(a.rx * a.rx + a.ry * a.ry + a.rz * a.rz);
        //dot product
        
        a.dotProduct = a.rx * ux + a.ry * uy + a.rz * uz;
        a.elevation = asin(a.dotProduct/a.Range) * (180/pi);

        samples.push_back(a);

    }

     cout << fixed << setprecision(2);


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
