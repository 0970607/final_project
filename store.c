#include<stdio.h>
#include<stdlib.h>
#include "store.h"
#include<string.h>

void init_system(SystemStatus *sys){
    sys->next_bid = 1;
    sys->revenue = 0;
    sys->expense = 0;
    sys->gift_cost = 0;
    sys->phead = NULL;
    sys->chead = NULL;
    sys->promote_A[0] = '\0';
    sys->promote_N = 0;
    sys->promote_B[0] = '\0';
    sys->promote_P = 0;
}

void free_memory(SystemStatus *sys){
    if(sys == NULL) return;
    Product *curr = sys->phead;
    while(curr != NULL){
        Batch *pb = curr->bhead;
        while(pb != NULL){
            Batch *temp = pb->next;
            free(pb);
            pb = temp;
        }
        struct Product *ptemp = curr->next;
        free(curr);
        curr = ptemp;
    }
    sys->phead = NULL;

    Cart *c = sys->chead;
    while(c != NULL){
        CartItem *i = c->items_head;
        while(i != NULL){
            CartItem *i_temp = i->next;
            free(i);
            i = i_temp;
        }
        Cart *c_temp = c->next;
        free(c);
        c = c_temp;
    }
    sys->chead = NULL;
}

void process_cart(SystemStatus *sys, const char *cid){
    Cart *curr_cart = sys->chead;
    while(curr_cart != NULL){
        if(strcmp(curr_cart->cid, cid) == 0) return;
        curr_cart = curr_cart->next;
    }
    Cart *new_cart = (Cart *)malloc(sizeof(Cart));
    if(new_cart == NULL) exit(1);
    strcpy(new_cart->cid, cid);
    new_cart->items_head = NULL;
    new_cart->next = sys->chead;
    sys->chead = new_cart;

    printf("OK CART %s\n", cid);
}

void process_import(SystemStatus *sys, const char *filename){
    FILE *fp = fopen(filename, "r");
    if(fp == NULL){
        printf("ERR FILE_OPEN\n");
        return;
    }
    char line[256];
    int imported_batches = 0;
    while(fgets(line, sizeof(line), fp)){
        line[strcspn(line, "\r\n")] = '\0';
        if(strlen(line) == 0)continue;

        char *ptr = strstr(line, "###");
        *ptr = '\0';
        char pid[16];
        strcpy(pid, line);

        ptr += 3;
        char *ptrr = strstr(ptr, "@@@");
        *ptrr = '\0';
        char name[32];
        strcpy(name, ptr);
        
        ptrr += 3;
        char *ptrrr = strstr(ptrr, "&&&");
        if(ptrrr == NULL) continue;
        *ptrrr = '\0';
        int qty = atoi(ptrr);

        ptrrr += 3;
        int unit_cost = atoi(ptrrr);

        Batch *new_b = (Batch *)malloc(sizeof(Batch));
        if(new_b == NULL) { fclose(fp); exit(1); }
        new_b->batch_id = sys->next_bid;
        new_b->quantity = qty;
        new_b->stock_expense = unit_cost;
        new_b->next = NULL;
        sys->next_bid++;

        if(sys->phead == NULL){
            Product *new_p = (Product *)malloc(sizeof(Product));
            if(new_p == NULL) {fclose(fp); exit(1); }
            strcpy(new_p->pid, pid);
            strcpy(new_p->pname, name);
            new_p->price = -1;
            new_p->bhead = new_b;
            new_p->btail = new_b;
            new_p->next = NULL;
            sys->phead = new_p;
            imported_batches++;
            continue;
        }
        Product *curr = sys->phead;
        int found = 0;
        while(curr != NULL){
            if(strcmp(curr->pid, pid) == 0){
                if(curr->btail == NULL){
                    curr->bhead = new_b;
                    curr->btail = new_b;
                }else{
                    curr->btail->next = new_b;
                    curr->btail = new_b;
                }
                found = 1;
                break;
            }
            curr = curr->next;
        }
        if(found){
            imported_batches++;
            continue;
        }
        Product *new_p = (Product *)malloc(sizeof(Product));      
        if(new_p == NULL) {fclose(fp); exit(1); }
        strcpy(new_p->pid, pid);
        strcpy(new_p->pname, name);
        new_p->price = -1;
        new_p->bhead = new_b;
        new_p->btail = new_b;

        Product *check_p = sys->phead;
        Product *prev_p = NULL;
        while(check_p != NULL && strcmp(check_p->pid, pid) < 0){
            prev_p = check_p;
            check_p = check_p->next;
        }
        if(prev_p == NULL){
            new_p->next = sys->phead;
            sys->phead = new_p;
        }else{
            new_p->next = check_p;
            prev_p->next = new_p;
        }
        imported_batches++;
    }
    fclose(fp);
    printf("OK IMPORT %d\n", imported_batches);
}

void process_price(SystemStatus *sys, const char *pid, int price){
    Product *curr_p = sys->phead;
    while(curr_p != NULL){
        if(strcmp(curr_p->pid, pid) == 0){
            curr_p->price = price;
            printf("OK PRICE %s %d\n", pid, price);
            return;
        }
        curr_p = curr_p->next;
    }
    if(curr_p == NULL){
        printf("ERR NO_PRODUCT\n");
    }
}

void process_promote(SystemStatus *sys, const char *A, int n, const char *B, int p){
    strcpy(sys->promote_A, A);
    sys->promote_N = n;
    strcpy(sys->promote_B, B);
    sys->promote_P = p;
    printf("OK PROMO\n");
}

void process_add(SystemStatus *sys, const char *cid, const char *pid, int quantity){
    Cart *curr_cart = sys->chead;
    while(curr_cart != NULL && strcmp(curr_cart->cid, cid) != 0){
        curr_cart = curr_cart->next;
    }
    if(curr_cart == NULL){
        printf("ERR NO_CART\n");
        return;
    }
    Product *tgtp = sys->phead;
    while(tgtp != NULL && strcmp(tgtp->pid, pid) != 0){
        tgtp = tgtp->next;
    }
    if(tgtp == NULL){
        printf("ERR NO_PRODUCT\n");
        return;
    }
    CartItem *ccp = curr_cart->items_head;
    while(ccp != NULL){
        if(strcmp(ccp->pid, pid) == 0){
                ccp->quantity += quantity;
                printf("OK ADD %s %s %d\n", cid, pid, ccp->quantity);
                return;
            }
            ccp = ccp->next;
        }
    CartItem *addtocart = (CartItem *)malloc(sizeof(CartItem));
    if(addtocart == NULL) exit(1);
    strcpy(addtocart->pid, pid);
    addtocart->quantity = quantity;
    addtocart->next = curr_cart->items_head;
    curr_cart->items_head = addtocart;
    printf("OK ADD %s %s %d\n", cid, pid, quantity);
}

void process_checkout(SystemStatus *sys, const char *cid){
    Cart *curr_cart = sys->chead;
    Cart *prev_cart = NULL;
    while(curr_cart != NULL && strcmp(curr_cart->cid, cid) != 0){
        prev_cart = curr_cart;
        curr_cart = curr_cart->next;
    }
    if(curr_cart == NULL){
        printf("ERR NO_CART\n");
        return;
    }

    Product *check_product = sys->phead;
    while(check_product != NULL){
        CartItem *item = curr_cart->items_head;
        while(item != NULL && strcmp(item->pid, check_product->pid) != 0){
            item = item->next;
        }
        if(item != NULL){
            if(check_product->price == -1){
                printf("ERR NO_PRICE\n");
                goto cleanup_cart;
            }
            int total_stock = 0;
            Batch *b = check_product->bhead;
            while(b != NULL){
                total_stock += b->quantity;
                b = b->next;
            }
            if(total_stock < item->quantity){
                printf("ERR INSUFFICIENT %s\n", check_product->pid);
                goto cleanup_cart;
            }
        }
        check_product = check_product->next;
    }
        //計算價格 折扣
    printf("RECEIPT %s\n", cid);
    int total_bill = 0;
    int total_cost = 0;

    int have_promote = 0;
    if(sys->promote_P > 0){
        CartItem *item = curr_cart->items_head;
        while(item != NULL){
            if(strcmp(item->pid, sys->promote_A) == 0 && item->quantity >= sys->promote_N){
                have_promote = 1;
                break;
            }
            item = item->next;
        }
    }
    check_product = sys->phead;
    while(check_product != NULL){
        CartItem *item = curr_cart->items_head;
        while(item != NULL && strcmp(item->pid, check_product->pid) != 0){
            item = item->next;
        }
        if(item != NULL){
            int current_P = 100;
            if(have_promote && strcmp(item->pid, sys->promote_B) == 0){
                current_P = sys->promote_P;
            }
            int subtotal = (check_product->price * item->quantity * current_P + 50) / 100;
            total_bill += subtotal;

            if(current_P < 100){
                printf("  %s x%d @%d *%d%% = %d\n", item->pid, item->quantity, check_product->price, current_P, subtotal);
            }
            else{
                printf("  %s x%d @%d = %d\n", item->pid, item->quantity, check_product->price, subtotal);
            }

            int need = item->quantity;
            while(need > 0){
                Batch *curr_b = check_product->bhead;
                if(curr_b->quantity <= need){
                    need -= curr_b->quantity;
                    total_cost += (curr_b->quantity * curr_b->stock_expense);
                    Batch *next_b = curr_b->next;
                    free(curr_b);
                    check_product->bhead = next_b;
                    if(check_product->bhead == NULL){
                        check_product->btail = NULL;
                    }
                }
                else{
                    curr_b->quantity -= need;
                    total_cost += (need * curr_b->stock_expense);
                    need = 0;
                }
            }
        }
        check_product = check_product->next;
    }
    printf("TOTAL %d\n", total_bill);
    printf("COST %d\n", total_cost);
    //送贈品
    int this_gift_cost = 0;
    int gifts_max = total_bill / 1000;
    int gifts_given = 0;
    for(int i = 0; i < gifts_max; i++){
        Product *gift = NULL;
        int min_diff = 2e9;
        Product *p = sys->phead;
        while(p != NULL){
            if(p->price != -1 && p->bhead != NULL){
                int diff = p->price - p->bhead->stock_expense;
                if(gift == NULL || diff < min_diff || (diff == min_diff && strcmp(p->pid, gift->pid) < 0)){
                    gift = p;
                    min_diff = diff;
                }
            }
            p = p->next;
        }
        if(gift != NULL){
            int gift_cost = gift->bhead->stock_expense;
            printf("GIFT %s @%d\n", gift->pid, gift_cost);
            sys->gift_cost += gift_cost;
            this_gift_cost += gift_cost;

            gift->bhead->quantity -= 1;
            if(gift->bhead->quantity == 0){
                Batch *next_b = gift->bhead->next;
                free(gift->bhead);
                gift->bhead = next_b;
                if(gift->bhead == NULL){
                    gift->btail = NULL;
                }
            }
            gifts_given++;
        }else{
            break;
        }
    }
    if(gifts_given == 0){
        printf("GIFT none\n");
    }
    if(gifts_given < gifts_max){
        printf("GIFT_SHORT %d\n", gifts_max - gifts_given);
    }

    sys->revenue += total_bill;
    sys->expense += total_cost;
    printf("PROFIT %d\n", total_bill - total_cost - this_gift_cost);
        //free購物車 接上購物車串列
    cleanup_cart:
        if(prev_cart == NULL){
            sys->chead = curr_cart->next;
        }else{
            prev_cart->next = curr_cart->next;
        }

        CartItem *item_curr = curr_cart->items_head;
        while(item_curr != NULL){
            CartItem *item_temp = item_curr->next;
            free(item_curr);
            item_curr = item_temp;
        }
        free(curr_cart);
} 

void process_pinfo(SystemStatus *sys, const char *pid){
    Product *curr_p = sys->phead;
    while(curr_p != NULL && strcmp(curr_p->pid, pid) != 0){
        curr_p = curr_p->next;
    }
    if(curr_p == NULL){
        printf("ERR NO_PRODUCT\n");
        return;
    }
    Batch *curr_b = curr_p->bhead;
    int total_stock = 0;
    while(curr_b != NULL){
        total_stock += curr_b->quantity;
        curr_b = curr_b->next;
    }
    if(curr_p->price == -1){
        printf("QUERY %s %s price=none stock=%d\n", curr_p->pid, curr_p->pname, total_stock);
    }else{
        printf("QUERY %s %s price=%d stock=%d\n", curr_p->pid, curr_p->pname, curr_p->price, total_stock);
    }
    if(total_stock > 0){
        curr_b = curr_p->bhead;
        while(curr_b != NULL){
            if(curr_b->quantity > 0){
                printf("  #%d qty=%d cost=%d\n", curr_b->batch_id, curr_b->quantity, curr_b->stock_expense);
            }
            curr_b = curr_b->next;
        }
    }
}

void process_report(SystemStatus *sys){
    printf("REPORT\n");
    Product *p = sys->phead;
    while(p != NULL){
        int value = 0;
        int total_stock = 0;
        Batch *pb = p->bhead;
        while(pb != NULL){
            total_stock += pb->quantity;
            value += pb->quantity * pb->stock_expense;
            pb = pb->next;
        }
        if(total_stock > 0){
            printf("  %s stock=%d value=%d\n", p->pid, total_stock, value);
        }
        p = p->next;
    }
    printf("REVENUE %d\n", sys->revenue);
    printf("COGS %d\n", sys->expense);
    printf("GIFTCOST %d\n", sys->gift_cost);
    printf("PROFIT %d\n", sys->revenue - sys->expense - sys->gift_cost);
}

void process_save(SystemStatus *sys, const char *filename){
    FILE *fp = fopen(filename, "w");
    if(fp == NULL){
        printf("ERR FILE_OPEN\n");
        return;
    }
    fprintf(fp, "NEXT_BATCH %d\n", sys->next_bid);
    int product_count = 0;
    Product *p = sys->phead;
    while(p != NULL){
        product_count++;
        p = p->next;
    }
    fprintf(fp, "PRODUCTS %d\n", product_count);
    p = sys->phead;
    while(p != NULL){
        fprintf(fp, "%s %d\n", p->pid, p->price);
        fprintf(fp, "%s\n", p->pname);
        p = p->next;
    }
    if(sys->promote_P > 0){
        fprintf(fp, "PROMO 1\n");
        fprintf(fp, "%s %d %s %d\n", sys->promote_A, sys->promote_N, sys->promote_B, sys->promote_P);
    }else{
        fprintf(fp, "PROMO 0\n");
    }
    fprintf(fp, "TOTALS %d %d %d\n", sys->revenue, sys->expense, sys->gift_cost);
    p = sys->phead;
    int total_batches = 0;
    while(p != NULL){
        Batch *b = p->bhead;
        while(b != NULL){
            if(b->quantity > 0){
                total_batches++;
            }
            b = b->next;
        }      
        p = p->next;
    }
    fprintf(fp, "BATCHES %d\n", total_batches);
    p = sys->phead;
    while(p != NULL){
        Batch *b = p->bhead;
        while(b != NULL){
            if(b->quantity > 0){
                fprintf(fp, "%s %d %d %d\n", p->pid, b->batch_id, b->quantity, b->stock_expense);
            }
            b = b->next;
        }
        p = p->next;
    }
    fclose(fp);
    printf("OK SAVE\n");
}

void process_goodinfo(SystemStatus *sys, const char *cid){
    Cart *curr_c = sys->chead;
    while(curr_c != NULL && strcmp(curr_c->cid, cid) != 0){
        curr_c = curr_c->next;
    }
    if(curr_c == NULL){
        printf("ERR NO_CART\n");
        return;
    }
    int have_promote = 0;
    int not_enough = 0;
    int diff = sys->promote_N;
    if(sys->promote_P > 0){
        not_enough = 1;
        CartItem *item = curr_c->items_head;
        while(item != NULL){
            if(strcmp(item->pid, sys->promote_A) == 0){
                if(item->quantity >= sys->promote_N){
                    have_promote = 1;
                    not_enough = 0;
                    break;
                }else{
                    diff -= item->quantity;
                    break;
                }
            }
            item = item->next;
        }
    }
    int total = 0;
    Product *check_product = sys->phead;
    while(check_product != NULL){
        CartItem *item = curr_c->items_head;
        while(item != NULL && strcmp(item->pid, check_product->pid) != 0){
            item = item->next;
        }
        if(item != NULL){
            int current_P = 100;
            if(have_promote && strcmp(item->pid, sys->promote_B) == 0){
                current_P = sys->promote_P;
            }
            if(check_product->price == -1){
                printf("ERR NO_PRICE\n");
                return;
            }
            int subtotal = (check_product->price * item->quantity * current_P + 50) / 100;
            total += subtotal;
        }
        check_product = check_product->next;
    }
    int gift_count = total / 1000;
    int next_gift_cost = 1000 - (total % 1000);
    if(not_enough){
        printf("%s PROMOTE_LACK=%d\n", sys->promote_A, diff);
    }
    printf("MAX_GIFT_AMOUNT=%d CONSUME_NEXT_GIFT=%d\n", gift_count, next_gift_cost);

}

void process_load(SystemStatus *sys, const char *filename){
    FILE *fp = fopen(filename, "r");
    if(fp == NULL){
        printf("ERR FILE_OPEN\n");
        return;
    }
    free_memory(sys);
    sys->phead = NULL;
    sys->chead = NULL;
    sys->promote_A[0] = '\0';
    sys->promote_N = 0;
    sys->promote_B[0] = '\0';
    sys->promote_P = 0;

    char header[64];
    int count = 0;
//讀next_batch_id
    fscanf(fp, "%s %d", header, &sys->next_bid);
//讀product
    fscanf(fp, "%s %d", header, &count);
    Product *ptail = NULL;
    for(int i = 0; i < count; i++){
        Product *new_p = (Product  *)malloc(sizeof(Product));
        if(new_p == NULL) {fclose(fp); exit(1); }
        fscanf(fp, "%s %d", new_p->pid, &new_p->price);

        int ch;
        while((ch = fgetc(fp)) != '\n' && ch != EOF);
        fgets(new_p->pname, sizeof(new_p->pname), fp);
        new_p->pname[strcspn(new_p->pname, "\r\n")] = '\0';

        new_p->bhead = NULL; 
        new_p->btail = NULL;
        new_p->next = NULL;
        if(sys->phead == NULL){
            sys->phead = new_p;
        }else{
           ptail->next = new_p;
        }
        ptail = new_p;
    }
//讀promo
    fscanf(fp, "%s %d", header, &count);
    if(count == 1){
        fscanf(fp, "%s %d %s %d", sys->promote_A, &sys->promote_N, sys->promote_B, &sys->promote_P);
    }
//讀total
    fscanf(fp, "%s %d %d %d", header, &sys->revenue, &sys->expense, &sys->gift_cost);
//讀batches
    fscanf(fp, "%s %d", header, &count);
    for(int i = 0; i < count; i++){
        Batch *new_b = (Batch *)malloc(sizeof(Batch));
        if(new_b == NULL) { fclose(fp); exit(1); }
        char pid[16] = {0};
        fscanf(fp, "%s %d %d %d", pid, &new_b->batch_id, &new_b->quantity, &new_b->stock_expense);
        new_b->next = NULL;

        Product *pforb = sys->phead;
        while(pforb != NULL && strcmp(pforb->pid, pid) != 0){
            pforb = pforb->next;
        }
        if(pforb != NULL){
            if(pforb->btail == NULL){
                pforb->btail = new_b;
                pforb->bhead = new_b;
            }else{
                pforb->btail->next = new_b;
                pforb->btail = new_b;
            }
        }else{
            free(new_b);
        }
    }
    fclose(fp);
    printf("OK LOAD\n");
}

void hotdog(void)
{
    static const char *art[] = {
        "                                                          ##",
        "                                            ####.### #;----;--#",
        "                                          #,:,,,.:##==-=---=-==-",
        "                                        #,,,,,,:##=-;---=;-=;=--;",
        "                                      #,:,:::,##=-;==-=-~~=-=---#",
        "                                    #,::,,:,##-=;~~~~~~~~=######",
        "                                  #,:::,,:##--;~~=----=##;;;;;:;:#",
        "                                #:,:::,:##-=;=~~==-==##;,;:;;:;;;:;#",
        "                              #:::::,,##-=;-=-~~---##:,,:;:::::;::;:#",
        "                            #:::::::##==-=-=--~~-##;,,:;;;;;:;;;:;;:;",
        "                          #:::::,:##=-;-=-===~~##::,:;;;;;::;;;;:;;;;",
        "                        #:;:::::##==~~~~~~~~~##;,,;;;:;--;:;:;;;:;;:",
        "                      #:::,,:,##==;=~==+=-=##;::;;;;;;:;;;:;;:;::;#",
        "                    #::;,:,:##=--==~~====##;::;;-;;;;;::;:-;;:;-#",
        "                  #::::::;##==;==-+=~==##;::;;;;:;;;-;;;;;;;;;#",
        "                #:;::;::##==;=+=+==~~##;:,;-;;;;;;;;-;-;;;;;#",
        "              #;;::;::##++~~~~~~~~~##;::;;;-;-;-;;-;---;-;#",
        "            #::;::;;##===~~======##;::-;--;;-;;;--;--;-;#",
        "          #:;;;:::##=+-==~~++==##;::--;-;----;;;-;;;;;#",
        "        #;:;;;;;##=+-+===~~++##;;:--------;--;--;;;;#",
        "      #;;;:;;;##==-++=++=~~##-::--;;--;;;--;;----;#",
        "    #;;;;;:;##==~~~~~~~~~##-;;;;;;----;---;-----#",
        "   :;;;:;;##+=-~~+=+++=##-::;-----;--;--;;---;#",
        "  #;;:;-##=+=++~~+==+##-;:=--;--==;-----;;-;#",
        "  #-;:##+=-**==~~++##-;;;;-----=-----;--;-#",
        "   ;##=+-++=+++~~##=;;--=;----=--=------#",
        "   #++~~~~~~~~~##-;;=-----;-=-=;------#",
        "  +++~~++**++##=;;-=-=----=---------#",
        " *++*++++*+*#==;---=--==-=---=--=-#",
        " *+++++*+*+#-===---------==--=--#",
        " #*++**+++*#==-==--=--==--=--=#",
        "   ++**+*++#-==-=-=---=-=-==#",
        "      ###   #=-===-===-=-=#",
        "              #========-#",
        "                 #####",
    };
    size_t n = sizeof(art) / sizeof(art[0]);

    for (size_t i = 0; i < n; i++)
        printf("%s\r\n", art[i]);  
}

