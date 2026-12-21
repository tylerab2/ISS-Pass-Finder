# ISS Pass Finder

A C++ console program that reads 24 hours of International Space Station tracking data
and finds every **pass**, meaning each time the ISS rises above 10° over the horizon
from a location on the ground.

The data is the ISS's elevation above the horizon as seen from Vero Beach, Florida
(27.64° N, 80.40° W), sampled every 30 seconds over June 5–6, 2019 (Eastern time).
It was generated from a real ISS orbital element set using the SGP4 orbit model.

## Example output

```
There are: 2881 samples.
The highest elevation is: 60.28
Pass start: 12:56:00
Pass end: 12:59:30
Max elevation in pass: 14.76
Pass duration: 3.5 min

Pass start: 14:31:00
Pass end: 14:37:00
Max elevation in pass: 28.18
Pass duration: 6 min

Pass start: 21:07:00
Pass end: 21:08:00
Max elevation in pass: 10.23
Pass duration: 1 min

Pass start: 22:41:30
Pass end: 22:48:00
Max elevation in pass: 60.28
Pass duration: 6.5 min
```

## How to run

Keep `iss_elevations.txt` in the same folder as `main.cpp`, then:

```
g++ -Wall main.cpp -o main
./main          # Windows PowerShell: .\main.exe
```

## How it works

1. **Read the data.** Each line of `iss_elevations.txt` is a date, a time and an
   elevation in degrees. Every line is stored as a `Sample` struct in a
   `std::vector<Sample>`.
2. **Find the highest elevation** in the whole data set with a single pass through
   the vector.
3. **Detect passes with a state machine.** A `bool inPass` remembers whether the ISS
   is currently above 10°. Each sample is compared against that state:

| Elevation ≥ 10°? | Already in a pass? | Meaning | Action |
| --- | --- | --- | --- |
| yes | no | pass started | save start time, start tracking max elevation |
| yes | yes | still in the pass | update max elevation |
| no | yes | pass ended | print start, end and max; reset |
| no | no | nothing happening | none |

Times are accurate to the 30-second sample spacing. The end time is the first sample
back below 10°.

### Why 10°?

Anything above 0° is technically above the horizon, but trees, buildings and haze
usually block the sky below about 10°, so 10° is a common cutoff for a usable pass.

### Sanity check

The longest pass lasts 6.5 minutes. That matches the geometry: from 420 km up, the ISS
is above 10° only while the point beneath it is within about 1,390 km of the observer,
and it crosses that 2,780 km circle at about 7.2 km/s, roughly 6.4 minutes for an
overhead pass. Consecutive passes are about 94 minutes apart, which is one orbit.

## Roadmap

- [x] Print each pass's duration in minutes
- [x] Let the user enter the minimum elevation
- [x] Compute elevation directly from satellite position vectors and the observer's
      latitude and longitude, instead of reading precomputed elevations
- [ ] Model the Earth as an ellipsoid (WGS84) instead of a sphere for more accurate elevations      
- [ ] Propagate the orbit from a TLE using SGP4, so the program works end to end
      from published orbital data
- [ ] Restructure as a `PassFinder` class that processes one sample at a time,
      with unit tests0