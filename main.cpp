#include "RoadWorks.h"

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
