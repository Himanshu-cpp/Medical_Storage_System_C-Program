#include <stdio.h>
#include <string.h>

#define MAX 100

struct Medicine {
    int id, quantity;
    char name[30];
    float price;
    int day, month, year;
};

struct Sale {
    int id, quantity;
    char name[30];
    float total;
};

struct Medicine m[MAX];
struct Sale s[MAX];

int n = 0, count = 0;

// Save medicine records
void saveMedicine() {
    FILE *fp = fopen("medicine.dat", "wb");
    if (fp == NULL) return;
    fwrite(m, sizeof(struct Medicine), n, fp);
    fclose(fp);
}

// Save sales records
void saveSales() {
    FILE *fp = fopen("sales.dat", "wb");
    if (fp == NULL) return;
    fwrite(s, sizeof(struct Sale), count, fp);
    fclose(fp);
}

// Load records
void loadData() {
    FILE *fp = fopen("medicine.dat", "rb");
    if (fp != NULL) {
        n = fread(m, sizeof(struct Medicine), MAX, fp);
        fclose(fp);
    }

    fp = fopen("sales.dat", "rb");
    if (fp != NULL) {
        count = fread(s, sizeof(struct Sale), MAX, fp);
        fclose(fp);
    }
}

// Find medicine
int searchID(int id) {
    int i;
    for (i = 0; i < n; i++) {
        if (m[i].id == id)
            return i;
    }
    return -1;
}

// Display medicine
void display(int i) {
    printf("\nID: %d", m[i].id);
    printf("\nName: %s", m[i].name);
    printf("\nPrice: %.2f", m[i].price);
    printf("\nQuantity: %d", m[i].quantity);
    printf("\nExpiry: %02d-%02d-%04d\n",
           m[i].day, m[i].month, m[i].year);
}

// 1. Add medicine
void addMedicine() {
    if (n == MAX) {
        printf("Storage full!\n");
        return;
    }

    int id;
    printf("Enter ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input!\n");
        return;
    }

    if (searchID(id) != -1) {
        printf("ID already exists!\n");
        return;
    }

    m[n].id = id;

    printf("Enter name: ");
    scanf(" %29[^\n]", m[n].name);

    printf("Enter price: ");
    if (scanf("%f", &m[n].price) != 1 || m[n].price <= 0) {
        printf("Invalid price!\n");
        return;
    }

    printf("Enter quantity: ");
    if (scanf("%d", &m[n].quantity) != 1 || m[n].quantity < 0) {
        printf("Invalid quantity!\n");
        return;
    }

    printf("Enter expiry (DD MM YYYY): ");
    if (scanf("%d%d%d", &m[n].day, &m[n].month,
              &m[n].year) != 3 ||
        m[n].day < 1 || m[n].day > 31 ||
        m[n].month < 1 || m[n].month > 12 ||
        m[n].year < 2000 || m[n].year > 2100) {
        printf("Invalid date!\n");
        return;
    }

    n++;
    saveMedicine();
    printf("Medicine added successfully!\n");
}

// 2. Search medicine
void searchMedicine() {
    int id, i;

    printf("Enter medicine ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input!\n");
        return;
    }

    i = searchID(id);

    if (i == -1)
        printf("Medicine not found!\n");
    else
        display(i);
}

// 3. Update stock
void updateStock() {
    int id, q, i;

    printf("Enter medicine ID: ");
    if (scanf("%d", &id) != 1) return;

    i = searchID(id);

    if (i == -1) {
        printf("Medicine not found!\n");
        return;
    }

    printf("Enter new quantity: ");
    if (scanf("%d", &q) != 1 || q < 0) {
        printf("Invalid quantity!\n");
        return;
    }

    m[i].quantity = q;
    saveMedicine();

    printf("Stock updated!\n");
}

// 4. Expiry check
void expiryCheck() {
    int i, d, mo, y, found = 0;

    printf("Enter today's date (DD MM YYYY): ");
    if (scanf("%d%d%d", &d, &mo, &y) != 3)
        return;

    for (i = 0; i < n; i++) {
        if (m[i].year < y ||
           (m[i].year == y && m[i].month < mo) ||
           (m[i].year == y && m[i].month == mo &&
            m[i].day < d)) {

            display(i);
            printf("EXPIRED!\n");
            found = 1;
        }
    }

    if (!found)
        printf("No expired medicines.\n");
}

// 5. Generate bill
void generateBill() {
    int id, q, i;
    float total;

    if (count == MAX) {
        printf("Sales storage full!\n");
        return;
    }

    printf("Enter medicine ID: ");
    if (scanf("%d", &id) != 1) return;
