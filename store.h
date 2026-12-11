#include<stdio.h>
#include<stdlib.h>
#ifndef STORE_H
#define STORE_H

typedef struct Batch {
    int batch_id;
    int quantity;
    int stock_expense;
    struct Batch *next;
} Batch;

typedef struct Product {
    char pid[16];
    char pname[32];
    int price;
    Batch *bhead;
    Batch *btail;
    struct Product *next;
} Product;

typedef struct CartItem {
    char pid[16];
    int quantity;
    struct CartItem *next;
} CartItem;

typedef struct Cart {
    char cid[16];
    CartItem *items_head;
    struct Cart *next;
} Cart;

typedef struct SystemStatus {
    int next_bid;
    int revenue;
    int expense;
    int gift_cost;
    Product *phead;
    Cart *chead;

    char promote_A[16];
    int promote_N;
    char promote_B[16];
    int promote_P;
} SystemStatus;

void init_system(SystemStatus *sys);
void free_memory(SystemStatus *sys);

void process_import(SystemStatus *sys, const char *filename);
void process_price(SystemStatus *sys, const char *pid, int price);
void process_promote(SystemStatus *sys, const char *A, int n, const char *B, int p);
void process_cart(SystemStatus *sys, const char *cid);
void process_add(SystemStatus *sys, const char *cid, const char *pid, int quantity);
void process_checkout(SystemStatus *sys, const char *cid);
void process_pinfo(SystemStatus *sys, const char *pid);
void process_report(SystemStatus *sys);
void process_save(SystemStatus *sys, const char *filename);
void process_load(SystemStatus *sys, const char *filename);
void process_goodinfo(SystemStatus *sys, const char *cid);
void hotdog(void);
#endif

