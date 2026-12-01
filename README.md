# RoadWorks Cost Estimation System

A C++ console application that estimates the cost of road-construction works in Iraqi dinars (IQD).
The program uses **only the `<iostream>` library**.

## Description
The user selects any combination of four work sections, enters the road length and width, then enters
the measurements and prices of each selected section. The program prints a full cost report, and the
user can confirm it, re-enter all information, or cancel.

Work sections:
1. Paving and Layers (Subbase, Base Course, Asphalt)
2. Sidewalks and Curbs
3. Street Lighting
4. Stormwater Drainage

## Project objectives
- Build a practical cost-estimation tool for road projects.
- Apply the main Object-Oriented Programming concepts in one clear program.
- Validate all user input so the program never crashes on bad data.

## OOP concepts applied
| Concept | Where it is used |
|---|---|
| Classes and objects | `InputReader`, `MaterialCost`, `Layer`, `WorkSection`, the four sections, `RoadProject` |
| Encapsulation | Data members are `private` (or `protected`) and used through public member functions |
| Constructors | Default and parameterized constructors in `MaterialCost` and `Layer`; derived classes call the base constructor |
| Destructors | Virtual `~WorkSection()` and `~RoadProject()` (prints "Project closed.") |
| Inheritance | `PavingSection`, `SidewalkCurbSection`, `StreetLightingSection`, `StormwaterDrainageSection` inherit from `WorkSection` |
| Polymorphism | `RoadProject` keeps `WorkSection*` pointers and calls the virtual functions `readInput`, `calculateCost`, `printDetails` |
| Function overloading | `InputReader::read` (3 versions) and the two `MaterialCost` constructors |
| Access modifiers | `private` for data, `protected` for `name` and `printHeader()` in `WorkSection`, `public` for the interface |
| Composition | `RoadProject` owns the four sections; `Layer` contains a `MaterialCost` |

## Files
- `main.cpp` : program entry point.
- `RoadWorks.h` : declarations of all classes.
- `RoadWorks.cpp` : implementation of all classes.
- `README.md` : project documentation.

## Compile and run
Requires any C++ compiler (for example GCC / g++).

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp RoadWorks.cpp -o RoadWorks
./RoadWorks
```

On Windows PowerShell run `.\RoadWorks.exe`.

In Visual Studio: create an Empty Project, add the three source files, then press Ctrl+F5.

## Calculation rules
- Paving: layer volume = road length x road width x thickness; cost = volume x price per m3.
- Sidewalks: concrete volume = road length x sidewalk width x thickness x number of sides; curb length = road length x number of sides.
- Lighting: number of poles x price per pole.
- Drainage: pipe length x 30,000 IQD/m + number of manholes x 250,000 IQD (fixed example prices).
- Lengths, widths, thicknesses and counts must be greater than zero. Prices may be zero but not negative.
- No discount or contingency is applied.

This is a learning project, not an engineering design tool.
