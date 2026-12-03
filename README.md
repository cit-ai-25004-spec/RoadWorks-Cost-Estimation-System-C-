# 🏗️ RoadWorks Cost Estimation System (C++)(https://ahmed-naser.netlify.app/رابط الموقع)

An Object-Oriented **RoadWorks Cost Estimation System** developed using C++. The project is designed to calculate and estimate the construction costs of selected road infrastructure components through an organized and systematic approach.

The system provides a structured method for managing road construction data, calculating material quantities, estimating individual construction costs, and generating a comprehensive final project report.

The application is divided into four main construction sections, allowing users to select the required components and perform cost calculations according to the supplied project information.

---

## 🚀 Main Features

- **Flexible Project Configuration:** Allows users to select the required construction sections according to project requirements.

- **Paving and Layers Estimation:** Calculates material quantities and construction costs for the three main road pavement layers:
  - Subbase Layer
  - Base Course Layer
  - Asphalt Layer

- **Sidewalk and Curb Estimation:** Calculates sidewalk concrete quantities, concrete costs, and curb construction costs for one or both sides of the road.

- **Street Lighting Estimation:** Calculates the total installation cost of lighting poles based on their quantity and individual prices.

- **Stormwater Drainage Estimation:** Estimates drainage pipe and inspection manhole costs based on project measurements and user-provided prices.

- **Automated Cost Calculation:** Performs mathematical calculations for individual materials and construction sections.

- **Input Validation:** Checks numerical entries and prevents invalid measurements, negative values, and incorrect menu selections.

- **Detailed Financial Reporting:** Generates an organized report displaying construction quantities, material prices, individual costs, section totals, and the overall project cost.

- **Project Review and Confirmation:** Provides options to confirm the calculated results, re-enter project information, or cancel the project.

- **Highest Layer Cost Analysis:** Identifies the highest individual cost among the pavement layers.

---

## 🛠️ Technologies and Programming Concepts

**Programming Language:** C++

**Programming Standard:** C++11

**Programming Paradigm:** Object-Oriented Programming (OOP)

### C++ Concepts Applied

| Programming Concept | Implementation in the Project |
|---|---|
| Classes and Objects | Represent different road construction components and project entities. |
| Encapsulation | Organizes data members and provides controlled access through class methods. |
| Abstraction | Uses an abstract base class to define common operations for construction sections. |
| Inheritance | Enables specialized construction classes to inherit shared functionality. |
| Polymorphism | Allows different construction sections to implement common operations independently. |
| Constructors | Initialize project objects, materials, and construction sections. |
| Structures (`struct`) | Organize shared road information. |
| Functions | Separate data collection, validation, calculations, and reporting operations. |
| Arrays and Containers | Uses `std::vector` to manage construction layers and selected sections. |
| Conditional Statements | Control project decisions and construction section selection. |
| Loops | Manage repeated input operations and project workflow. |
| Exception Handling | Handles invalid data and unexpected input termination. |
| STL Algorithms | Uses sorting operations to identify the highest paving layer cost. |

---

## 🏛️ System Architecture

The project follows a modular Object-Oriented architecture. Each class has a specific responsibility, improving code organization, maintainability, and separation of concerns.

| Class | Main Responsibility |
|---|---|
| `RoadProject` | Coordinates the overall project workflow and selected construction sections. |
| `WorkSection` | Abstract base class defining common operations for construction sections. |
| `PavingSection` | Manages pavement layers and calculates their individual and total costs. |
| `SidewalkCurbSection` | Calculates sidewalk concrete quantities and curb costs. |
| `StreetLightingSection` | Manages lighting pole information and calculates installation costs. |
| `StormwaterDrainageSection` | Manages drainage pipes and inspection manholes and calculates their costs. |
| `MaterialCost` | Stores material information, quantities, and pricing data. |
| `InputReader` | Collects user input and validates numerical entries. |
| `RoadDimensions` | Stores the shared dimensions of the road project. |

### Object-Oriented Design

The system applies several important OOP principles:

- **Encapsulation:** Keeps class data organized and protects internal data members.
- **Inheritance:** Uses `WorkSection` as a common base for the four construction sections.
- **Polymorphism:** Executes section-specific calculations and reports through virtual functions.
- **Abstraction:** Defines common behavior while allowing each construction section to implement its own calculations.
- **Composition:** Organizes project components and material objects through relationships between classes.

---

## 🛣️ Main Construction Sections

### 1. Paving and Layers

This section estimates the quantities and costs of the three primary pavement layers.

**Included Components:**

- Subbase Layer
- Base Course Layer
- Asphalt Layer

**Calculation Method:**

The system calculates the road surface area and uses the supplied layer information to determine the required material quantity.

**Mathematical Formulas:**

Road Surface Area:

`Area = Road Length × Road Width`

Material Quantity:

`Quantity = Area × Layer Thickness`

Individual Layer Cost:

`Layer Cost = Material Quantity × Unit Price`

Total Paving Cost:

`Paving Total = Subbase Cost + Base Course Cost + Asphalt Cost`

The system also compares the individual layer costs and identifies the highest one.

### 2. Sidewalks and Curbs

This section calculates the required sidewalk concrete quantity and the associated curb construction expenses.

**Required Information:**

- Number of selected sides.
- Sidewalk dimensions.
- Concrete unit price.
- Curb unit price.

**Mathematical Formulas:**

Sidewalk Concrete Quantity:

`Concrete Quantity = Road Length × Sidewalk Width × Sidewalk Thickness × Number of Sides`

Curb Quantity:

`Curb Quantity = Road Length × Number of Sides`

Concrete Cost:

`Concrete Cost = Concrete Quantity × Concrete Unit Price`

Curb Cost:

`Curb Cost = Curb Quantity × Curb Unit Price`

Total Section Cost:

`Sidewalk and Curb Total = Concrete Cost + Curb Cost`

### 3. Street Lighting

This section estimates the cost of installing street lighting poles along the road project.

**Required Information:**

- Number of lighting poles.
- Price of each lighting pole.

**Mathematical Formula:**

`Lighting Cost = Number of Poles × Price per Pole`

### 4. Stormwater Drainage

This section estimates the financial requirements for the stormwater drainage system.

It includes two main components:

- Drainage Pipes
- Inspection Manholes

**Required Information:**

- Drainage pipe quantity.
- Pipe price.
- Number of inspection manholes.
- Price per manhole.

**Mathematical Formulas:**

Drainage Pipe Cost:

`Pipe Cost = Pipe Quantity × Pipe Unit Price`

Manhole Cost:

`Manhole Cost = Number of Manholes × Price per Manhole`

Total Drainage Cost:

`Drainage Total = Pipe Cost + Manhole Cost`

---

## 📋 User Input and System Results

The following table describes the information entered by the user and the corresponding system operations.

| User Input | System Operation | Expected Result |
|---|---|---|
| Road Length | Stores project length | Used in construction calculations |
| Road Width | Stores project width | Determines road surface area |
| Subbase Information | Calculates material quantity and cost | Subbase cost |
| Base Course Information | Calculates material quantity and cost | Base Course cost |
| Asphalt Information | Calculates material quantity and cost | Asphalt cost |
| Number of Sidewalk Sides | Determines the number of selected sides | Sidewalk and curb quantities |
| Sidewalk Information | Calculates concrete requirements | Concrete cost |
| Curb Price | Calculates curb construction expenses | Total curb cost |
| Number of Lighting Poles | Determines lighting quantity | Lighting cost |
| Price per Pole | Calculates installation expenses | Total lighting cost |
| Drainage Pipe Information | Calculates drainage pipe expenses | Pipe cost |
| Number of Manholes | Determines inspection manhole quantity | Manhole quantity |
| Manhole Price | Calculates manhole expenses | Total manhole cost |
| Menu Selection | Controls program operations | Executes the selected action |

### Financial Data Processing

All user-provided construction prices are processed by the program and used in the corresponding cost calculations.

The final financial report presents the calculated amounts in Iraqi Dinars (IQD).

---

## 📊 Overall Project Cost Calculation

After processing all selected construction sections, the system combines their individual costs to determine the estimated project cost.

**Overall Cost Formula:**

`Total Project Cost = Paving Total + Sidewalks and Curbs Total + Street Lighting Total + Stormwater Drainage Total`

Only the construction sections selected by the user are included in the overall project calculation.

### Final Report Contents

The system generates a structured financial report containing:

- General road project information.
- Selected construction sections.
- Material quantities.
- Individual material costs.
- Construction section subtotals.
- Highest paving layer cost.
- Overall estimated project cost.

---

## 🔄 System Workflow

The application follows a structured sequence of operations:

1. **System Initialization:** Initializes the RoadWorks Cost Estimation System.
2. **Construction Section Selection:** Allows the user to select the required project components.
3. **Selection Confirmation:** Displays the selected sections and provides confirmation or modification options.
4. **Project Information Collection:** Requests the general road information.
5. **Construction Data Collection:** Collects the required measurements, quantities, and prices for each selected section.
6. **Data Validation:** Checks the entered information before processing.
7. **Cost Calculation:** Performs the required mathematical operations for each construction component.
8. **Report Generation:** Displays a detailed breakdown of the estimated construction costs.
9. **Final Review:** Allows the user to confirm the calculation, re-enter project information, or cancel the project.

---

## 🛡️ Input Validation and Error Handling

The system incorporates validation mechanisms to improve the reliability of entered data and prevent common input errors.

These mechanisms include:

- Checking that required numerical values are valid and finite.
- Rejecting negative measurements.
- Rejecting negative construction prices.
- Allowing zero prices when applicable.
- Validating positive integer quantities.
- Checking menu selections against permitted options.
- Rejecting incomplete or incorrectly formatted numerical entries.
- Requiring at least one construction section to be selected.
- Handling unexpected input termination through exception handling.

These features help maintain data consistency throughout the project calculations.

---

## 📁 Project File Structure

The project consists of three main C++ source files:

```text
RoadWorks/
│
├── main.cpp
│
├── RoadWorks.h
│
└── RoadWorks.cpp
```

**File Description:**

- `main.cpp`: Contains the main function and initializes the project application.
- `RoadWorks.h`: Contains class declarations, structures, data members, and function prototypes.
- `RoadWorks.cpp`: Contains class implementations, input validation, construction calculations, and report generation.

---

## 🎯 Project Objectives

The primary objective of the RoadWorks Cost Estimation System is to demonstrate the practical application of C++ programming concepts in a civil engineering-related project.

The system aims to connect programming principles with mathematical calculations used in construction cost estimation.

The project demonstrates:

- Application of Object-Oriented Programming principles.
- Organization and management of engineering-related information.
- Implementation of mathematical calculations using C++.
- Development of modular and maintainable software.
- Use of inheritance, abstraction, and polymorphism.
- Validation and processing of user input.
- Automated estimation of construction quantities and costs.
- Generation of structured financial reports.

---

## ⚠️ Project Scope and Limitations

The application is designed as an educational cost-estimation system.

Its calculations depend on the information and prices supplied by the user. It does not independently determine market prices or perform detailed engineering design.

The current implementation does not separately calculate labor costs, equipment expenses, transportation expenses, taxes, administrative overhead, discounts, or contingency allowances.

The reported total therefore represents the estimated cost of the selected construction components based on the entered data.

---

## ✅ Conclusion

The **RoadWorks Cost Estimation System** represents a practical application of C++ Object-Oriented Programming in an engineering-related environment.

By integrating construction data management, mathematical calculations, input validation, and automated financial reporting, the system demonstrates how software development concepts can be applied to organize and estimate road construction expenses.

Its modular architecture provides a clear separation between construction components, allowing each section to perform its specific operations while contributing to the overall project calculation.

**Project Name:** RoadWorks Cost Estimation System  
**Programming Language:** C++  
**Programming Standard:** C++11  
**Programming Approach:** Object-Oriented Programming  
**Application Domain:** Road Construction Cost Estimation
