#include <stdlib.h>

typedef struct {
    int n;
    int discount;
    int customer_count;
    int price_table[201];
} Cashier;

Cashier* cashierCreate(int n, int discount, int* products, int productsSize, int* prices, int pricesSize) {
    Cashier* obj = (Cashier*)malloc(sizeof(Cashier));
    if (!obj) {
        return NULL;
    }

    obj->n = n;
    obj->discount = discount;
    obj->customer_count = 0;

    for (int i = 0; i <= 200; i++) {
        obj->price_table[i] = 0;
    }
    for (int i = 0; i < productsSize && i < pricesSize; i++) {
        if (products[i] >= 0 && products[i] <= 200) {
            obj->price_table[products[i]] = prices[i];
        }
    }

    return obj;
}

double cashierGetBill(Cashier* obj, int* product, int productSize, int* amount, int amountSize) {
    obj->customer_count++;

    long long subtotal = 0;
    for (int i = 0; i < productSize && i < amountSize; i++) {
        int pid = product[i];
        if (pid >= 0 && pid <= 200) {
            subtotal += (long long)amount[i] * obj->price_table[pid];
        }
    }

    if (obj->customer_count % obj->n == 0) {
        return (double)subtotal * (100 - obj->discount) / 100.0;
    }
    return (double)subtotal;
}

void cashierFree(Cashier* obj) {
    free(obj);
}