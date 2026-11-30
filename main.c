#include <stdio.h>
#include <string.h>

void clearInput(void) {
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

typedef struct{             // Store information about each element
    int atomicNumber;
    char symbol[4];
    char name[30];
    int group;
    int period;
    char block;
    char category[30];
    double atomicMass;
    char configuration[100];
    char shellConfiguration[30];
}Element;


void printElement(Element element){         // Print all information about one element
    printf("\n--- Element Information ---\n");
    printf("Atomic Number: %d\n", element.atomicNumber);
    printf("Symbol: %s\n", element.symbol);
    printf("Name: %s\n", element.name);
    printf("Group: %d\n", element.group);
    printf("Period: %d\n", element.period);
    printf("Block: %c\n", element.block);
    printf("Category: %s\n", element.category);
    printf("Atomic Mass: %.4f\n", element.atomicMass);
    printf("Configuration: %s\n", element.configuration);
    printf("Shell Configuration: %s\n", element.shellConfiguration);
}


void printElementRow(const Element *e){             // Print one element in a formatted row
    printf("%-4d %-4s %-16s %-6d %-6d %-6c %10.4f\n",
           e->atomicNumber, e->symbol, e->name,
           e->group, e->period, e->block, e->atomicMass);
}

void printRowHeader(void){      // Print the column headers
    printf("%-4s %-4s %-16s %-6s %-6s %-6s %10s\n",
           "No.", "Sym", "Name", "Group",
           "Period", "Block", "Mass");
}


void searchByName(Element elements[]){      // Search for an element by name or symbol
    char search[30];
    int found = 0;

    printf("Enter element name or symbol: ");
    scanf("%29s", search);

    for (int i = 1; i <= 120; i++){
        if (elements[i].atomicNumber != 0) {
            if (strcmp(elements[i].name, search) == 0 ||
                strcmp(elements[i].symbol, search) == 0) {

                printElement(elements[i]);
                found = 1;
                break;
                }
        }
    }

    if (found == 0){
        printf("Element not found.\n");
    }
}


void searchByGroup(Element elements[]){         // Find elements in a group using pointers
    int group;
    Element *groupElements[120];
    int count = 0;

    printf("Enter group number (1-18): ");
    if (scanf("%d", &group) != 1) {
        printf("Invalid input.\n");
        return;
    }

    if (group < 1 || group > 18){
        printf("Invalid group.\n");
        return;
    }

    for (int i = 1; i <= 120; i++){
        if (elements[i].atomicNumber != 0 &&
            elements[i].group == group) {

            groupElements[count] = &elements[i];
            count++;
            }
    }

    if (count == 0){
        printf("No elements found in this group.\n");
        return;
    }

    printf("\n--- Elements in Group %d ---\n", group);
    printRowHeader();
    for (int i = 0; i < count; i++){
        printElementRow(groupElements[i]);
    }
}


void searchByPeriod(Element elements[]){        // Find elements in a period using pointers
    int period;
    Element *periodElements[120];
    int count = 0;

    printf("Enter period (1-7): ");
    if (scanf("%d", &period) != 1){
        printf("Invalid input.\n");
        return;
    }

    if (period < 1 || period > 7){
        printf("Invalid period.\n");
        return;
    }

    for (int i = 1; i <= 120; i++) {
        if (elements[i].atomicNumber != 0 &&
            elements[i].period == period){
            periodElements[count] = &elements[i];
            count++;
            }
    }

    if (count == 0){
        printf("No elements found.\n");
        return;
    }
    printRowHeader();
    for (int i = 0; i < count; i++){
        printElementRow(periodElements[i]);
    }
}


void searchByBlock(Element elements[]){     // Find elements in a block using pointers
    char block;
    Element *blockElements[120];
    int count = 0;

    printf("Enter block (s, p, d, f): ");
    scanf(" %c", &block);

    for (int i = 1; i <= 120; i++){
        if (elements[i].atomicNumber != 0 &&
            elements[i].block == block){
            blockElements[count] = &elements[i];
            count++;
            }
    }

    if (count == 0){
        printf("No elements found.\n");
        return;
    }
    printRowHeader();
    for (int i = 0; i < count; i++){
        printElementRow(blockElements[i]);
    }
}


void searchByMass(Element elements[]){          // Search for elements by atomic mass
    double mass;
    int found = 0;

    printf("Enter atomic mass: ");
    if (scanf("%lf", &mass) != 1){
        printf("Invalid input.\n");
        return;
    }

    for (int i = 1; i <= 120; i++){
        if (elements[i].atomicNumber != 0 &&
            elements[i].atomicMass >= mass - 0.01 &&
            elements[i].atomicMass <= mass + 0.01){

            printElement(elements[i]);
            found = 1;
            }
    }

    if (found == 0){
        printf("Element not found.\n");
    }
}


void printByAtomicNumber(Element elements[]){           // Print elements in atomic number order
    printf("\n===== PERIODIC TABLE =====\n");
    printf("%-8s %-10s %-20s %-12s\n",
           "Number", "Symbol", "Name", "Mass");

    for (int i = 1; i <= 120; i++) {
        if (elements[i].atomicNumber != 0){
            printf("%-8d %-10s %-20s %-12.4f\n",
                   elements[i].atomicNumber,
                   elements[i].symbol,
                   elements[i].name,
                   elements[i].atomicMass);
        }
    }
}


void printAlphabetically(Element elements[]){           // Sort and print elements alphabetically
    Element *sorted[120];
    Element *temp;
    int count = 0;

    for (int i = 1; i <= 120; i++) {
        if (elements[i].atomicNumber != 0){
            sorted[count] = &elements[i];
            count++;
        }
    }


    for (int i = 0; i < count - 1; i++){
        for (int j = i + 1; j < count; j++){
            if (strcmp(sorted[i]->name, sorted[j]->name) > 0){
                temp = sorted[i];
                sorted[i] = sorted[j];
                sorted[j] = temp;
            }
        }
    }

    printf("\n===== ALPHABETICAL ORDER =====\n");
    printf("%-8s %-10s %-20s %-12s\n",
           "Number", "Symbol", "Name", "Mass");

    for (int i = 0; i < count; i++){
        printf("%-8d %-10s %-20s %-12.4f\n",
               sorted[i]->atomicNumber,
               sorted[i]->symbol,
               sorted[i]->name,
               sorted[i]->atomicMass);
    }
}


void addElement(Element elements[]){        // Allow the user to add a new element
    Element newElement;

    printf("Enter atomic number (1-120): ");
    if (scanf("%d", &newElement.atomicNumber) != 1) {
        printf("Invalid input.\n");
        return;
    }

    int number = newElement.atomicNumber;

    if (number < 1 || number > 120) {
        printf("Invalid atomic number.\n");
        return;
    }

    if (elements[number].atomicNumber != 0) {
        printf("Element already exists.\n");
        return;
    }

    printf("Enter symbol: ");
    scanf("%3s", newElement.symbol);

    printf("Enter name: ");
    scanf("%29s", newElement.name);

    printf("Enter group (0 if not assigned): ");
    if (scanf("%d", &newElement.group) != 1) return;

    printf("Enter period: ");
    if (scanf("%d", &newElement.period) != 1) return;

    printf("Enter block (s, p, d, f): ");
    if (scanf(" %c", &newElement.block) != 1) return;

    printf("Enter category: ");
    scanf(" %29[^\n]", newElement.category);

    printf("Enter atomic mass: ");
    if (scanf("%lf", &newElement.atomicMass) != 1) return;

    printf("Enter electron configuration: ");
    scanf(" %99[^\n]", newElement.configuration);

    printf("Enter shell configuration: ");
    scanf(" %29[^\n]", newElement.shellConfiguration);

    elements[number] = newElement;

    printf("\nElement added successfully!\n");
}
static const Element initialElements[121] = {       // Initial data for the periodic table
    [1] = {1, "H", "Hydrogen", 1, 1, 's', "Nonmetal", 1.00800, "1s1", "1"},
    [2] = {2, "He", "Helium", 18, 1, 's', "Noble gas", 4.00300, "1s2", "2"},
    [3] = {3, "Li", "Lithium", 1, 2, 's', "Alkali metal", 6.94100, "1s2 2s1", "2,1"},
    [4] = {4, "Be", "Beryllium", 2, 2, 's', "Alkaline earth metal", 9.01200, "1s2 2s2", "2,2"},
    [5] = {5, "B", "Boron", 13, 2, 'p', "Metalloid", 10.81200, "1s2 2s2 2p1", "2,3"},
    [6] = {6, "C", "Carbon", 14, 2, 'p', "Nonmetal", 12.01100, "1s2 2s2 2p2", "2,4"},
    [7] = {7, "N", "Nitrogen", 15, 2, 'p', "Nonmetal", 14.00700, "1s2 2s2 2p3", "2,5"},
    [8] = {8, "O", "Oxygen", 16, 2, 'p', "Nonmetal", 15.99900, "1s2 2s2 2p4", "2,6"},
    [9] = {9, "F", "Fluorine", 17, 2, 'p', "Halogen", 18.99800, "1s2 2s2 2p5", "2,7"},
    [10] = {10, "Ne", "Neon", 18, 2, 'p', "Noble gas", 20.18000, "1s2 2s2 2p6", "2,8"},
    [11] = {11, "Na", "Sodium", 1, 3, 's', "Alkali metal", 22.99000, "1s2 2s2 2p6 3s1", "2,8,1"},
    [12] = {12, "Mg", "Magnesium", 2, 3, 's', "Alkaline earth metal", 24.30500, "1s2 2s2 2p6 3s2", "2,8,2"},
    [13] = {13, "Al", "Aluminium", 13, 3, 'p', "Post-transition metal", 26.98200, "1s2 2s2 2p6 3s2 3p1", "2,8,3"},
    [14] = {14, "Si", "Silicon", 14, 3, 'p', "Metalloid", 28.08600, "1s2 2s2 2p6 3s2 3p2", "2,8,4"},
    [15] = {15, "P", "Phosphorus", 15, 3, 'p', "Nonmetal", 30.97400, "1s2 2s2 2p6 3s2 3p3", "2,8,5"},
    [16] = {16, "S", "Sulfur", 16, 3, 'p', "Nonmetal", 32.06700, "1s2 2s2 2p6 3s2 3p4", "2,8,6"},
    [17] = {17, "Cl", "Chlorine", 17, 3, 'p', "Halogen", 35.45300, "1s2 2s2 2p6 3s2 3p5", "2,8,7"},
    [18] = {18, "Ar", "Argon", 18, 3, 'p', "Noble gas", 39.94800, "1s2 2s2 2p6 3s2 3p6", "2,8,8"},
    [19] = {19, "K", "Potassium", 1, 4, 's', "Alkali metal", 39.09800, "1s2 2s2 2p6 3s2 3p6 4s1", "2,8,8,1"},
    [20] = {20, "Ca", "Calcium", 2, 4, 's', "Alkaline earth metal", 40.07800, "1s2 2s2 2p6 3s2 3p6 4s2", "2,8,8,2"},
    [21] = {21, "Sc", "Scandium", 3, 4, 'd', "Transition metal", 44.95600, "1s2 2s2 2p6 3s2 3p6 4s2 3d1", "2,8,9,2"},
    [22] = {22, "Ti", "Titanium", 4, 4, 'd', "Transition metal", 47.86700, "1s2 2s2 2p6 3s2 3p6 4s2 3d2", "2,8,10,2"},
    [23] = {23, "V", "Vanadium", 5, 4, 'd', "Transition metal", 50.94400, "1s2 2s2 2p6 3s2 3p6 4s2 3d3", "2,8,11,2"},
    [24] = {24, "Cr", "Chromium", 6, 4, 'd', "Transition metal", 51.99600, "1s2 2s2 2p6 3s2 3p6 4s1 3d5", "2,8,13,1"},
    [25] = {25, "Mn", "Manganese", 7, 4, 'd', "Transition metal", 54.93800, "1s2 2s2 2p6 3s2 3p6 4s2 3d5", "2,8,13,2"},
    [26] = {26, "Fe", "Iron", 8, 4, 'd', "Transition metal", 55.84500, "1s2 2s2 2p6 3s2 3p6 4s2 3d6", "2,8,14,2"},
    [27] = {27, "Co", "Cobalt", 9, 4, 'd', "Transition metal", 58.93300, "1s2 2s2 2p6 3s2 3p6 4s2 3d7", "2,8,15,2"},
    [28] = {28, "Ni", "Nickel", 10, 4, 'd', "Transition metal", 58.69300, "1s2 2s2 2p6 3s2 3p6 4s2 3d8", "2,8,16,2"},
    [29] = {29, "Cu", "Copper", 11, 4, 'd', "Transition metal", 63.54600, "1s2 2s2 2p6 3s2 3p6 4s1 3d10", "2,8,18,1"},
    [30] = {30, "Zn", "Zinc", 12, 4, 'd', "Transition metal", 65.39000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10", "2,8,18,2"},
    [31] = {31, "Ga", "Gallium", 13, 4, 'p', "Post-transition metal", 69.72300, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p1", "2,8,18,3"},
    [32] = {32, "Ge", "Germanium", 14, 4, 'p', "Metalloid", 72.61000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p2", "2,8,18,4"},
    [33] = {33, "As", "Arsenic", 15, 4, 'p', "Metalloid", 74.92200, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p3", "2,8,18,5"},
    [34] = {34, "Se", "Selenium", 16, 4, 'p', "Nonmetal", 78.96000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p4", "2,8,18,6"},
    [35] = {35, "Br", "Bromine", 17, 4, 'p', "Halogen", 79.90400, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p5", "2,8,18,7"},
    [36] = {36, "Kr", "Krypton", 18, 4, 'p', "Noble gas", 83.80000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6", "2,8,18,8"},
    [37] = {37, "Rb", "Rubidium", 1, 5, 's', "Alkali metal", 85.46800, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s1", "2,8,18,8,1"},
    [38] = {38, "Sr", "Strontium", 2, 5, 's', "Alkaline earth metal", 87.62000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2", "2,8,18,8,2"},
    [39] = {39, "Y", "Yttrium", 3, 5, 'd', "Transition metal", 88.90600, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d1", "2,8,18,9,2"},
    [40] = {40, "Zr", "Zirconium", 4, 5, 'd', "Transition metal", 91.22400, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d2", "2,8,18,10,2"},
    [41] = {41, "Nb", "Niobium", 5, 5, 'd', "Transition metal", 92.90600, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s1 4d4", "2,8,18,12,1"},
    [42] = {42, "Mo", "Molybdenum", 6, 5, 'd', "Transition metal", 95.94000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s1 4d5", "2,8,18,13,1"},
    [43] = {43, "Tc", "Technetium", 7, 5, 'd', "Transition metal", 98.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d5", "2,8,18,13,2"},
    [44] = {44, "Ru", "Ruthenium", 8, 5, 'd', "Transition metal", 101.07000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s1 4d7", "2,8,18,15,1"},
    [45] = {45, "Rh", "Rhodium", 9, 5, 'd', "Transition metal", 102.90600, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s1 4d8", "2,8,18,16,1"},
    [46] = {46, "Pd", "Palladium", 10, 5, 'd', "Transition metal", 106.42000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 4d10", "2,8,18,18"},
    [47] = {47, "Ag", "Silver", 11, 5, 'd', "Transition metal", 107.86800, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s1 4d10", "2,8,18,18,1"},
    [48] = {48, "Cd", "Cadmium", 12, 5, 'd', "Transition metal", 112.41200, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10", "2,8,18,18,2"},
    [49] = {49, "In", "Indium", 13, 5, 'p', "Post-transition metal", 114.81800, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p1", "2,8,18,18,3"},
    [50] = {50, "Sn", "Tin", 14, 5, 'p', "Post-transition metal", 118.71100, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p2", "2,8,18,18,4"},
    [51] = {51, "Sb", "Antimony", 15, 5, 'p', "Metalloid", 121.76000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p3", "2,8,18,18,5"},
    [52] = {52, "Te", "Tellurium", 16, 5, 'p', "Metalloid", 127.60000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p4", "2,8,18,18,6"},
    [53] = {53, "I", "Iodine", 17, 5, 'p', "Halogen", 126.90400, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p5", "2,8,18,18,7"},
    [54] = {54, "Xe", "Xenon", 18, 5, 'p', "Noble gas", 131.29000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6", "2,8,18,18,8"},
    [55] = {55, "Cs", "Caesium", 1, 6, 's', "Alkali metal", 132.90500, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s1", "2,8,18,18,8,1"},
    [56] = {56, "Ba", "Barium", 2, 6, 's', "Alkaline earth metal", 137.32800, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2", "2,8,18,18,8,2"},
    [57] = {57, "La", "Lanthanum", 3, 6, 'd', "Lanthanide", 138.90600, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 5d1", "2,8,18,18,9,2"},
    [58] = {58, "Ce", "Cerium", 0, 6, 'f', "Lanthanide", 140.11600, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f1 5d1", "2,8,18,19,9,2"},
    [59] = {59, "Pr", "Praseodymium", 0, 6, 'f', "Lanthanide", 140.90800, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f3", "2,8,18,21,8,2"},
    [60] = {60, "Nd", "Neodymium", 0, 6, 'f', "Lanthanide", 144.24000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f4", "2,8,18,22,8,2"},
    [61] = {61, "Pm", "Promethium", 0, 6, 'f', "Lanthanide", 145.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f5", "2,8,18,23,8,2"},
    [62] = {62, "Sm", "Samarium", 0, 6, 'f', "Lanthanide", 150.36000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f6", "2,8,18,24,8,2"},
    [63] = {63, "Eu", "Europium", 0, 6, 'f', "Lanthanide", 151.96400, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f7", "2,8,18,25,8,2"},
    [64] = {64, "Gd", "Gadolinium", 0, 6, 'f', "Lanthanide", 157.25000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f7 5d1", "2,8,18,25,9,2"},
    [65] = {65, "Tb", "Terbium", 0, 6, 'f', "Lanthanide", 158.92500, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f9", "2,8,18,27,8,2"},
    [66] = {66, "Dy", "Dysprosium", 0, 6, 'f', "Lanthanide", 162.50000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f10", "2,8,18,28,8,2"},
    [67] = {67, "Ho", "Holmium", 0, 6, 'f', "Lanthanide", 164.93000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f11", "2,8,18,29,8,2"},
    [68] = {68, "Er", "Erbium", 0, 6, 'f', "Lanthanide", 167.26000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f12", "2,8,18,30,8,2"},
    [69] = {69, "Tm", "Thulium", 0, 6, 'f', "Lanthanide", 168.93400, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f13", "2,8,18,31,8,2"},
    [70] = {70, "Yb", "Ytterbium", 0, 6, 'f', "Lanthanide", 173.04000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14", "2,8,18,32,8,2"},
    [71] = {71, "Lu", "Lutetium", 0, 6, 'f', "Lanthanide", 174.96700, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d1", "2,8,18,32,9,2"},
    [72] = {72, "Hf", "Hafnium", 4, 6, 'd', "Transition metal", 178.49000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d2", "2,8,18,32,10,2"},
    [73] = {73, "Ta", "Tantalum", 5, 6, 'd', "Transition metal", 180.94800, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d3", "2,8,18,32,11,2"},
    [74] = {74, "W", "Tungsten", 6, 6, 'd', "Transition metal", 183.84000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d4", "2,8,18,32,12,2"},
    [75] = {75, "Re", "Rhenium", 7, 6, 'd', "Transition metal", 186.20700, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d5", "2,8,18,32,13,2"},
    [76] = {76, "Os", "Osmium", 8, 6, 'd', "Transition metal", 190.23000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d6", "2,8,18,32,14,2"},
    [77] = {77, "Ir", "Iridium", 9, 6, 'd', "Transition metal", 192.21700, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d7", "2,8,18,32,15,2"},
    [78] = {78, "Pt", "Platinum", 10, 6, 'd', "Transition metal", 195.07800, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s1 4f14 5d9", "2,8,18,32,17,1"},
    [79] = {79, "Au", "Gold", 11, 6, 'd', "Transition metal", 196.96700, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s1 4f14 5d10", "2,8,18,32,18,1"},
    [80] = {80, "Hg", "Mercury", 12, 6, 'd', "Transition metal", 200.59000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10", "2,8,18,32,18,2"},
    [81] = {81, "Tl", "Thallium", 13, 6, 'p', "Post-transition metal", 204.38300, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p1", "2,8,18,32,18,3"},
    [82] = {82, "Pb", "Lead", 14, 6, 'p', "Post-transition metal", 207.20000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p2", "2,8,18,32,18,4"},
    [83] = {83, "Bi", "Bismuth", 15, 6, 'p', "Post-transition metal", 208.98000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p3", "2,8,18,32,18,5"},
    [84] = {84, "Po", "Polonium", 16, 6, 'p', "Post-transition metal", 209.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p4", "2,8,18,32,18,6"},
    [85] = {85, "At", "Astatine", 17, 6, 'p', "Halogen", 210.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p5", "2,8,18,32,18,7"},
    [86] = {86, "Rn", "Radon", 18, 6, 'p', "Noble gas", 222.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6", "2,8,18,32,18,8"},
    [87] = {87, "Fr", "Francium", 1, 7, 's', "Alkali metal", 223.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s1", "2,8,18,32,18,8,1"},
    [88] = {88, "Ra", "Radium", 2, 7, 's', "Alkaline earth metal", 226.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2", "2,8,18,32,18,8,2"},
    [89] = {89, "Ac", "Actinium", 3, 7, 'd', "Actinide", 227.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 6d1", "2,8,18,32,18,9,2"},
    [90] = {90, "Th", "Thorium", 0, 7, 'f', "Actinide", 232.03800, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 6d2", "2,8,18,32,18,10,2"},
    [91] = {91, "Pa", "Protactinium", 0, 7, 'f', "Actinide", 231.03600, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f2 6d1", "2,8,18,32,20,9,2"},
    [92] = {92, "U", "Uranium", 0, 7, 'f', "Actinide", 238.02900, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f3 6d1", "2,8,18,32,21,9,2"},
    [93] = {93, "Np", "Neptunium", 0, 7, 'f', "Actinide", 237.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f4 6d1", "2,8,18,32,22,9,2"},
    [94] = {94, "Pu", "Plutonium", 0, 7, 'f', "Actinide", 244.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f6", "2,8,18,32,24,8,2"},
    [95] = {95, "Am", "Americium", 0, 7, 'f', "Actinide", 243.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f7", "2,8,18,32,25,8,2"},
    [96] = {96, "Cm", "Curium", 0, 7, 'f', "Actinide", 247.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f7 6d1", "2,8,18,32,25,9,2"},
    [97] = {97, "Bk", "Berkelium", 0, 7, 'f', "Actinide", 247.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f9", "2,8,18,32,27,8,2"},
    [98] = {98, "Cf", "Californium", 0, 7, 'f', "Actinide", 251.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f10", "2,8,18,32,28,8,2"},
    [99] = {99, "Es", "Einsteinium", 0, 7, 'f', "Actinide", 252.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f11", "2,8,18,32,29,8,2"},
    [100] = {100, "Fm", "Fermium", 0, 7, 'f', "Actinide", 257.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f12", "2,8,18,32,30,8,2"},
    [101] = {101, "Md", "Mendelevium", 0, 7, 'f', "Actinide", 258.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f13", "2,8,18,32,31,8,2"},
    [102] = {102, "No", "Nobelium", 0, 7, 'f', "Actinide", 259.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f14", "2,8,18,32,32,8,2"},
    [103] = {103, "Lr", "Lawrencium", 0, 7, 'f', "Actinide", 262.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f14 7p1", "2,8,18,32,32,8,3"},
    [104] = {104, "Rf", "Rutherfordium", 4, 7, 'd', "Transition metal", 267.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f14 6d2", "2,8,18,32,32,10,2"},
    [105] = {105, "Db", "Dubnium", 5, 7, 'd', "Transition metal", 268.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f14 6d3", "2,8,18,32,32,11,2"},
    [106] = {106, "Sg", "Seaborgium", 6, 7, 'd', "Transition metal", 269.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f14 6d4", "2,8,18,32,32,12,2"},
    [107] = {107, "Bh", "Bohrium", 7, 7, 'd', "Transition metal", 270.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f14 6d5", "2,8,18,32,32,13,2"},
    [108] = {108, "Hs", "Hassium", 8, 7, 'd', "Transition metal", 269.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f14 6d6", "2,8,18,32,32,14,2"},
    [109] = {109, "Mt", "Meitnerium", 9, 7, 'd', "Transition metal", 278.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f14 6d7", "2,8,18,32,32,15,2"},
    [110] = {110, "Ds", "Darmstadtium", 10, 7, 'd', "Transition metal", 281.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s1 5f14 6d9", "2,8,18,32,32,17,1"},
    [111] = {111, "Rg", "Roentgenium", 11, 7, 'd', "Transition metal", 281.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s1 5f14 6d10", "2,8,18,32,32,18,1"},
    [112] = {112, "Cn", "Copernicium", 12, 7, 'd', "Transition metal", 285.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f14 6d10", "2,8,18,32,32,18,2"},
    [113] = {113, "Nh", "Nihonium", 13, 7, 'p', "Post-transition metal", 284.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f14 6d10 7p1", "2,8,18,32,32,18,3"},
    [114] = {114, "Fl", "Flerovium", 14, 7, 'p', "Post-transition metal", 289.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f14 6d10 7p2", "2,8,18,32,32,18,4"},
    [115] = {115, "Mc", "Moscovium", 15, 7, 'p', "Post-transition metal", 288.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f14 6d10 7p3", "2,8,18,32,32,18,5"},
    [116] = {116, "Lv", "Livermorium", 16, 7, 'p', "Post-transition metal", 293.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f14 6d10 7p4", "2,8,18,32,32,18,6"},
    [117] = {117, "Ts", "Tennessine", 17, 7, 'p', "Halogen", 292.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f14 6d10 7p5", "2,8,18,32,32,18,7"},
    [118] = {118, "Og", "Oganesson", 18, 7, 'p', "Noble gas", 294.00000, "1s2 2s2 2p6 3s2 3p6 4s2 3d10 4p6 5s2 4d10 5p6 6s2 4f14 5d10 6p6 7s2 5f14 6d10 7p6", "2,8,18,32,32,18,8"},
};


int main(void){             // Main program and interactive menu
    Element elements[121];
    memcpy(elements, initialElements, sizeof(elements));
    int option;
    int number;

    while (1){
        printf("\n===== PERIODIC TABLE MENU =====\n");
        printf("1. Search by atomic number\n");
        printf("2. Search by name or symbol\n");
        printf("3. Search by group\n");
        printf("4. Search by period\n");
        printf("5. Search by block\n");
        printf("6. Search by atomic mass\n");
        printf("7. Print by atomic number\n");
        printf("8. Print alphabetically\n");
        printf("9. Add new element\n");
        printf("10. Exit\n");
        printf("Choose an option: ");

        if (scanf("%d", &option) != 1){
            printf("Invalid input.\n");
            clearInput();
            continue;
        }

        switch (option){
            case 1:
                printf("Enter atomic number: ");
                if (scanf("%d", &number) != 1) {
                    printf("Invalid input.\n");
                    clearInput();
                    break;
                }


                if (number >= 1 && number <= 120 &&
                    elements[number].atomicNumber != 0){
                    printElement(elements[number]);
                    } else{
                        printf("Element not found.\n");
                    }
                break;

            case 2:
                searchByName(elements);
                break;

            case 3:
                searchByGroup(elements);
                break;


            case 4:
                searchByPeriod(elements);
                break;

            case 5:
                searchByBlock(elements);
                break;

            case 6:
                searchByMass(elements);
                break;

            case 7:
                printByAtomicNumber(elements);
                break;

            case 8:
                printAlphabetically(elements);
                break;


            case 9:
                addElement(elements);
                break;

            case 10:
                printf("Goodbye!\n");
                return 0;

            default:
                printf("Invalid option. Try again.\n");
        }
    }

    return 0;
}