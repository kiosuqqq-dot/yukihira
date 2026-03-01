#include <stdio.h>

/* ===== Business Rules (constants) ===== */
#define DISCOUNT_THRESHOLD 100.0f
#define DISCOUNT_RATE      0.10f   /* 10% discount */
#define TAX_RATE           0.06f   /* 6% tax */
#define MAX_ITEMS_PER_ORDER 50

/* ===== Menu Item Struct ===== */
typedef struct {
    const char *name;
    float price;
} MenuItem;

/* ===== Restaurant Menu ===== */
MenuItem menu[] = {
    {"Plov",   18.00f},
    {"Lagman", 16.50f},
    {"Samsa",   5.00f},
    {"Shashlik",22.00f},
    {"Tea",     3.00f}
};
const int MENU_COUNT = (int)(sizeof(menu) / sizeof(menu[0]));

/* ===== Function Prototypes ===== */
void  printMainMenu(void);
void  printFoodMenu(void);

int   readIntSafe(void);
int   readIntInRange(const char *prompt, int min, int max);
int   readPositiveInt(const char *prompt);

float calculateItemTotal(float price, int quantity);
void  applyDiscountAndTax(float subtotal, float *discount, float *tax, float *finalTotal);

void  printOrderReceipt(
    const int itemIds[], const int qtys[], int itemCount,
    float subtotal, float discount, float tax, float finalTotal
);

float calculateAverage(float totalRevenue, int totalOrders);
void  printDailySummary(int totalOrders, float dailyRevenue, float averageOrderValue,
                        float totalDiscountGiven, float totalTaxCollected);

/* ===== Main Program ===== */
int main(void) {
    float dailyRevenue = 0.0f;
    int totalOrders = 0;
    float totalDiscountGiven = 0.0f;
    float totalTaxCollected = 0.0f;

    int choice;

    do {
        printMainMenu();
        choice = readIntInRange("Choose: ", 1, 2);

        if (choice == 1) {
            /* New Order */
            int itemIds[MAX_ITEMS_PER_ORDER];
            int qtys[MAX_ITEMS_PER_ORDER];
            int itemCount = 0;

            float subtotal = 0.0f;

            while (1) {
                printFoodMenu();

                int itemChoice = readIntInRange("Select item (1-5): ", 1, MENU_COUNT);
                int qty = readPositiveInt("Enter quantity: ");

                /* store item */
                if (itemCount < MAX_ITEMS_PER_ORDER) {
                    itemIds[itemCount] = itemChoice - 1;  /* index in menu[] */
                    qtys[itemCount] = qty;
                    itemCount++;
                } else {
                    printf("Reached max items per order (%d). Finishing order.\n", MAX_ITEMS_PER_ORDER);
                    break;
                }

                subtotal += calculateItemTotal(menu[itemChoice - 1].price, qty);

                /* add more? */
                printf("Add another item? (Y/N): ");
                int c;
                char addMore = 'N';
                /* read next non-newline char */
                do { c = getchar(); } while (c == '\n' || c == '\r');
                addMore = (char)c;

                while (!(addMore == 'Y' || addMore == 'y' || addMore == 'N' || addMore == 'n')) {
                    printf("Please enter Y or N: ");
                    do { c = getchar(); } while (c == '\n' || c == '\r');
                    addMore = (char)c;
                }

                if (addMore == 'N' || addMore == 'n') break;
            }

            /* Calculate totals */
            float discount = 0.0f, tax = 0.0f, finalTotal = 0.0f;
            applyDiscountAndTax(subtotal, &discount, &tax, &finalTotal);

            /* Print receipt */
            printOrderReceipt(itemIds, qtys, itemCount, subtotal, discount, tax, finalTotal);

            /* Update daily totals */
            dailyRevenue += finalTotal;
            totalOrders++;
            totalDiscountGiven += discount;
            totalTaxCollected += tax;
        }

    } while (choice != 2);

    /* End-of-day summary */
    float avg = calculateAverage(dailyRevenue, totalOrders);
    printDailySummary(totalOrders, dailyRevenue, avg, totalDiscountGiven, totalTaxCollected);

    return 0;
}

/* ===== Helper I/O ===== */
void printMainMenu(void) {
    printf("\n=== Central Asian Restaurant POS ===\n");
    printf("1. New Order\n");
    printf("2. End Day\n");
}

void printFoodMenu(void) {
    printf("\n--- Food Menu ---\n");
    for (int i = 0; i < MENU_COUNT; i++) {
        printf("%d) %-10s  %.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

int readIntSafe(void) {
    int x;
    while (scanf("%d", &x) != 1) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf("Invalid input. Enter a number: ");
    }
    return x;
}

int readIntInRange(const char *prompt, int min, int max) {
    int x;
    while (1) {
        printf("%s", prompt);
        x = readIntSafe();
        if (x >= min && x <= max) return x;
        printf("Please enter a number between %d and %d.\n", min, max);
    }
}

int readPositiveInt(const char *prompt) {
    int x;
    while (1) {
        printf("%s", prompt);
        x = readIntSafe();
        if (x > 0) return x;
        printf("Quantity must be > 0.\n");
    }
}

/* ===== Business Logic ===== */
float calculateItemTotal(float price, int quantity) {
    return price * (float)quantity;
}

/* Standard POS: discount first (if eligible), then tax on the discounted amount */
void applyDiscountAndTax(float subtotal, float *discount, float *tax, float *finalTotal) {
    *discount = 0.0f;
    *tax = 0.0f;

    float afterDiscount = subtotal;

    if (subtotal >= DISCOUNT_THRESHOLD) {
        *discount = subtotal * DISCOUNT_RATE;
        afterDiscount = subtotal - *discount;
    }

    *tax = afterDiscount * TAX_RATE;
    *finalTotal = afterDiscount + *tax;
}

/* ===== Output ===== */
void printOrderReceipt(
    const int itemIds[], const int qtys[], int itemCount,
    float subtotal, float discount, float tax, float finalTotal
) {
    printf("\n----- Order Receipt -----\n");
    for (int i = 0; i < itemCount; i++) {
        int id = itemIds[i];
        float lineTotal = calculateItemTotal(menu[id].price, qtys[i]);
        printf("%-10s x%-3d  @%.2f  = %.2f\n", menu[id].name, qtys[i], menu[id].price, lineTotal);
    }
    printf("-------------------------\n");
    printf("Subtotal:     %.2f\n", subtotal);
    printf("Discount:    -%.2f\n", discount);
    printf("Tax (6%%):     +%.2f\n", tax);
    printf("Final Total:  %.2f\n", finalTotal);
    printf("-------------------------\n");
}

float calculateAverage(float totalRevenue, int totalOrders) {
    if (totalOrders > 0) return totalRevenue / (float)totalOrders;
    return 0.0f;
}

void printDailySummary(int totalOrders, float dailyRevenue, float averageOrderValue,
                      float totalDiscountGiven, float totalTaxCollected) {
    printf("\n=== Daily Summary Report ===\n");
    printf("Total Orders:        %d\n", totalOrders);
    printf("Total Revenue:       %.2f\n", dailyRevenue);
    printf("Average Order Value: %.2f\n", averageOrderValue);
    printf("Total Discounts:     %.2f\n", totalDiscountGiven);
    printf("Total Tax Collected: %.2f\n", totalTaxCollected);
    printf("============================\n");
}
