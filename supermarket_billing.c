#include <stdio.h>
#include <string.h>

#define PRODUCT_FILE "products.dat"
#define BILL_FILE "bills.dat"
#define GST_RATE 0.05        /* sample tax rate */
#define DISCOUNT_RATE 0.05
#define DISCOUNT_LIMIT 1000.0

/* Structure 1: product details */
typedef struct {
    int id;
    char name[30];
    float price;
    int stock;
} Product;

/* Structure 2: one item sold in a bill */
typedef struct {
    int billNo;
    int productId;
    int quantity;
    float amount;
} BillItem;

void addProduct(void);
void displayProducts(void);
void searchProduct(void);
void generateBill(void);

/* Discards the rest of the input line */
void clearInput(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* Reads an integer; returns -1 for invalid input */
int readInt(const char *message)
{
    int value, result;

    printf("%s", message);
    result = scanf("%d", &value);
    if (result == EOF)
        return -1;
    clearInput();
    return (result == 1) ? value : -1;
}

/* Returns 1 and fills p if the product ID exists */
int findProduct(FILE *fp, int id, Product *p)
{
    rewind(fp);
    while (fread(p, sizeof(Product), 1, fp) == 1) {
        if (p->id == id)
            return 1;
    }
    return 0;
}

/* Returns the next unused bill number */
int nextBillNumber(void)
{
    BillItem item;
    int last = 1000;
    FILE *fp = fopen(BILL_FILE, "rb");

    if (fp != NULL) {
        while (fread(&item, sizeof(BillItem), 1, fp) == 1)
            last = item.billNo;
        fclose(fp);
    }
    return last + 1;
}

int main(void)
{
    int choice;

    do {
        printf("\n===== SUPERMARKET BILLING SYSTEM =====\n");
        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Search Product\n");
        printf("4. Generate Bill\n");
        printf("5. Exit\n");
        choice = readInt("Enter your choice: ");
        if (feof(stdin))
            break;

        switch (choice) {
        case 1: addProduct(); break;
        case 2: displayProducts(); break;
        case 3: searchProduct(); break;
        case 4: generateBill(); break;
        case 5: printf("Thank you. Program closed.\n"); break;
        default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);

    return 0;
}

/* Adds a new product to the product file */
void addProduct(void)
{
    Product p, temp;
    FILE *fp;

    p.id = readInt("Enter product ID: ");
    if (p.id <= 0) {
        printf("Invalid ID.\n");
        return;
    }

    fp = fopen(PRODUCT_FILE, "ab+");
    if (fp == NULL) {
        printf("Unable to open product file.\n");
        return;
    }
    if (findProduct(fp, p.id, &temp)) {
        printf("Product ID already exists.\n");
        fclose(fp);
        return;
    }

    printf("Enter product name (one word): ");
    if (scanf("%29s", p.name) != 1) {
        fclose(fp);
        return;
    }
    clearInput();

    printf("Enter price per unit: ");
    if (scanf("%f", &p.price) != 1 || p.price <= 0) {
        printf("Invalid price.\n");
        clearInput();
        fclose(fp);
        return;
    }
    clearInput();

    p.stock = readInt("Enter stock quantity: ");
    if (p.stock < 0) {
        printf("Invalid stock.\n");
        fclose(fp);
        return;
    }

    fseek(fp, 0, SEEK_END);
    if (fwrite(&p, sizeof(Product), 1, fp) == 1)
        printf("Product added successfully.\n");
    else
        printf("Unable to save product.\n");
    fclose(fp);
}

/* Displays all products */
void displayProducts(void)
{
    Product p;
    FILE *fp = fopen(PRODUCT_FILE, "rb");

    if (fp == NULL) {
        printf("No products available.\n");
        return;
    }
    printf("\n%-6s %-15s %10s %7s\n", "ID", "NAME", "PRICE", "STOCK");
    printf("-----------------------------------------\n");
    while (fread(&p, sizeof(Product), 1, fp) == 1)
        printf("%-6d %-15s %10.2f %7d\n", p.id, p.name, p.price, p.stock);
    fclose(fp);
}

/* Searches a product using its ID */
void searchProduct(void)
{
    Product p;
    FILE *fp;
    int id = readInt("Enter product ID to search: ");

    fp = fopen(PRODUCT_FILE, "rb");
    if (fp == NULL) {
        printf("No products available.\n");
        return;
    }
    if (findProduct(fp, id, &p)) {
        printf("Name  : %s\n", p.name);
        printf("Price : %.2f\n", p.price);
        printf("Stock : %d\n", p.stock);
    } else {
        printf("Product not found.\n");
    }
    fclose(fp);
}

/* Creates a bill, saves each item and reduces the stock */
void generateBill(void)
{
    FILE *pf, *bf;
    Product p;
    BillItem item;
    double subtotal = 0, discount, gst, total;
    int id, qty;

    pf = fopen(PRODUCT_FILE, "rb+");
    if (pf == NULL) {
        printf("No products available. Add a product first.\n");
        return;
    }
    bf = fopen(BILL_FILE, "ab");
    if (bf == NULL) {
        printf("Unable to open bill file.\n");
        fclose(pf);
        return;
    }

    item.billNo = nextBillNumber();
    printf("\nBill No: %d\n", item.billNo);

    while (1) {
        id = readInt("Enter product ID (0 to finish): ");
        if (id == 0 || feof(stdin))
            break;
        if (!findProduct(pf, id, &p)) {
            printf("Product not found.\n");
            continue;
        }
        qty = readInt("Enter quantity: ");
        if (qty <= 0) {
            printf("Invalid quantity.\n");
            continue;
        }
        if (qty > p.stock) {
            printf("Insufficient stock. Available: %d\n", p.stock);
            continue;
        }

        item.productId = p.id;
        item.quantity = qty;
        item.amount = p.price * qty;
        subtotal += item.amount;

        /* update stock in the same record */
        p.stock -= qty;
        fseek(pf, -(long)sizeof(Product), SEEK_CUR);
        fwrite(&p, sizeof(Product), 1, pf);
        fflush(pf);

        fwrite(&item, sizeof(BillItem), 1, bf);
        printf("%s x %d = %.2f\n", p.name, qty, item.amount);
    }
    fclose(pf);
    fclose(bf);

    if (subtotal == 0) {
        printf("No items billed.\n");
        return;
    }
    discount = (subtotal >= DISCOUNT_LIMIT) ? subtotal * DISCOUNT_RATE : 0;
    gst = (subtotal - discount) * GST_RATE;
    total = subtotal - discount + gst;

    printf("---------------------------\n");
    printf("Subtotal : %10.2f\n", subtotal);
    printf("Discount : %10.2f\n", discount);
    printf("GST (5%%) : %10.2f\n", gst);
    printf("TOTAL    : %10.2f\n", total);
}
