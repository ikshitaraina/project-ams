#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PRODUCTS 100

/* Limits used for classifying products */
#define SMALL_VOL_LIMIT 500.0f
#define LARGE_VOL_LIMIT 2000.0f
#define LIGHT_LIMIT 1.0f
#define HEAVY_LIMIT 3.0f

/* Material codes */
enum { METAL = 1, PLASTIC = 2, WOOD = 3 };

/* Different product statuses */
enum { ACCEPTED = 0, REJECTED = 1, MISCLASSIFIED = 2 };

/* Material information and density ranges */
const char *matName[] = { "", "Metal", "Plastic", "Wood" };
const float minDens[] = { 0, 2.0f, 0.8f, 0.4f };
const float maxDens[] = { 0, 9.0f, 1.5f, 0.9f };
const char matBin[] = { ' ', 'A', 'B', 'C' };

typedef struct {
    int id;
    int material;
    float weight;
    float length, width, height;
    int defect;
    int priority;
    float volume;
    float density;
    int sizeClass;
    int weightClass;
    int status;
    char bin;
} Product;

/* Names used when displaying product information */
const char *sizeName[] = { "Small", "Medium", "Large" };
const char *weightName[] = { "Light", "Medium", "Heavy" };
const char *statusName[] = { "Accepted", "Rejected", "Misclassified" };

/* Removes any remaining characters from an input line */
static void clearLine(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* Reads an integer and checks that it is within the allowed range */
int readInt(const char *prompt, int lo, int hi)
{
    char input[100];
    char *end;
    long x;

    while (1) {
        printf("%s", prompt);

        if (fgets(input, sizeof(input), stdin) == NULL)
            exit(1);

        x = strtol(input, &end, 10);

        /* Skip spaces after the number */
        while (isspace((unsigned char)*end))
            end++;

        /* Check that the entire input is a valid integer */
        if (end != input && *end == '\0' && x >= lo && x <= hi) {
            return (int)x;
        }

        printf("  Invalid input. Enter a whole number from %d to %d.\n",
               lo, hi);
    }
}

/* Reads a positive decimal number */
float readPositiveFloat(const char *prompt)
{
    float x;
    int r;

    while (1) {
        printf("%s", prompt);

        r = scanf("%f", &x);

        if (r == EOF)
            exit(1);

        if (r == 1 && x > 0) {
            clearLine();
            return x;
        }

        printf("  Invalid input. Enter a number greater than 0.\n");
        clearLine();
    }
}

/* Checks whether a product ID has already been used */
int idExists(const Product list[], int n, int id)
{
    int i;

    for (i = 0; i < n; i++) {
        if (list[i].id == id)
            return 1;
    }

    return 0;
}

/* Calculates product measurements and decides its final status */
void classifyProduct(Product *p)
{
    /* Calculate volume and density */
    p->volume = p->length * p->width * p->height;
    p->density = (p->weight * 1000.0f) / p->volume;

    /* Classify the product based on its volume */
    if (p->volume < SMALL_VOL_LIMIT)
        p->sizeClass = 0;
    else if (p->volume <= LARGE_VOL_LIMIT)
        p->sizeClass = 1;
    else
        p->sizeClass = 2;

    /* Classify the product based on its weight */
    if (p->weight < LIGHT_LIMIT)
        p->weightClass = 0;
    else if (p->weight <= HEAVY_LIMIT)
        p->weightClass = 1;
    else
        p->weightClass = 2;

    /* Check for defects first, then check the density */
    if (p->defect) {
        p->status = REJECTED;
        p->bin = 'R';
    }
    else if (p->density < minDens[p->material] ||
             p->density > maxDens[p->material]) {
        p->status = MISCLASSIFIED;
        p->bin = 'X';
    }
    else {
        p->status = ACCEPTED;
        p->bin = matBin[p->material];
    }
}

/* Allows the user to enter details for new products */
void addProducts(Product list[], int *n)
{
    int count, i, id;

    if (*n >= MAX_PRODUCTS) {
        printf("Storage full (%d products).\n", MAX_PRODUCTS);
        return;
    }

    count = readInt("How many products do you want to enter? ",
                    1, MAX_PRODUCTS - *n);

    for (i = 0; i < count; i++) {
        Product p;

        printf("\n--- Product %d of %d ---\n", i + 1, count);

        /* Make sure each product has a unique ID */
        while (1) {
            id = readInt("Product ID (positive number): ", 1, 999999);

            if (idExists(list, *n, id)) {
                printf("  ID %d already exists. Enter a different ID.\n", id);
            }
            else {
                break;
            }
        }

        p.id = id;

        /* Get the remaining product details */
        p.weight = readPositiveFloat("Weight (kg): ");
        p.length = readPositiveFloat("Length (cm): ");
        p.width = readPositiveFloat("Width (cm): ");
        p.height = readPositiveFloat("Height (cm): ");

        p.material = readInt("Material (1=Metal, 2=Plastic, 3=Wood): ", 1, 3);
        p.defect = readInt("Surface defect? (1=Yes, 0=No): ", 0, 1);
        p.priority = readInt("Priority (1=Highest ... 5=Lowest): ", 1, 5);

        /* Classify the product and save it in the array */
        classifyProduct(&p);
        list[(*n)++] = p;

        printf("  -> %s, Bin %c\n", statusName[p.status], p.bin);
    }
}

/* Prints the headings for the product table */
void printHeader(void)
{
    printf("\n%-6s %-8s %-9s %-8s %-8s %-8s %-14s %-4s %-3s\n",
           "ID", "Material", "Weight kg", "Size", "WtClass",
           "Density", "Status", "Bin", "Pri");

    printf("------------------------------------------------------------"
           "------------------\n");
}

/* Displays the information for one product */
void printRow(const Product *p)
{
    printf("%-6d %-8s %-9.2f %-8s %-8s %-8.2f %-14s %-4c %-3d\n",
           p->id, matName[p->material], p->weight,
           sizeName[p->sizeClass], weightName[p->weightClass],
           p->density, statusName[p->status], p->bin, p->priority);
}

/* Displays all products stored in the array */
void displayAll(const Product list[], int n)
{
    int i;

    if (n == 0) {
        printf("\nNo products entered yet.\n");
        return;
    }

    printHeader();

    for (i = 0; i < n; i++)
        printRow(&list[i]);
}

/* Searches for a product using its ID */
void searchById(const Product list[], int n)
{
    int id, i;

    if (n == 0) {
        printf("\nNo products entered yet.\n");
        return;
    }

    id = readInt("Enter product ID to search: ", 1, 999999);

    /* Check each product until the matching ID is found */
    for (i = 0; i < n; i++) {
        if (list[i].id == id) {
            printf("\nProduct found at position %d:\n", i + 1);

            printHeader();
            printRow(&list[i]);

            printf("Volume: %.1f cm^3   Dimensions: %.1f x %.1f x %.1f cm\n",
                   list[i].volume, list[i].length,
                   list[i].width, list[i].height);

            return;
        }
    }

    printf("\nProduct with ID %d not found.\n", id);
}

/* Sorts products by weight or priority using bubble sort */
void sortProducts(Product list[], int n, int byWeight)
{
    int i, j, swap;
    Product temp;

    if (n < 2) {
        printf("\nNeed at least 2 products to sort.\n");
        return;
    }

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {

            if (byWeight) {
                /* Heavier products come first */
                swap = list[j].weight < list[j + 1].weight;
            }
            else {
                /* Higher priority comes first.
                   If priorities are equal, the heavier product comes first. */
                swap = list[j].priority > list[j + 1].priority ||
                       (list[j].priority == list[j + 1].priority &&
                        list[j].weight < list[j + 1].weight);
            }

            if (swap) {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }

    if (byWeight)
        printf("\nSorted by weight (heaviest first).\n");
    else
        printf("\nSorted by priority (1 first, ties by heavier weight).\n");

    displayAll(list, n);
}

/* Calculates and displays the production summary */
void generateReport(const Product list[], int n)
{
    int i;
    int accepted = 0, rejected = 0, misclassified = 0;
    int matCount[4] = {0};
    int binCount[256] = {0};

    float acceptedWeight = 0.0f;
    float totalWeight = 0.0f;

    if (n == 0) {
        printf("\nNo products entered yet.\n");
        return;
    }

    /* Count products and calculate the total weights */
    for (i = 0; i < n; i++) {
        totalWeight += list[i].weight;

        matCount[list[i].material]++;
        binCount[(unsigned char)list[i].bin]++;

        switch (list[i].status) {
            case ACCEPTED:
                accepted++;
                acceptedWeight += list[i].weight;
                break;

            case REJECTED:
                rejected++;
                break;

            case MISCLASSIFIED:
                misclassified++;
                break;
        }
    }

    /* Display the report */
    printf("\n==================================================\n");
    printf("            PRODUCTION SUMMARY REPORT\n");
    printf("==================================================\n");

    printf("Total products inspected : %d\n", n);

    printf("Accepted                 : %d (%.1f%%)\n",
           accepted, 100.0f * accepted / n);

    printf("Rejected (defective)     : %d (%.1f%%)\n",
           rejected, 100.0f * rejected / n);

    printf("Incorrectly classified   : %d (%.1f%%)\n",
           misclassified, 100.0f * misclassified / n);

    printf("--------------------------------------------------\n");

    printf("Total weight of all items: %.2f kg\n", totalWeight);
    printf("Total accepted weight    : %.2f kg\n", acceptedWeight);

    printf("--------------------------------------------------\n");

    printf("By declared material     : Metal %d, Plastic %d, Wood %d\n",
           matCount[METAL], matCount[PLASTIC], matCount[WOOD]);

    printf("Bin counts               : A(Metal) %d, B(Plastic) %d, "
           "C(Wood) %d, R(Reject) %d, X(Recheck) %d\n",
           binCount['A'], binCount['B'], binCount['C'],
           binCount['R'], binCount['X']);

    printf("==================================================\n");

    displayAll(list, n);
}

/* Main function and program menu */
int main(void)
{
    Product list[MAX_PRODUCTS];
    int n = 0;
    int choice;

    printf("=== Automated Material Sorting System ===\n");

    do {
        printf("\n----------------- MENU -----------------\n");
        printf(" 1. Add products\n");
        printf(" 2. Display all products\n");
        printf(" 3. Search product by ID\n");
        printf(" 4. Sort by weight\n");
        printf(" 5. Sort by priority\n");
        printf(" 6. Production summary report\n");
        printf(" 0. Exit\n");

        choice = readInt("Enter choice: ", 0, 6);

        switch (choice) {
            case 1:
                addProducts(list, &n);
                break;

            case 2:
                displayAll(list, n);
                break;

            case 3:
                searchById(list, n);
                break;

            case 4:
                sortProducts(list, n, 1);
                break;

            case 5:
                sortProducts(list, n, 0);
                break;

            case 6:
                generateReport(list, n);
                break;

            case 0:
                printf("\nExiting. Goodbye!\n");
                break;
        }

    } while (choice != 0);

    return 0;
}
