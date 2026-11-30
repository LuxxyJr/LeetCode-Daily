#include <stdlib.h>

typedef struct {
    int n;
    int customer_count;
    double discount_factor;
    int price_table[201];
} Cashier;

Cashier* cashierCreate(int n, int discount, int* products, int productsSize, int* prices, int pricesSize) {
    Cashier* obj = (Cashier*)malloc(sizeof(Cashier));
    if (!obj) {
        return NULL;
    }

    obj->n = n;
    obj->customer_count = 0;
    obj->discount_factor = (100.0 - discount) / 100.0;

    for (int i = 0; i <= 200; i++) {
        obj->price_table[i] = 0;
    }

    int limit = productsSize < pricesSize ? productsSize : pricesSize;
    for (int i = 0; i < limit; i++) {
        int pid = products[i];
        if ((unsigned)pid <= 200u) {
            obj->price_table[pid] = prices[i];
        }
    }

    return obj;
}

double cashierGetBill(Cashier* obj, int* product, int productSize, int* amount, int amountSize) {
    obj->customer_count++;

    long long subtotal = 0;
    int limit = productSize < amountSize ? productSize : amountSize;
    const int* table = obj->price_table;

    for (int i = 0; i < limit; i++) {
        subtotal += (long long)amount[i] * table[product[i]];
    }

    if (obj->customer_count % obj->n == 0) {
        return (double)subtotal * obj->discount_factor;
    }
    return (double)subtotal;
}

void cashierFree(Cashier* obj) {
    free(obj);
}