// RoadWorks Cost Estimation System - single-file version
// Same code as RoadWorks.h + RoadWorks.cpp + main.cpp, merged in this order. Only <iostream> is used.

// ===================== RoadWorks.h =====================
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

// ===================== RoadWorks.cpp =====================
// ===================== helpers and InputReader =====================

void printMoney(double value)
{
    cout.setf(ios::fixed);
    cout.precision(0);
    cout << value;
    cout.precision(2);
}

// Discards the rest of the current input line after a bad entry.
static void clearLine()
{
    cin.clear();
    while (cin.get() != '\n' && !cin.eof()) {}
}

// Overload 1: number greater than zero.
double InputReader::read(const char* prompt)
{
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value > 0.0) return value;
        } else if (cin.eof()) {
            throw "Input ended unexpectedly.";
        }
        cout << "Invalid input. Enter a number greater than zero.\n";
        clearLine();
    }
}

// Overload 2: number greater than zero, or zero accepted when allowZero is true.
double InputReader::read(const char* prompt, bool allowZero)
{
    if (!allowZero) return read(prompt);
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= 0.0) return value;
        } else if (cin.eof()) {
            throw "Input ended unexpectedly.";
        }
        cout << "Invalid input. Negative values are not allowed; zero is accepted.\n";
        clearLine();
    }
}

// Overload 3: whole number between minimum and maximum.
int InputReader::read(const char* prompt, int minimum, int maximum)
{
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minimum && value <= maximum) return value;
        if (cin.eof()) throw "Input ended unexpectedly.";
        cout << "Invalid choice. Enter a number from " << minimum
             << " to " << maximum << ".\n";
        clearLine();
    }
}

bool InputReader::readYesNo(const char* prompt)
{
    char answer;
    while (true) {
        cout << prompt << " (Y/N): ";
        if (cin >> answer) {
            if (answer == 'Y' || answer == 'y') return true;
            if (answer == 'N' || answer == 'n') return false;
        } else if (cin.eof()) {
            throw "Input ended unexpectedly.";
        }
        cout << "Please enter Y or N.\n";
        clearLine();
    }
}

// ===================== MaterialCost and Layer =====================

MaterialCost::MaterialCost()
    : name(""), quantity(0.0), unit(""), unitPrice(0.0) {}

MaterialCost::MaterialCost(const char* materialName, double materialQuantity,
                           const char* quantityUnit, double pricePerUnit)
    : name(materialName), quantity(materialQuantity),
      unit(quantityUnit), unitPrice(pricePerUnit) {}

const char* MaterialCost::getName() const { return name; }

double MaterialCost::getTotalCost() const { return quantity * unitPrice; }

void MaterialCost::print() const
{
    cout << name << ": " << quantity << " " << unit << " x ";
    printMoney(unitPrice);
    cout << " IQD = ";
    printMoney(getTotalCost());
    cout << " IQD\n";
}

Layer::Layer() : thickness(0.0), material() {}

Layer::Layer(const char* layerName, double layerThickness,
             double volume, double pricePerCubicMeter)
    : thickness(layerThickness),
      material(layerName, volume, "m3", pricePerCubicMeter) {}

double Layer::getThickness() const { return thickness; }
const MaterialCost& Layer::getMaterial() const { return material; }

// ===================== WorkSection (base class) =====================

WorkSection::WorkSection(const char* sectionName) : name(sectionName) {}

WorkSection::~WorkSection() {}

const char* WorkSection::getName() const { return name; }

void WorkSection::printHeader() const
{
    cout << "\n--- " << name << " ---\n";
}

// ===================== PavingSection =====================

PavingSection::PavingSection() : WorkSection("Paving and Layers") {}

void PavingSection::readInput(double roadLength, double roadWidth)
{
    const char* names[3] = {"Subbase", "Base Course", "Asphalt"};
    for (int i = 0; i < 3; i++) {
        cout << "\n" << names[i] << " Layer\n";
        double thickness = InputReader::read("Enter thickness (meters): ");
        double price = InputReader::read("Enter price per cubic meter (IQD): ", true);
        layers[i] = Layer(names[i], thickness, roadLength * roadWidth * thickness, price);
    }
}

double PavingSection::calculateCost() const
{
    double total = 0.0;
    for (int i = 0; i < 3; i++) total += layers[i].getMaterial().getTotalCost();
    return total;
}

void PavingSection::printDetails() const
{
    printHeader();
    double highest = 0.0;
    for (int i = 0; i < 3; i++) {
        cout << "Thickness " << layers[i].getThickness() << " m | ";
        layers[i].getMaterial().print();
        if (layers[i].getMaterial().getTotalCost() > highest)
            highest = layers[i].getMaterial().getTotalCost();
    }
    cout << "Highest layer cost: ";
    printMoney(highest);
    cout << " IQD\n" << name << " Total: ";
    printMoney(calculateCost());
    cout << " IQD\n";
}

// ===================== SidewalkCurbSection =====================

SidewalkCurbSection::SidewalkCurbSection()
    : WorkSection("Sidewalks and Curbs"), sides(1), concrete(), curb() {}

void SidewalkCurbSection::readInput(double roadLength, double)
{
    cout << "\n" << name << "\n";
    sides = InputReader::read("Number of sides (1 or 2): ", 1, 2);
    double sidewalkWidth = InputReader::read("Enter sidewalk width (meters): ");
    double sidewalkThickness = InputReader::read("Enter sidewalk thickness (meters): ");
    double concretePrice = InputReader::read("Enter concrete price per m3 (IQD): ", true);
    double curbPrice = InputReader::read("Enter curb price per meter (IQD): ", true);

    concrete = MaterialCost("Sidewalk concrete",
                            roadLength * sidewalkWidth * sidewalkThickness * sides,
                            "m3", concretePrice);
    curb = MaterialCost("Curb", roadLength * sides, "m", curbPrice);
}

double SidewalkCurbSection::calculateCost() const
{
    return concrete.getTotalCost() + curb.getTotalCost();
}

void SidewalkCurbSection::printDetails() const
{
    printHeader();
    cout << "Selected sides: " << sides << "\n";
    concrete.print();
    curb.print();
    cout << name << " Total: ";
    printMoney(calculateCost());
    cout << " IQD\n";
}

// ===================== StreetLightingSection =====================

StreetLightingSection::StreetLightingSection()
    : WorkSection("Street Lighting"), poleCount(0), pricePerPole(0.0) {}

void StreetLightingSection::readInput(double, double)
{
    cout << "\n" << name << "\n";
    poleCount = InputReader::read("Enter number of lighting poles: ", 1, 100000);
    pricePerPole = InputReader::read("Enter price per pole (IQD): ", true);
}

double StreetLightingSection::calculateCost() const
{
    return poleCount * pricePerPole;
}

void StreetLightingSection::printDetails() const
{
    printHeader();
    cout << "Number of poles: " << poleCount << "\nPrice per pole: ";
    printMoney(pricePerPole);
    cout << " IQD\n" << name << " Total: ";
    printMoney(calculateCost());
    cout << " IQD\n";
}

// ===================== StormwaterDrainageSection =====================

const double StormwaterDrainageSection::PIPE_PRICE_PER_METER = 30000.0;
const double StormwaterDrainageSection::MANHOLE_PRICE = 250000.0;

StormwaterDrainageSection::StormwaterDrainageSection()
    : WorkSection("Stormwater Drainage"), pipe(), manholeCount(0) {}

void StormwaterDrainageSection::readInput(double, double)
{
    cout << "\n" << name << "\n";
    double pipeLength = InputReader::read("Enter drainage pipe length (meters): ");
    manholeCount = InputReader::read("Enter number of manholes: ", 1, 100000);
    pipe = MaterialCost("Drainage pipe", pipeLength, "m", PIPE_PRICE_PER_METER);
}

double StormwaterDrainageSection::calculateCost() const
{
    return pipe.getTotalCost() + manholeCount * MANHOLE_PRICE;
}

void StormwaterDrainageSection::printDetails() const
{
    printHeader();
    pipe.print();
    cout << "Manholes: " << manholeCount << " x ";
    printMoney(MANHOLE_PRICE);
    cout << " IQD = ";
    printMoney(manholeCount * MANHOLE_PRICE);
    cout << " IQD\n" << name << " Total: ";
    printMoney(calculateCost());
    cout << " IQD\n";
}

// ===================== RoadProject =====================

RoadProject::RoadProject() : length(0.0), width(0.0)
{
    sections[0] = &paving;
    sections[1] = &sidewalks;
    sections[2] = &lighting;
    sections[3] = &drainage;
    for (int i = 0; i < 4; i++) selected[i] = false;
}

RoadProject::~RoadProject()
{
    cout << "Project closed.\n";
}

bool RoadProject::selectSections()
{
    while (true) {
        cout << "\n========== SELECT WORK SECTIONS ==========\n";
        bool any = false;
        for (int i = 0; i < 4; i++) {
            cout << "Include " << sections[i]->getName();
            selected[i] = InputReader::readYesNo("?");
            if (selected[i]) any = true;
        }
        if (!any) {
            cout << "Select at least one section.\n";
            continue;
        }

        cout << "\nSelected sections:\n";
        for (int i = 0; i < 4; i++)
            if (selected[i]) cout << "- " << sections[i]->getName() << "\n";

        cout << "1. Confirm selection\n2. Change selection\n0. Cancel project\n";
        int choice = InputReader::read("Choose: ", 0, 2);
        if (choice == 1) return true;
        if (choice == 0) return false;
    }
}

void RoadProject::readAllInputs()
{
    cout << "\n========== ROAD INFORMATION ==========\n";
    length = InputReader::read("Enter road length (meters): ");
    width = InputReader::read("Enter road width (meters): ");

    for (int i = 0; i < 4; i++)
        if (selected[i]) sections[i]->readInput(length, width);  // polymorphic call
}

double RoadProject::calculateTotal() const
{
    double total = 0.0;
    for (int i = 0; i < 4; i++)
        if (selected[i]) total += sections[i]->calculateCost();  // polymorphic call
    return total;
}

void RoadProject::printReport() const
{
    cout << "\n============================================================\n"
         << "                 ROADWORKS COST REPORT\n"
         << "============================================================\n"
         << "Road dimensions: " << length << " m x " << width << " m\n";

    for (int i = 0; i < 4; i++)
        if (selected[i]) sections[i]->printDetails();            // polymorphic call

    cout << "\n============================================================\n"
         << "PROJECT TOTAL: ";
    printMoney(calculateTotal());
    cout << " IQD\nNo discount or contingency has been applied.\n"
         << "============================================================\n";
}

void RoadProject::run()
{
    cout.setf(ios::fixed);
    cout.precision(2);

    cout << "\n===============================================\n"
         << "          ROADWORKS COST ESTIMATION SYSTEM\n"
         << "===============================================\n";

    if (!selectSections()) {
        cout << "Project cancelled. No calculation was performed.\n";
        return;
    }

    while (true) {
        readAllInputs();
        cout << "\n========== REVIEW BEFORE FINAL CALCULATION ==========\n";
        printReport();

        cout << "\n1. Confirm and finish\n"
             << "2. Re-enter project information\n"
             << "0. Cancel project\n";
        int choice = InputReader::read("Choose: ", 0, 2);

        if (choice == 1) {
            cout << "\nProject calculation confirmed.\n";
            printReport();
            cout << "Thank you for using RoadWorks Cost Estimation System.\n";
            return;
        }
        if (choice == 0) {
            cout << "Project cancelled. No final calculation was accepted.\n";
            return;
        }
        cout << "\nPlease enter the project information again.\n";
    }
}

// ===================== main.cpp =====================
int main()
{
    try {
        RoadProject project;
        project.run();
    }
    catch (const char* message) {
        cerr << "\nProgram stopped safely: " << message << "\n";
        return 1;
    }
    return 0;
}
