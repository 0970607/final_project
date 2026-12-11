#include<stdio.h>
#include<string.h>
#include "store.h"

int main(void){
    SystemStatus sys;
    init_system(&sys);

    char line[256];
    while (fgets(line, sizeof(line), stdin)){
        line[strcspn(line, "\r\n")] = '\0';
        if(strlen(line) == 0) continue;
        char cmd[32] = {0};
        if(sscanf(line, "%31s", cmd) <= 0)continue;

        if(strcmp(cmd, "QUIT") == 0){
            printf("BYE\n");
            break;
        }
        else if(strcmp(cmd, "IMPORT") == 0){
            char file[128] = {0};
            sscanf(line, "%*s %127s", file);
            process_import(&sys, file);
        }
        else if(strcmp(cmd, "PRICE") == 0){
            char pid[16] = {0};
            int price = 0;
            sscanf(line, "%*s %15s %d", pid, &price);
            process_price(&sys, pid, price);
        }
        else if(strcmp(cmd, "PROMO") == 0){
            char A[16] = {0}, B[16] = {0};
            int N = 0, P = 0;
            sscanf(line, "%*s %15s %d %15s %d", A, &N, B, &P);
            process_promote(&sys, A, N, B, P);
        }
        else if(strcmp(cmd, "CART") == 0){
            char cid[16] = {0};
            sscanf(line, "%*s %15s", cid);
            process_cart(&sys, cid);
        }
        else if(strcmp(cmd, "ADD") == 0){
            char cid[16] = {0}, pid[16] = {0};
            int qty = 0;
            sscanf(line, "%*s %15s %15s %d", cid, pid, &qty);
            process_add(&sys, cid, pid, qty);
        }
        else if(strcmp(cmd, "CHECKOUT") == 0){
            char cid[16] = {0};
            sscanf(line, "%*s %15s", cid);
            process_checkout(&sys, cid);
        }
        else if(strcmp(cmd, "GOODINFO") == 0){
            char cid[16] = {0};
            sscanf(line, "%*s %15s", cid);
            process_goodinfo(&sys, cid);
        }
        else if(strcmp(cmd, "REPORT") == 0){
            process_report(&sys);
        }
        else if(strcmp(cmd, "SAVE") == 0){
            char file[128] = {0};
            sscanf(line, "%*s %127s", file);
            process_save(&sys, file);
        }
        else if(strcmp(cmd, "LOAD") == 0){
            char file[128] = {0};
            sscanf(line, "%*s %127s", file);
            process_load(&sys, file);
        }
        else if(strcmp(cmd, "QUERY") == 0){
            char pid[16] = {0};
            sscanf(line, "%*s %15s", pid);
            process_pinfo(&sys, pid);
        }
        else if(strcmp(cmd, "HOTDOG") == 0){
            printf("I wanna eat hotdog\n");
            hotdog();
        }
    }
    free_memory(&sys);
    return 0;
}