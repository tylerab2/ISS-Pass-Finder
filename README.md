# ISS Pass Finder

C++ console programs that take 24 hours of International Space Station tracking data
and find every **pass**, meaning each time the ISS rises above a minimum elevation
over the horizon, as seen from Vero Beach, Florida (27.64° N, 80.40° W).

There are two versions:

| Program | Input | What it does |
| --- | --- | --- |
| `src/main.cpp` | `data/iss_elevations.txt` | Finds passes from elevations that are already calculated |
| `src/compute_elevations.cpp` | `data/iss_positions.txt` | Calculates each elevation from the ISS's raw x, y, z position, then finds the passes using the `PassFinder` class |

`src/PassFinder.h` and `src/PassFinder.cpp` hold the pass-finding class, and
`tests/test_pass_finder.cpp` holds its unit tests.

Both data files cover the same 24 hours, June 5–6, 2019 (Eastern time), with one sample
every 30 seconds. The data was generated from a real ISS orbital element set using the
SGP4 orbit model.

## Example output

From `src/compute_elevations.cpp`:

```
Please input the minimum elevation the ISS needs to be at for it to be counted as a pass: 10
Pass start: 12:56:00
Pass end: 12:59:30
Max elevation in pass: 14.76
Pass duration: 3.50 min

Pass start: 14:31:00
Pass end: 14:37:00
Max elevation in pass: 28.18
Pass duration: 6.00 min

Pass start: 21:07:00
Pass end: 21:08:00
Max elevation in pass: 10.23
Pass duration: 1.00 min

Pass start: 22:41:30
Pass end: 22:48:00
Max elevation in pass: 60.28
Pass duration: 6.50 min
```

## How to run

Run every command from the project folder, because the programs look for their data files
in `data/`. `src/compute_elevations.cpp` needs a compiler that supports C++20.

First, make a folder for the compiled programs (only needed once):

```
mkdir build
```

Then build and run:

```
g++ -Wall -std=c++20 src/compute_elevations.cpp src/PassFinder.cpp -o build/elevations
./build/elevations    # Windows PowerShell: .\build\elevations

g++ -Wall src/main.cpp -o build/main
./build/main          # Windows PowerShell: .\build\main
```

To run the unit tests:

```
g++ -Wall -std=c++20 tests/test_pass_finder.cpp src/PassFinder.cpp -o build/tests
./build/tests         # Windows PowerShell: .\build\tests
```

`src/main.cpp` and `src/compute_elevations.cpp` both ask for a minimum elevation from 0 to 90 degrees. 10 is a good default.

## How it works

### 1. Read the data

Each line is a date, a time, and either an elevation in degrees or an x, y, z position
in kilometers, stored in a `Sample` struct. `src/main.cpp` keeps every sample in a
`std::vector<Sample>`. `src/compute_elevations.cpp` handles one sample at a time, so it
doesn't need to keep them all in memory.

Positions are measured from the center of the Earth, on axes that rotate with it:
x points to 0° latitude, 0° longitude; y to 0° latitude, 90° East; z to the North Pole.

### 2. Calculate the elevation (`src/compute_elevations.cpp`)

1. **Find the observer's "up" direction** from their latitude and longitude:

   ```
   u = (cos(lat) cos(lon), cos(lat) sin(lon), sin(lat))
   ```

2. **Find the observer's position** on the WGS84 ellipsoid, the Earth model GPS uses,
   where `a` = 6378.137 km and `e2` = 0.00669437999:

   ```
   N = a / sqrt(1 - e2 * sin(lat)^2)
   p = (N * ux, N * uy, N * (1 - e2) * uz)
   ```

3. **Find the line of sight** from the observer to the ISS: `r = iss - p`
4. **Compare it with "up"** using the dot product: `elevation = asin((r · u) / |r|)`

### 3. Detect passes with a state machine

A `bool inPass` remembers whether the ISS is currently above the minimum elevation.
Each sample is compared against that state:

| Above minimum? | Already in a pass? | Meaning | Action |
| --- | --- | --- | --- |
| yes | no | pass started | save start time, start tracking max elevation |
| yes | yes | still in the pass | update max elevation |
| no | yes | pass ended | report start, end, max and duration; reset |
| no | no | nothing happening | none |

Times are accurate to the 30-second sample spacing. The end time is the first sample
back below the minimum.

In `src/compute_elevations.cpp`, this logic lives in the `PassFinder` class. `addSample()`
takes one time and elevation and returns `true` when a pass has just ended, and
`getLastPass()` returns that pass. The class does no printing or file reading, so it can
be tested on its own and could run on live data.

## Tests

`tests/test_pass_finder.cpp` feeds `PassFinder` made-up elevations with a 10° minimum:

| Elevations | Checks that |
| --- | --- |
| 5, 12, 20, 15, 5 | one pass is found with the right start, end, max and duration |
| 1, 5, 9, 3 | no pass is reported when the ISS stays below the minimum |
| 5, 10, 5 | exactly 10° counts as a pass |
| 5, 50, 5, 20, 5 | the max resets between passes |
| 5, 12, 20, then no more data | a pass still in progress when the data ends is reported |

## Why 10°?

Anything above 0° is technically above the horizon, but trees, buildings and haze
usually block the sky below about 10°, so 10° is a common cutoff for a usable pass.

## Why an ellipsoid?

The first version treated the Earth as a sphere with a radius of 6371 km. The Earth
bulges at the equator, so that put the observer about 18 km from their true position.

| Pass start | Max elevation, sphere | Max elevation, WGS84 | Precomputed data |
| --- | --- | --- | --- |
| 12:56:00 | 14.76° | 14.76° | 14.76° |
| 14:31:00 | 28.82° | 28.18° | 28.18° |
| 21:07:00 | 10.42° | 10.23° | 10.23° |
| 22:41:30 | 58.94° | 60.28° | 60.28° |

## Sanity check

The longest pass lasts 6.5 minutes, which matches the geometry. From 420 km up, the ISS
is above 10° only while the point beneath it is within about 1,390 km of the observer.
It crosses that 2,780 km circle at about 7.2 km/s, which takes roughly 6.4 minutes for
an overhead pass.

Back-to-back passes start about 95 minutes apart. That is one orbit (about 93 minutes)
plus a little extra, because the Earth rotates while the ISS goes around.

## Roadmap

- [x] Print each pass's duration in minutes
- [x] Let the user enter the minimum elevation
- [x] Compute elevation directly from satellite position vectors and the observer's
      latitude and longitude, instead of reading precomputed elevations
- [x] Model the Earth as an ellipsoid (WGS84) instead of a sphere for more accurate
      elevations
- [x] Restructure as a `PassFinder` class that processes one sample at a time,
      with unit tests
- [x] Report a pass that is still in progress when the data ends
- [ ] Propagate the orbit from a TLE using SGP4, so the program works end to end
      from published orbital data
