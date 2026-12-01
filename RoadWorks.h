#ifndef ROADWORKS_H
#define ROADWORKS_H

// The only library used in this project is <iostream>.
#include <iostream>
using namespace std;

// Prints a cost as a whole number (IQD has no practical decimals).
void printMoney(double value);

// ---------------------------------------------------------------
// InputReader: reads and validates console input.
// The static function "read" is OVERLOADED three times.
// ---------------------------------------------------------------
class InputReader {
public:
    static double read(const char* prompt);                  // number > 0
    static double read(const char* prompt, bool allowZero);  // number >= 0
    static int    read(const char* prompt, int minimum, int maximum);
    static bool   readYesNo(const char* prompt);
};

// ---------------------------------------------------------------
// MaterialCost: one priced item (name, quantity, unit, unit price).
// Constructors are OVERLOADED: default and parameterized.
// ---------------------------------------------------------------
class MaterialCost {
private:                       // encapsulated data
    const char* name;
    double quantity;
    const char* unit;
    double unitPrice;

public:
    MaterialCost();
    MaterialCost(const char* materialName, double materialQuantity,
                 const char* quantityUnit, double pricePerUnit);

    const char* getName() const;
    double getTotalCost() const;
    void print() const;
};

// ---------------------------------------------------------------
// Layer: one paving layer. COMPOSITION: a Layer contains a MaterialCost.
// ---------------------------------------------------------------
class Layer {
private:
    double thickness;
    MaterialCost material;

public:
    Layer();
    Layer(const char* layerName, double layerThickness,
          double volume, double pricePerCubicMeter);

    double getThickness() const;
    const MaterialCost& getMaterial() const;
};

// ---------------------------------------------------------------
// WorkSection: abstract base class of the four work sections.
// ---------------------------------------------------------------
class WorkSection {
protected:                     // visible to derived classes only
    const char* name;
    void printHeader() const;

public:
    WorkSection(const char* sectionName);
    virtual ~WorkSection();    // virtual destructor

    const char* getName() const;

    // Pure virtual functions: each section implements its own version.
    virtual void readInput(double roadLength, double roadWidth) = 0;
    virtual double calculateCost() const = 0;
    virtual void printDetails() const = 0;
};

// Paving: Subbase, Base Course and Asphalt layers.
class PavingSection : public WorkSection {
private:
    Layer layers[3];

public:
    PavingSection();
    void readInput(double roadLength, double roadWidth);
    double calculateCost() const;
    void printDetails() const;
};

// Sidewalk concrete and curbs.
class SidewalkCurbSection : public WorkSection {
private:
    int sides;
    MaterialCost concrete;
    MaterialCost curb;

public:
    SidewalkCurbSection();
    void readInput(double roadLength, double roadWidth);
    double calculateCost() const;
    void printDetails() const;
};

// Street lighting: priced per pole.
class StreetLightingSection : public WorkSection {
private:
    int poleCount;
    double pricePerPole;

public:
    StreetLightingSection();
    void readInput(double roadLength, double roadWidth);
    double calculateCost() const;
    void printDetails() const;
};

// Stormwater drainage: pipes and manholes (fixed example prices).
class StormwaterDrainageSection : public WorkSection {
private:
    MaterialCost pipe;
    int manholeCount;
    static const double PIPE_PRICE_PER_METER;
    static const double MANHOLE_PRICE;

public:
    StormwaterDrainageSection();
    void readInput(double roadLength, double roadWidth);
    double calculateCost() const;
    void printDetails() const;
};

// ---------------------------------------------------------------
// RoadProject: owns the four sections (COMPOSITION) and uses them
// through base-class pointers (POLYMORPHISM).
// ---------------------------------------------------------------
class RoadProject {
private:
    double length;
    double width;
    bool selected[4];

    PavingSection paving;
    SidewalkCurbSection sidewalks;
    StreetLightingSection lighting;
    StormwaterDrainageSection drainage;

    WorkSection* sections[4];  // base-class pointers to the objects above

    bool selectSections();
    void readAllInputs();
    void printReport() const;
    double calculateTotal() const;

public:
    RoadProject();
    ~RoadProject();
    void run();
};

#endif
