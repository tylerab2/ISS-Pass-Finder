#include <iostream>
#include <string>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <numbers>
#include "PassFinder.h"

using namespace std;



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

void printPass(Pass p) {
    cout << "Pass start: " << p.start << endl;
    cout << "Pass end: " << p.end << endl;
    cout << "Max elevation in pass: " << p.maxElevation << endl;
    cout << "Pass duration: " << p.minutes << " min" << endl << endl;
};


int main () {

    //vero lat and lon + earth radius
    double pi = numbers::pi;
    double lat = 27.64 * pi / 180;
    double lon = -80.40 * pi / 180;
    double equatorRadius = 6378.137;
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


    ifstream file("data/iss_positions.txt");
    if (!file) {
        cout << "Couldn't open iss_positions.txt. Is it in the right folder?" << endl;
        return 1;
    }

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

    PassFinder finder(minElevation);

    cout << fixed << setprecision(2);

    int passCounter = 0;  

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

        if(finder.addSample(a.time, a.elevation)) {
            printPass(finder.getLastPass());
            passCounter++;
        }

    }

    if (finder.finish()) {                             // once, after the loop
        printPass(finder.getLastPass());
        passCounter++;
    }

    if (passCounter == 0) {
        cout << "No passes were found" << endl;
    }

   




    return 0;
}
